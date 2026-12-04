#include "Player.h"
#include"Screen.h"
#include<cassert>
namespace {
	const float NORMAL_SPEED = 1.0f;
	const float DASH_SPEED = 2.0f;
	const float GRAVITY = 9.8f/60.0f;
	const float PLAYER_RADIUS = 20.0f;
	const int CAMERA_SPACE = 10.0f;
	const float PLAYER_SCALE = 48.3f;
	const float MODEL_ROTATION_OFFSET = 180.0f;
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
	currentFloor_ = floorIndex;
	canUseLanding_ = false;
	radius_ = PLAYER_RADIUS;
	SpeedLineImage_ = LoadGraph("Assets/Model/SpeedLines.png");
	modelHandle_ = MV1LoadModel("Assets/Model/Students.mv1");
	assert(modelHandle_!=-1);
	
	currentAnimIndex_=-1;  // アニメーション番号
	attachAnimIndex_=-1;   // アタッチ番号
	animTime_=0;        // 現在の再生時間
	animTotalTime_=0;   // 総再生時間
	ChangeAnimation(2);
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
	float moveSpeed = NORMAL_SPEED;
	IsDashed_ = false;
	
	if (CheckHitKey(KEY_INPUT_D)) {
		angleY_ += 1.0f;
	}
	if (CheckHitKey(KEY_INPUT_A)) {
		angleY_ -= 1.0f;
	}

	MATRIX rotation = MGetRotY(angleY_ * DegToRad);

	VECTOR3 forward = VTransformSR(
		VGet(0.0f, 0.0f, 1.0f),
		rotation
	);
	dir_ = VGet(0.0f, 0.0f, 0.0f);

	if (CheckHitKey(KEY_INPUT_LSHIFT) || CheckHitKey(KEY_INPUT_RSHIFT)) {
		IsDashed_ = true;
		moveSpeed = DASH_SPEED;
	}
	if (CheckHitKey(KEY_INPUT_W)) {
		dir_ = VAdd(dir_, VScale(forward, moveSpeed));
	}
	if (CheckHitKey(KEY_INPUT_S)) {
		dir_ = VAdd(dir_, VScale(forward * -1, moveSpeed));
	}
	//重力追加
	//床との接触判定
	// 重力を反映
	pos_.y -= GRAVITY;
	// 床高さは別の変数で受け取る
	float groundHeight = pos_.y;
	stage_->Collision(
		pos_, dir_, groundHeight,radius_, currentFloor_
	);
	if (VSize(dir_) > 0)
	{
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
}

void Player::Draw()
{

	
	MV1SetScale(modelHandle_, VGet(PLAYER_SCALE, PLAYER_SCALE,PLAYER_SCALE));

	VECTOR3 modelPos = pos_;
	

	MV1SetPosition(modelHandle_, modelPos);

	MV1SetRotationXYZ(
		modelHandle_,
		VGet(0.0f, (angleY_ + MODEL_ROTATION_OFFSET) * DegToRad, 0.0f)
	);

	MV1DrawModel(modelHandle_);

}

void Player::DrawSpeedLines()
{
	if (!IsDashed_)
		return;
	DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT,SpeedLineImage_, true);
	
}

void Player::UpdateAnimation()
{
	animTime_++;
	if (animTime_ > animTotalTime_)
	{
		animTime_ = 0;
	}
	
	MV1SetAttachAnimTime(modelHandle_, attachAnimIndex_, animTime_);
}

void Player::ChangeAnimation(int animIndex)
{
	if (currentAnimIndex_== animIndex) {
		return;
	}
	if (attachAnimIndex_ != -1)
	{
		MV1DetachAnim(modelHandle_, attachAnimIndex_);
	}
	attachAnimIndex_=MV1AttachAnim(modelHandle_, animIndex);
	currentAnimIndex_ = animIndex;
	animTime_ = 0;
	animTotalTime_ = MV1GetAttachAnimTotalTime(modelHandle_,attachAnimIndex_);
}
