#include "Player.h"
#include"Screen.h"
#include<cassert>
#include"Stage.h"
#include"Camera.h"
#include<cmath>
namespace {
	const float NORMAL_SPEED = 2.0f;
	const float DASH_SPEED = 5.0f;
	const float GRAVITY = 9.8f/60.0f;
	const float PLAYER_RADIUS = 20.0f;
	const int CAMERA_SPACE = 10.0f;
	const float PLAYER_SCALE = 48.3f;
	const float MODEL_ROTATION_OFFSET = 180.0f;
	const float LERP_RATE = 0.1f;
	const float LIGHT_HEIGHT = 100.0f;
	const float LIGHT_RANGE = 200.0f;
}
using namespace STAGE_DATA;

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
	SetupModelMaterial(hModel_);
	shadowHandle_ = LoadGraph("Assets/Model/Shadow.png");
	assert(shadowHandle_ != -1);
	currentAnimIndex_=-1;  // アニメーション番号
	attachAnimIndex_=-1;   // アタッチ番号
	animTime_=0;        // 現在の再生時間
	animTotalTime_=0;   // 総再生時間
	ChangeAnimation(2);
	camera_ = FindGameObject<Camera>();
	SetLightDifColorHandle(
		lightHandle_, GetColorF(0.6f, 0.6f, 0.6f, 1.0f));

	SetLightAmbColorHandle(
		lightHandle_, GetColorF(0.0f, 0.0f, 0.0f, 1.0f));

	SetLightSpcColorHandle(
		lightHandle_, GetColorF(0.0f, 0.0f, 0.0f, 1.0f));
	groundHeight_ = pos_.y;
}

Player::~Player()
{
	if (lightHandle_ != -1)
	{
		DeleteLightHandle(lightHandle_);
	}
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
	groundHeight_ = pos_.y;
	if(VSize(dir_)>0)	dir_ = dir_.Normalize() * NORMAL_SPEED * moveSpeed;

	stage_->Collision(
		pos_, dir_, groundHeight_,radius_, currentFloor_,stairIndex_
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
	pos_.y = groundHeight_;
	VECTOR3 lightPos = VAdd(
		pos_, VGet(0.0f, LIGHT_HEIGHT, 0.0f));

	SetLightPositionHandle(lightHandle_, lightPos);
	stage_->Navigation(pos_, currentFloor_, true,true);
	UpdateAnimation();
	stage_->UpdateGuide(pos_, currentFloor_);
}

void Player::Draw()
{
	DrawShadows();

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

void Player::DrawShadows()
{
	auto makeVertex = [](const VECTOR3& pos, float u, float v)
		{
			VERTEX3D vertex{};
			vertex.pos = pos;
			vertex.norm = VGet(0.0f, 1.0f, 0.0f);
			vertex.dif = GetColorU8(255, 255, 255, 255);
			vertex.u = u;
			vertex.v = v;
			return vertex;
		};
	const float SHADOW_SIZE = 50.0f;
	const float SHADOW_OFFSET_Y = 0.5f;
	VECTOR3 shadowPos = VGet(
		pos_.x,
		groundHeight_ + SHADOW_OFFSET_Y,
		pos_.z
	);
	VECTOR3 leftBack = shadowPos;
	leftBack.x -= SHADOW_SIZE * 0.5f;
	leftBack.z += SHADOW_SIZE * 0.5f; 

	VECTOR3 leftFront = shadowPos;
	leftFront.x -= SHADOW_SIZE * 0.5f;
	leftFront.z -= SHADOW_SIZE * 0.5f;

	VECTOR3 rightBack = shadowPos;
	rightBack.x += SHADOW_SIZE * 0.5f;
	rightBack.z += SHADOW_SIZE * 0.5f; 

	VECTOR3 rightFront = shadowPos;
	rightFront.x += SHADOW_SIZE * 0.5f;
	rightFront.z -= SHADOW_SIZE * 0.5f;
	VERTEX3D vertices[6] = {
	makeVertex(leftBack,   0.0f, 0.0f),
	makeVertex(rightBack,  1.0f, 0.0f),
	makeVertex(leftFront,  0.0f, 1.0f),

	makeVertex(leftFront,  0.0f, 1.0f),
	makeVertex(rightBack,  1.0f, 0.0f),
	makeVertex(rightFront, 1.0f, 1.0f)
	};
	SetUseLighting(FALSE);
	
	DrawPolygon3D(vertices, 2, shadowHandle_, TRUE);

	SetUseLighting(TRUE);
}




