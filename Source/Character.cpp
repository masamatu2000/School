#include "Character.h"
#include "DataHolder.h"
#include<assert.h>
namespace {
	const float LIGHT_HEIGHT = 100.0f;
	const float LIGHT_RANGE = 100.0f;
}
Character::Character()
{
	hModel_= -1;
	pos_ = VZero;
	angleY_ = 0;
	dir_ = VZero;
	Active_ = false;
	radius_ = 0;
	hModel_ = -1;
	currentAnimIndex_ = -1;  // アニメーション番号
	attachAnimIndex_ = -1;   // アタッチ番号
	animTime_ = 0;        // 現在の再生時間
	animTotalTime_ = 0;   // 総再生時間
	
}

Character::Character(int x, int y) : Character()
{
	pos_ = VECTOR3(x, y, 0);
}

Character::~Character()
{
	if (hModel_ > 0) {
		DeleteGraph(hModel_);
	}
}

void Character::Draw()
{
	
}

void Character::UpdateAnimation()
{
	animTime_++;
	if (animTime_ > animTotalTime_)
	{
		animTime_ = 0;
	}

	MV1SetAttachAnimTime(hModel_, attachAnimIndex_, animTime_);
}

void Character::ChangeAnimation(int animIndex)
{
	if (currentAnimIndex_ == animIndex) {
		return;
	}
	if (attachAnimIndex_ != -1)
	{
		MV1DetachAnim(hModel_, attachAnimIndex_);
	}
	attachAnimIndex_ = MV1AttachAnim(hModel_, animIndex);
	currentAnimIndex_ = animIndex;
	animTime_ = 0;
	animTotalTime_ = MV1GetAttachAnimTotalTime(hModel_, attachAnimIndex_);
}

float Character::AngleOptimizer(float currentAngle, float targetAngle)
{
	if (targetAngle - currentAngle > 180.0f) {
		targetAngle -= 360.0f;
	}
	else if (targetAngle - currentAngle < -180.0f) {
		targetAngle += 360.0f;
	}
	return targetAngle;
}

float Character::Lerp(float start, float end, float t)
{
	return start + (end - start) * t;
}

VECTOR3 Character::Lerp(const VECTOR3& start, const VECTOR3& end, float t)
{
	return VECTOR3{
		Lerp(start.x, end.x, t),
		Lerp(start.y, end.y, t),
		Lerp(start.z, end.z, t)
	};
}

void Character::SetupModelMaterial(int modelHandle)
{
	int materialNum = MV1GetMaterialNum(modelHandle);

	for (int i = 0; i < materialNum; ++i)
	{
		// 元の拡散光色を取得
		COLOR_F diffuse = MV1GetMaterialDifColor(modelHandle, i);

		// 環境光でも元の材質の色を反映させる
		MV1SetMaterialAmbColor(modelHandle, i, diffuse);

		// 鏡面反射光を抑える
		MV1SetMaterialSpcColor(
			modelHandle, i, GetColorF(0.1f, 0.1f, 0.1f, 1.0f));
	}
}
