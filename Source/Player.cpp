#include "Player.h"
#include"Screen.h"
#include<cassert>
#include"Stage.h"
#include"Camera.h"
#include<cmath>
namespace {
	const float NORMAL_SPEED = 1.0f;
	const float DASH_SPEED = 3.0f;
	const float GRAVITY = 9.8f/60.0f;
	const float PLAYER_RADIUS = 20.0f;
	const int CAMERA_SPACE = 10.0f;
	const float PLAYER_SCALE = 48.3f;
	const float MODEL_ROTATION_OFFSET = 180.0f;
	const float LERP_RATE = 0.1f;
}


Player::Player()
{

}

Player::Player(const VECTOR3& pos,const int&floorIndex)
{
	pos_ = pos;
	stage_ = FindGameObject<Stage>();
	IsGoal_ = false;
	IsDashed_ = false;
	angleY_ = 0;
	targetAngle_ = 0;
	currentFloor_ = floorIndex;
	canUseLanding_ = false;
	radius_ = PLAYER_RADIUS;
	SpeedLineImage_ = LoadGraph("Assets/Model/SpeedLines.png");
	hModel_ = MV1LoadModel("Assets/Model/Students.mv1");
	assert(hModel_!=-1);
	
	currentAnimIndex_=-1;  // アニメーション番号
	attachAnimIndex_=-1;   // アタッチ番号
	animTime_=0;        // 現在の再生時間
	animTotalTime_=0;   // 総再生時間
	ChangeAnimation(2);
	camera_ = FindGameObject<Camera>();
}

Player::~Player()
{
}

void Player::Update()
{
	if (!Active_)
	{
		return;
	}
	if (stage_ != nullptr)
	{
		IsGoal_ = stage_->IsGoal(pos_, currentFloor_);
	}
	else {
		stage_ = FindGameObject<Stage>();
	}
	if(camera_ == nullptr)
	{
		camera_ = FindGameObject<Camera>();
	}
	float moveSpeed = NORMAL_SPEED;
	IsDashed_ = false;
	dir_ = VGet(0.0f, 0.0f, 0.0f);
	if (CheckHitKey(KEY_INPUT_D)) {
		dir_ = VAdd(dir_, VTransformSR(VGet(1.0f, 0.0f, 0.0f), camera_->GetRotation()));
	}
	if (CheckHitKey(KEY_INPUT_A)) {
		dir_ = VAdd(dir_, VTransformSR(VGet(-1.0f, 0.0f, 0.0f), camera_->GetRotation()));
	}
	VECTOR3 moveDir = VTransformSR(VGet(0.0f, 0.0f, 1.0f), camera_->GetRotation());
	MATRIX rotation = MGetRotY(targetAngle_ * DegToRad);

	VECTOR3 forward = VTransformSR(
		VGet(0.0f, 0.0f, 1.0f),
		rotation
	);
	

	if (CheckHitKey(KEY_INPUT_LSHIFT) || CheckHitKey(KEY_INPUT_RSHIFT)) {
		IsDashed_ = true;
		moveSpeed = DASH_SPEED;
	}
	if (CheckHitKey(KEY_INPUT_W)) {
		dir_ = VAdd(dir_, moveDir);
	}
	if (CheckHitKey(KEY_INPUT_S)) {
		dir_ = VAdd(dir_,moveDir * -1);
	}
	//重力追加
	//床との接触判定
	// 重力を反映
	pos_.y -= GRAVITY;
	// 床高さは別の変数で受け取る
	float groundHeight = pos_.y;
	if(VSize(dir_)>0)	dir_ = dir_.Normalize() * NORMAL_SPEED * moveSpeed;

	stage_->Collision(
		pos_, dir_, groundHeight,radius_, currentFloor_,stairIndex_
	);
	if (VSize(dir_) > 0)
	{
		
		targetAngle_ = std::atan2(dir_.x, dir_.z) / DegToRad;
		if (IsDashed_) {
			ChangeAnimation(static_cast<int>(PlayerAnimation::Run));
		}
		else {
			ChangeAnimation(static_cast<int>(PlayerAnimation::Walk));
		}
	}
	else {
		ChangeAnimation(static_cast<int>(PlayerAnimation::Idle));
	}
	pos_ = VAdd(pos_, dir_);
	pos_.y = groundHeight;
	stage_->Navigation(pos_, currentFloor_, true,true);
	UpdateAnimation();
	stage_->UpdateGuide(pos_, currentFloor_);
}

void Player::Draw()
{

	SetUseLighting(FALSE);
	
	
	MV1SetScale(hModel_, VGet(PLAYER_SCALE, PLAYER_SCALE,PLAYER_SCALE));

	VECTOR3 modelPos = pos_;
	
	angleY_ = Lerp(angleY_, AngleOptimizer(angleY_,targetAngle_), LERP_RATE);
	MV1SetPosition(hModel_, modelPos);

	MV1SetRotationXYZ(
		hModel_,
		VGet(0.0f, (angleY_ + MODEL_ROTATION_OFFSET) * DegToRad, 0.0f)
	);

	MV1DrawModel(hModel_);
	SetUseLighting(TRUE);
}

void Player::DrawSpeedLines()
{
	if (!IsDashed_)
		return;
	DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, SpeedLineImage_, true);
}




