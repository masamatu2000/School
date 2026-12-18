#include "Enemy.h"
#include"Player.h"
#include"Stage.h"
#include"Camera.h"

namespace {
	const float WAIT_TIMER = 180.0f;
	const VECTOR3 TARGET_POINT = VECTOR3{ 100.0f,0.0f,50.0f };
	const float MOVESPEED = 2.5f;
	const float ROTATESPEED = 0.01f;
	const float TURN_RATE = 0.1f;
	const float CAN_FIND_PLAYER_DIS = 200.0f;
	const int CHECK_COUNT = 20;
	const float SIGHT_ANGLE = 60;
	const int TRIANGLE_FAN_NUM = 20;
	const float ANGRY_GAUGE_INCREASE = 0.01f;
	const float RADIUS = 10.0f;
	const float ENEMY_SCALE = 48.3f;
	const float MODEL_ROTATION_OFFSET = 180.0f;
	const VECTOR3 DRAW_GAUGE_POS = VGet(0.0f, 100.0f, 0.0f);
}
using namespace STAGE_DATA;



Enemy::Enemy(const VECTOR3& pos, const int& floorIndex, const bool& CanUseStair)
{
	pos_ = pos;
	currentFloor_ = floorIndex;
	CanUseStair_ = CanUseStair;


	stage_ = FindGameObject<Stage>();
	player_ = FindGameObject<Player>();
	camera_ = FindGameObject<Camera>();
	// 以下、既存の状態やタイマーの初期化
	
	dir_ = VECTOR3{ 0.0f, 0.0f, 0.0f };
	forward = VECTOR3{ 0.0f,0.0f,1.0f };
	angleY_ = 0.0f;
	currentPointIndex_ = 0;
	waitTimer_ = 0;
	
	hModel_ = MV1LoadModel("Assets/Model/Teacher.mv1");
	SetupModelMaterial(hModel_);
	// Enemy のコンストラクタ内。MV1LoadModel の成功確認の直後
	ChangeAnimation(static_cast<int>(EnemyAnimation::Idle));
	currentState_ = &patrol_;
	currentState_->Enter(*this);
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
	if (camera_ == nullptr)
	{
		camera_ = FindGameObject<Camera>();
	}
	//Stateパターン
	if (currentState_ != nullptr)
	{
		currentState_->Update(*this);
	}

	UpdateAnimation();
}

