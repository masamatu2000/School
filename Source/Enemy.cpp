#include "Enemy.h"
#include"Player.h"
#include"Stage.h"
#include"Camera.h"
namespace {
	const float WAIT_TIMER = 180.0f;
	const VECTOR3 TARGET_POINT = VECTOR3{ 100.0f,0.0f,50.0f };
	const float MOVESPEED = 1.0f;
	const float ROTATESPEED = 0.01f;
	const float TURN_RATE = 0.1f;
	const float CAN_FIND_PLAYER_DIS = 200.0f;
	const int CHECK_COUNT = 20;
	const float SIGHT_ANGLE = 60;
	const int TRIANGLE_FAN_NUM = 20;
	const float ANGRY_GAUGE_INCREASE = 0.01f;
	const float RADIUS = 10.0f;
}
using namespace STAGE_DATA;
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
VECTOR3 Lerp(const VECTOR3& start, const VECTOR3& end, float t) {
	return VECTOR3{
		Lerp(start.x, end.x, t),
		Lerp(start.y, end.y, t),
		Lerp(start.z, end.z, t)
	};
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
	camera_ = FindGameObject<Camera>();
	// 以下、既存の状態やタイマーの初期化
	state_ = EnemyState::Patrol;
	patrolState_ = PatrolState::Moving;
	dir_ = VECTOR3{ 0.0f, 0.0f, 0.0f };
	forward = VECTOR3{ 0.0f,0.0f,1.0f };
	angleY_ = 0.0f;
	currentPointIndex_ = 0;
	waitTimer_ = 0;
	Discoveredamount_ = 0.0f;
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
	if(camera_==nullptr)
	{
		camera_ = FindGameObject<Camera>();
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
	if (!camera_)
	{
		camera_ = FindGameObject<Camera>();
		return;
	}
	MATRIX transform = MGetTranslate(pos_);
	MATRIX rotation = MGetRotY(angleY_ * DegToRad);
	MATRIX world = MMult(rotation, transform);
	VECTOR3 LocalTop = { 0.0f,30.0f,0.0f };
	VECTOR3 LocalBottom = { 0.0f,-30.0f,0.0f };
	VECTOR3 Top = VTransform(LocalTop, world);
	VECTOR3 Bottom = VTransform(LocalBottom, world);
	// 回転後の正面方向
	forward = VTransformSR(
		VGet(0.0f, 0.0f, 1.0f),
		rotation
	);
	VECTOR3 forwardEnd = VAdd(pos_, VScale(forward, 40.0f));

	DrawCapsule3D(Bottom, Top, RADIUS, 16, GetColor(255, 0, 0), GetColor(255, 255, 255), TRUE);
	DrawLine3D(pos_, forwardEnd, GetColor(255, 0, 0));

	//視野角表示
	float PerAngle =(SIGHT_ANGLE*2.0f)/ TRIANGLE_FAN_NUM;
	float currentAngle=-SIGHT_ANGLE;
	for (int i = 0;i < TRIANGLE_FAN_NUM;i++)
	{
		
		MATRIX Right = MGetRotY((currentAngle+PerAngle)* DegToRad);
		MATRIX Left = MGetRotY(currentAngle* DegToRad);

		VECTOR3 RightSight = VTransformSR(
			forward,
			Right
		);
		VECTOR3 LeftSight = VTransformSR(
			forward,
			Left
		);
		//壁があるかチェック
		bool IsBlockedRight = false;
		bool IsBlockedLeft = false;
		VECTOR3 checkPos;
		VECTOR3 rightEnd = VScale(RightSight,CAN_FIND_PLAYER_DIS)+pos_;
		VECTOR3 leftEnd = VScale(LeftSight,CAN_FIND_PLAYER_DIS)+pos_;
		for (int j = 1;j <=CAN_FIND_PLAYER_DIS;j++)
		{
		
			if (!IsBlockedRight) {
				int rx = 0, rz = 0;
				checkPos = VAdd(pos_,VScale(RightSight, j));
				stage_->PosToMap(checkPos, rx, rz, currentFloor_);
				if (!stage_->IsOnMap(rx,rz,currentFloor_)||stage_->GetMapNumber(rx, rz, currentFloor_) == WALL)
				{
					checkPos = VAdd(pos_, VScale(RightSight, j-1));
					rightEnd = checkPos;
					IsBlockedRight = true;
				}
				checkPos = VZero;
			}
			if (!IsBlockedLeft)
			{
				int lx = 0, lz = 0;

				checkPos = VAdd(pos_,VScale(LeftSight, j));
				stage_->PosToMap(checkPos, lx, lz, currentFloor_);
				if (!stage_->IsOnMap(lx, lz, currentFloor_) || stage_->GetMapNumber(lx, lz, currentFloor_) == WALL)
				{
					checkPos = VAdd(pos_,VScale(LeftSight, j-1));
					leftEnd = checkPos;
					IsBlockedLeft = true;
				}
				checkPos = VZero;
			}
			if (IsBlockedRight && IsBlockedLeft)
			{
				break;
			}
		}
		
		DrawTriangle3D(pos_, rightEnd, leftEnd, GetColor(255, 0, 0), TRUE);
		currentAngle += PerAngle;
	}
	DrawAngryGauge();
	
}

void Enemy::UpdatePatrol()
{
	switch (patrolState_)
	{
	case PatrolState::Moving: 
	{
		
		VECTOR3 playerpos = player_->GetPosition();
		VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
		MATRIX rotation = MGetRotY(angleY_ * DegToRad);
		forward = VTransformSR(
			VGet(0.0f, 0.0f, 1.0f),
			rotation
		);

		float dot = VDot(toplayer.Normalize(),forward.Normalize());
		float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
		float targetRate = 0.0f;
		VECTOR3 checkPos;
		const bool NEAR_PLAYER = (distance <= CAN_FIND_PLAYER_DIS * CAN_FIND_PLAYER_DIS);
		const bool CAN_SIGHTNESS = (dot >= cosf(SIGHT_ANGLE * DegToRad));
		if (NEAR_PLAYER && CAN_SIGHTNESS)
		{
			bool IsCollisionWall = false;
			for (int i = 1; i <= CHECK_COUNT; ++i)
			{
				targetRate = static_cast<float>(i) / CHECK_COUNT;
				checkPos = VAdd(pos_, VScale(toplayer, targetRate));
				int x = 0, z = 0;
				stage_->PosToMap(checkPos, x, z, currentFloor_);
				if (stage_->GetMapNumber(x, z, currentFloor_) == WALL)
				{
					IsCollisionWall = true;
					break;
				}
			}
			if (!IsCollisionWall)
			{
				state_ = EnemyState::Attention;
			}
		}
		if (patrolPoints_.empty()) 
		{
			patrolPoints_ = stage_->Navigation(pos_,currentFloor_, CanUseStair_);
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
		// プレイヤーがダッシュ中なら怒りゲージを増加させる
		Discoveredamount_ += ANGRY_GAUGE_INCREASE;
		Discoveredamount_ = Lerp(Discoveredamount_, 1.0f, 0.1f);
		if (Discoveredamount_ >= 1.0f) {
			FindPlayerRun = true;
			Discoveredamount_ = 0.0f;
		}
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

void Enemy::DrawAngryGauge()
{
	//怒りゲージの描画(ビルボード)
	VECTOR3 toCamera = VSub(camera_->GetPosition(), pos_);
	VECTOR3 up = VGet(0.0f, 1.0f, 0.0f);
	VECTOR3 right = VCross(up, toCamera.Normalize());// カメラの方向に垂直な右方向ベクトルを計算
	right = right.Normalize();// 正規化して長さを1にする
	up = VCross(toCamera.Normalize(), right);// カメラの方向に垂直な上方向ベクトルを計算
	VECTOR3 center = VAdd(pos_, VGet(0.0f, 70.0f, 0.0f));
	right = VScale(right, RADIUS*5);// 右方向ベクトルを半径分スケーリング
	up = VScale(up, 10.0f);// 上方向ベクトルを高さ分スケーリング
	VECTOR3 topLeft = VAdd(center, VAdd(up, VScale(right, -1.0f)));
	VECTOR3 bottomLeft = VSub(VSub(center, right), up);//center-right-up
	//右側は動かす
	VECTOR3 topRight = VAdd(center, VAdd(up, right));
	VECTOR3 bottomRight = VSub(VAdd(center, right), up);//center+right-up
	// 右側のX座標を怒りゲージの割合に応じて補間
	float gaugeWidth = RADIUS * 10.0f * Discoveredamount_;
	if (Discoveredamount_ <= 0)
	{
		gaugeWidth = RADIUS * 10.0f * 0.01f;
	}
	topRight = Lerp(topLeft, topRight, Discoveredamount_);
	bottomRight = Lerp(bottomLeft, bottomRight, Discoveredamount_);
	VECTOR3 gaugeTopRight = VAdd(topLeft, VScale(right,gaugeWidth));
	VECTOR3 gaugeBottomRight = VAdd(bottomLeft, VScale(right, gaugeWidth));
	//黒色ゲージ表示
	DrawTriangle3D(bottomLeft, gaugeTopRight, gaugeBottomRight, GetColor(0, 0, 0), TRUE);
	DrawTriangle3D(bottomLeft, topLeft, gaugeTopRight, GetColor(0, 0, 0), TRUE);
	//赤色ゲージ表示
	DrawTriangle3D(bottomLeft, topLeft,topRight, GetColor(255, 0, 0), TRUE);
	DrawTriangle3D(bottomLeft, topRight, bottomRight, GetColor(255, 0, 0), TRUE);
}
