#include "Enemy.h"
#include"Player.h"
#include"Stage.h"
namespace {
	const float WAIT_TIMER = 180.0f;
	const VECTOR3 TARGET_POINT = VECTOR3{ 100.0f,0.0f,50.0f };
	const float MOVESPEED = 1.0f;
	const float ROTATESPEED = 0.01f;
	const float TURN_RATE = 0.1f;
	const float CAN_FIND_PLAYER_DIS = 100.0f;
}
/// <summary>
/// ラープ関数
/// </summary>
/// <param name="start"></param>
/// <param name="end"></param>
/// <param name="t"></param>
/// <returns></returns>
float Lerp(float start, float end, float t) {
	return start + (end - start) * t;
}
/// <summary>
/// 角度を適正化
/// </summary>
/// <param name="currentAngle">今の角度</param>
/// <param name="targetAngle">目標角度</param>
/// <returns></returns>
float AngleOptimizer(float currentAngle, float targetAngle) {
	if (targetAngle - currentAngle > 180.0f) {
		targetAngle -= 360.0f;
	}
	else if (targetAngle - currentAngle < -180.0f) {
		targetAngle += 360.0f;
	}
	return targetAngle;
}


Enemy::Enemy(const VECTOR3& pos, const int& floorIndex,const bool& CanUseStair)
{
	pos_ = pos;
	currentFloor_ = floorIndex;
	CanUseStair_ = CanUseStair;

	patrolPoints_.clear();
	stage_ = FindGameObject<Stage>();
	player_ = FindGameObject<Player>();

	// 以下、既存の状態やタイマーの初期化
	state_ = EnemyState::Patrol;
	patrolState_ = PatrolState::Moving;
	dir_ = VECTOR3{ 0.0f, 0.0f, 0.0f };
	angleY_ = 0.0f;
	currentPointIndex_ = 0;
	waitTimer_ = 0;
	FindPlayerRun = false;
}

Enemy::~Enemy()
{
}

void Enemy::Update()
{
	if (!Active_)
	{
		return;
	}
	if (player_ == nullptr)
	{
		player_ = FindGameObject<Player>();
	}
	if (stage_ == nullptr)
	{
		stage_ = FindGameObject<Stage>();
	}
	switch (state_)
	{
	case EnemyState::None:
		break;
	case EnemyState::Patrol:
		UpdatePatrol();
		break;
	case EnemyState::Attention:
		UpdateAttention();
		break;
	case EnemyState::Angry:
		UpdateAngry();
		break;
	case EnemyState::Return:
		UpdateReturning();
		break;
	case EnemyState::Max:
		break;
	default:
		break;
	}
}

void Enemy::Draw()
{
	MATRIX transform = MGetTranslate(pos_);
	MATRIX rotation = MGetRotY(angleY_ * DegToRad);
	MATRIX world = MMult(rotation, transform);
	VECTOR3 LocalTop = { 0.0f,30.0f,0.0f };
	VECTOR3 LocalBottom = { 0.0f,-30.0f,0.0f };
	VECTOR3 Top = VTransform(LocalTop, world);
	VECTOR3 Bottom = VTransform(LocalBottom, world);
	// 回転後の正面方向
	VECTOR3 forward = VTransformSR(
		VGet(0.0f, 0.0f, 1.0f),
		rotation
	);
	VECTOR3 forwardEnd = VAdd(pos_, VScale(forward, 40.0f));

	DrawCapsule3D(Bottom, Top, 10.0f, 16, GetColor(255, 0, 0), GetColor(255, 255, 255), TRUE);
	DrawLine3D(pos_, forwardEnd, GetColor(255, 0, 0));
}

void Enemy::UpdatePatrol()
{
	switch (patrolState_)
	{
	case PatrolState::Moving: 
	{
		if (player_ != nullptr)
		{
			VECTOR3 playerpos = player_->GetPosition();
			VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
			float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
			if (distance <= CAN_FIND_PLAYER_DIS * CAN_FIND_PLAYER_DIS)
			{
				state_ = EnemyState::Attention;
			}
		}
		else
		{
			player_ = FindGameObject<Player>();
		}
		if (stage_ != nullptr&&patrolPoints_.empty()) 
		{
			patrolPoints_ = stage_->Navigation(stage_->GetPatorolPoint(pos_,currentFloor_), pos_,currentFloor_, CanUseStair_);
			currentPointIndex_ = 0;
		}
		else
		{
			stage_ = FindGameObject<Stage>();
		}

		if (patrolPoints_.size() > 0) {
			VECTOR3 targetPoint = patrolPoints_[currentPointIndex_];
			VECTOR3 distance = VSub(targetPoint, pos_);
			if (distance.Size() < 1.0f)
			{
				++currentPointIndex_;
				if (currentPointIndex_ >= patrolPoints_.size()) {
					patrolState_ = PatrolState::Waiting;
					currentPointIndex_ = 0;
				}
				break;
			}
			dir_ = dir_ + distance.Normalize();
			float angleRad = atan2f(distance.x, distance.z);
			targetAngleY_ = angleRad * (180.0f / DX_PI_F);
			angleY_ += ROTATESPEED;

			angleY_ = Lerp(angleY_, AngleOptimizer(angleY_, targetAngleY_), TURN_RATE);
			//壁すりは後で
			pos_ = pos_ + dir_ * MOVESPEED;
			dir_ = VECTOR3{ 0.0f,0.0f,0.0f };
		}
		break;
	}
	case PatrolState::Waiting:
		++waitTimer_;
		if (waitTimer_ >= WAIT_TIMER)
		{
			// 今来た道を逆順にする
			std::reverse(patrolPoints_.begin(), patrolPoints_.end());

			currentPointIndex_ = 0;
			waitTimer_ = 0;
			patrolState_ = PatrolState::Moving;
		}
		break;
	default:
		break;
	}
}

void Enemy::UpdateAttention()
{
	VECTOR3 playerpos = player_->GetPosition();
	VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
	float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
	if (distance > CAN_FIND_PLAYER_DIS*CAN_FIND_PLAYER_DIS)
	{
		state_ = EnemyState::Patrol;
		FindPlayerRun = false;
		return;
	}
	if (player_->IsDashing())
	{
		FindPlayerRun = true;
	}
	float angleRad = atan2f(toplayer.x, toplayer.z);
	targetAngleY_ = angleRad * (180.0f / DX_PI_F);
	angleY_ += ROTATESPEED;
	angleY_ = Lerp(angleY_, AngleOptimizer(angleY_, targetAngleY_), TURN_RATE);
}

void Enemy::UpdateReturning()
{
}

void Enemy::UpdateAngry()
{
}

bool Enemy::MoveTo(const VECTOR& targetPos)
{
	return false;
}