void Enemy::Draw()
{
	if (!camera_)
	{
		return;
	}
	SetUseLighting(FALSE);


	MV1SetScale(hModel_, VGet(ENEMY_SCALE, ENEMY_SCALE, ENEMY_SCALE));

	VECTOR3 modelPos = pos_;


	MV1SetPosition(hModel_, modelPos);

	MV1SetRotationXYZ(
		hModel_,
		VGet(0.0f, (angleY_ + MODEL_ROTATION_OFFSET) * DegToRad, 0.0f)
	);

	MV1DrawModel(hModel_);
	SetUseLighting(TRUE);

	//視野角表示
	float PerAngle = (SIGHT_ANGLE * 2.0f) / TRIANGLE_FAN_NUM;
	float currentAngle = -SIGHT_ANGLE;
	for (int i = 0;i < TRIANGLE_FAN_NUM;i++)
	{

		MATRIX Right = MGetRotY((currentAngle + PerAngle) * DegToRad);
		MATRIX Left = MGetRotY(currentAngle * DegToRad);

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
		VECTOR3 rightEnd = VScale(RightSight, CAN_FIND_PLAYER_DIS) + pos_;
		VECTOR3 leftEnd = VScale(LeftSight, CAN_FIND_PLAYER_DIS) + pos_;
		for (int j = 1;j <= CAN_FIND_PLAYER_DIS;j++)
		{

			if (!IsBlockedRight) {
				int rx = 0, rz = 0;
				checkPos = VAdd(pos_, VScale(RightSight, j));
				stage_->PosToMap(checkPos, rx, rz, currentFloor_);
				if (!stage_->IsOnMap(rx, rz, currentFloor_) || stage_->GetMapNumber(rx, rz, currentFloor_) == WALL)
				{
					checkPos = VAdd(pos_, VScale(RightSight, j - 1));
					rightEnd = checkPos;
					IsBlockedRight = true;
				}
				checkPos = VZero;
			}
			if (!IsBlockedLeft)
			{
				int lx = 0, lz = 0;

				checkPos = VAdd(pos_, VScale(LeftSight, j));
				stage_->PosToMap(checkPos, lx, lz, currentFloor_);
				if (!stage_->IsOnMap(lx, lz, currentFloor_) || stage_->GetMapNumber(lx, lz, currentFloor_) == WALL)
				{
					checkPos = VAdd(pos_, VScale(LeftSight, j - 1));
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

	DrawAngryGauge(attention_.GetDiscoveredAmount());

}

bool Enemy::FindPlayerRunning()
{
	return player_->IsDashing();
}



void Enemy::ChangeState(EnemyBehaviour nextBe)
{
	if (currentState_ != nullptr&&nextBe==behaviour_)
		return;

	EnemyState* next = nullptr;

	switch (nextBe)
	{
	case EnemyBehaviour::Patrol:
		next = &patrol_;
		break;

	case EnemyBehaviour::Attention:
		next = &attention_;
		break;

	case EnemyBehaviour::Angry:
		next = &angry_;
		break;

	/*case EnemyBehaviour::Return:
		next = &return_;
		break;*/

	default:
		return;
	}

	if (currentState_ != nullptr)
		currentState_->Exit(*this);

	behaviour_ = nextBe;
	currentState_ = next;

	currentState_->Enter(*this);
}



//bool Enemy::Move(const VECTOR3& targetPos)
//{
//	/*VECTOR3 playerpos = player_->GetPosition();
//	VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
//	MATRIX rotation = MGetRotY(angleY_ * DegToRad);
//	forward = VTransformSR(
//		VGet(0.0f, 0.0f, 1.0f),
//		rotation
//	);
//
//	float dot = VDot(toplayer.Normalize(), forward.Normalize());
//	float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
//	float targetRate = 0.0f;
//	VECTOR3 checkPos;
//	const bool NEAR_PLAYER = (distance <= CAN_FIND_PLAYER_DIS * CAN_FIND_PLAYER_DIS);
//	const bool CAN_SIGHTNESS = (dot >= cosf(SIGHT_ANGLE * DegToRad));
//	if (NEAR_PLAYER && CAN_SIGHTNESS)
//	{
//		bool IsCollisionWall = false;
//		for (int i = 1; i <= CHECK_COUNT; ++i)
//		{
//			targetRate = static_cast<float>(i) / CHECK_COUNT;
//			checkPos = VAdd(pos_, VScale(toplayer, targetRate));
//			int x = 0, z = 0;
//			stage_->PosToMap(checkPos, x, z, currentFloor_);
//			if (stage_->GetMapNumber(x, z, currentFloor_) == WALL)
//			{
//				IsCollisionWall = true;
//				break;
//			}
//		}
//		if (!IsCollisionWall)
//		{
//			ChangeState(EnemyBehaviour::Attention);
//		}
//	}
//	if (patrolPoints_.empty())
//	{
//		patrolPoints_ = stage_->Navigation(pos_, currentFloor_, CanUseStair_);
//		currentPointIndex_ = 0;
//	}*/
//
//	
//}

bool Enemy::MoveTo(const VECTOR3& targetPos)
{
	VECTOR3 distance = VSub(targetPos, pos_);
	if (distance.Size() < 1.0f)
	{
		return true;
	}
	dir_ = dir_ + distance.Normalize();
	RotateTo(targetPos);
	pos_ = pos_ + dir_ * MOVESPEED;
	dir_ = VECTOR3{ 0.0f,0.0f,0.0f };
	
	return false;
}
bool Enemy::CanSeePlayer()
{
	VECTOR3 playerpos = GetPlayerPosition();
	VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
	MATRIX rotation = MGetRotY(angleY_ * DegToRad);
	forward = VTransformSR(
		VGet(0.0f, 0.0f, 1.0f),
		rotation
	);
	float dot = VDot(toplayer.Normalize(), forward.Normalize());
	float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
	float targetRate = 0.0f;
	VECTOR3 checkPos;
	const bool NEAR_PLAYER = (distance <= CAN_FIND_PLAYER_DIS * CAN_FIND_PLAYER_DIS);
	const bool CAN_SIGHTNESS = (dot >= cosf(SIGHT_ANGLE * DegToRad));
	if (NEAR_PLAYER && CAN_SIGHTNESS)
	{
		for (int i = 1; i <= CHECK_COUNT; ++i)
		{
			targetRate = static_cast<float>(i) / CHECK_COUNT;
			checkPos = VAdd(pos_, VScale(toplayer, targetRate));
			int x = 0, z = 0;
			stage_->PosToMap(checkPos, x, z, currentFloor_);
			if (stage_->GetMapNumber(x, z, currentFloor_) == WALL)
			{
				return false;
			}
		}
		return true;
	}
	else
	{
		return false;
	}
}
std::vector<VECTOR3> Enemy::GetPatrolPoints()
{
	return stage_->Navigation(pos_, currentFloor_, CanUseStair_);
}

VECTOR3 Enemy::GetPlayerPosition() const
{
	//Player* player = FindGameObject<Player>();
	VECTOR3 playerPos = {};
	if(player_) playerPos = player_->GetPosition();
	return playerPos;
}

//void Enemy::UpdatePatrol()
//{
//	switch (patrolState_)
//	{
//	case PatrolState::Moving:
//	{
//		ChangeAnimation(static_cast<int>(EnemyAnimation::Walk));
//		VECTOR3 playerpos = player_->GetPosition();
//		VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
//		MATRIX rotation = MGetRotY(angleY_ * DegToRad);
//		forward = VTransformSR(
//			VGet(0.0f, 0.0f, 1.0f),
//			rotation
//		);
//
//		float dot = VDot(toplayer.Normalize(), forward.Normalize());
//		float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
//		float targetRate = 0.0f;
//		VECTOR3 checkPos;
//		const bool NEAR_PLAYER = (distance <= CAN_FIND_PLAYER_DIS * CAN_FIND_PLAYER_DIS);
//		const bool CAN_SIGHTNESS = (dot >= cosf(SIGHT_ANGLE * DegToRad));
//		if (NEAR_PLAYER && CAN_SIGHTNESS)
//		{
//			bool IsCollisionWall = false;
//			for (int i = 1; i <= CHECK_COUNT; ++i)
//			{
//				targetRate = static_cast<float>(i) / CHECK_COUNT;
//				checkPos = VAdd(pos_, VScale(toplayer, targetRate));
//				int x = 0, z = 0;
//				stage_->PosToMap(checkPos, x, z, currentFloor_);
//				if (stage_->GetMapNumber(x, z, currentFloor_) == WALL)
//				{
//					IsCollisionWall = true;
//					break;
//				}
//			}
//			if (!IsCollisionWall)
//			{
//				state_ = EnemyState::Attention;
//			}
//		}
//		if (patrolPoints_.empty())
//		{
//			patrolPoints_ = stage_->Navigation(pos_, currentFloor_, CanUseStair_);
//			currentPointIndex_ = 0;
//		}
//		else
//		{
//			stage_ = FindGameObject<Stage>();
//		}
//		if (patrolPoints_.size() > 0) {
//			VECTOR3 targetPoint = patrolPoints_[currentPointIndex_];
//			VECTOR3 distance = VSub(targetPoint, pos_);
//			if (distance.Size() < 1.0f)
//			{
//				++currentPointIndex_;
//				if (currentPointIndex_ >= patrolPoints_.size()) {
//					ChangeAnimation(static_cast<int>(EnemyAnimation::Idle));
//					patrolState_ = PatrolState::Waiting;
//					currentPointIndex_ = 0;
//				}
//				break;
//			}
//			dir_ = dir_ + distance.Normalize();
//			float angleRad = atan2f(distance.x, distance.z);
//			targetAngleY_ = angleRad * (180.0f / DX_PI_F);
//			angleY_ += ROTATESPEED;
//
//			angleY_ = Lerp(angleY_, AngleOptimizer(angleY_, targetAngleY_), TURN_RATE);
//
//			pos_ = pos_ + dir_ * MOVESPEED;
//			dir_ = VECTOR3{ 0.0f,0.0f,0.0f };
//		}
//		break;
//	}
//	case PatrolState::Waiting:
//		++waitTimer_;
//		if (waitTimer_ >= WAIT_TIMER)
//		{
//			// 今来た道を逆順にする
//			std::reverse(patrolPoints_.begin(), patrolPoints_.end());
//
//			currentPointIndex_ = 0;
//			waitTimer_ = 0;
//			patrolState_ = PatrolState::Moving;
//		}
//		break;
//	default:
//		break;
//	}
//}

//void Enemy::UpdateAttention()
//{
//	VECTOR3 playerpos = player_->GetPosition();
//	VECTOR3 toplayer = { playerpos.x - pos_.x,playerpos.y - pos_.y,playerpos.z - pos_.z };
//	float distance = powf(toplayer.x, 2) + powf(toplayer.y, 2) + powf(toplayer.z, 2);
//	if (distance > CAN_FIND_PLAYER_DIS * CAN_FIND_PLAYER_DIS)
//	{
//		state_ = EnemyState::Patrol;
//		FindPlayerRun = false;
//		return;
//	}
//	if (player_->IsDashing())
//	{
//		// プレイヤーがダッシュ中なら怒りゲージを増加させる
//		Discoveredamount_ += ANGRY_GAUGE_INCREASE;
//		Discoveredamount_ = Lerp(Discoveredamount_, 1.0f, 0.1f);
//		FindPlayerRun = true;
//		if (Discoveredamount_ >= 1.0f) {
//			Discoveredamount_ = 0.0f;
//		}
//	}
//	float angleRad = atan2f(toplayer.x, toplayer.z);
//	targetAngleY_ = angleRad * (180.0f / DX_PI_F);
//	angleY_ += ROTATESPEED;
//	angleY_ = Lerp(angleY_, AngleOptimizer(angleY_, targetAngleY_), TURN_RATE);
//	forward = VTransformSR(
//		VGet(0.0f, 0.0f, 1.0f),
//		MGetRotY(angleY_ * DegToRad)
//	);
//}

void Enemy::UpdateReturning()
{


}

void Enemy::UpdateAngry()
{


}

void Enemy::RotateTo(const VECTOR3& targetPos)
{
	VECTOR3 toTarget = { targetPos.x - pos_.x,targetPos.y - pos_.y,targetPos.z - pos_.z };
	float angleRad = atan2f(toTarget.x, toTarget.z);
	targetAngleY_ = angleRad * (180.0f / DX_PI_F);
	//angleY_ += ROTATESPEED;
	angleY_ = Lerp(angleY_, AngleOptimizer(angleY_, targetAngleY_), TURN_RATE);
	forward = VTransformSR(
		VGet(0.0f, 0.0f, 1.0f),
		MGetRotY(angleY_ * DegToRad)
	);
}

bool Enemy::ConsumePenalty()
{
	bool result = penaltyRequested_;
	penaltyRequested_ = false;
	return result;
}


void Enemy::DrawAngryGauge(float GaugeRate)
{
	//怒りゲージの描画(ビルボード)
	VECTOR3 toCamera = VSub(camera_->GetPosition(), pos_);
	VECTOR3 up = VGet(0.0f, 1.0f, 0.0f);
	VECTOR3 right = VCross(toCamera.Normalize(), up);// カメラの方向に垂直な右方向ベクトルを計算
	right = right.Normalize();// 正規化して長さを1にする
	up = VCross(toCamera.Normalize(), right);// カメラの方向に垂直な上方向ベクトルを計算
	VECTOR3 center = VAdd(pos_, DRAW_GAUGE_POS);
	right = VScale(right, RADIUS * 5);// 右方向ベクトルを半径分スケーリング
	up = VScale(up, 10.0f);// 上方向ベクトルを高さ分スケーリング
	VECTOR3 topLeft = VAdd(center, VAdd(up, VScale(right, -1.0f)));
	VECTOR3 bottomLeft = VSub(VSub(center, right), up);//center-right-up
	//右側は動かす
	VECTOR3 topRight = VAdd(center, VAdd(up, right));
	VECTOR3 bottomRight = VSub(VAdd(center, right), up);//center+right-up
	// 右側のX座標を怒りゲージの割合に応じて補間
	VECTOR3 gaugeTopRight = Lerp(topLeft, topRight, GaugeRate);
	VECTOR3 gaugeBottomRight = Lerp(bottomLeft, bottomRight, GaugeRate);
	//黒色ゲージ表示
	DrawTriangle3D(topLeft, topRight, bottomLeft, GetColor(0, 0, 0), TRUE);
	DrawTriangle3D(bottomLeft, topRight, bottomRight, GetColor(0, 0, 0), TRUE);
	//赤色ゲージ表示
	DrawTriangle3D(topLeft, gaugeTopRight, bottomLeft, GetColor(255, 0, 0), TRUE);
	DrawTriangle3D(bottomLeft, gaugeTopRight, gaugeBottomRight, GetColor(255, 0, 0), TRUE);
}

