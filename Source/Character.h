#pragma once
#include "../Library/GameObject.h"


class Character : public GameObject {
public:
	Character();
	Character(int x, int y);
	virtual ~Character();
	virtual void Draw() override;
	VECTOR3 GetPosition() const { return pos_; }
	virtual void SetActive(bool IsActive) { Active_ = IsActive; }
	float GetRotationY() { return angleY_; }
	int GetCurrentFloor() { return currentFloor_; }
	void UpdateAnimation();
	void ChangeAnimation(int animIndex);
	float AngleOptimizer(float currentAngle, float targetAngle);
	float Lerp(float start, float end, float t);
	VECTOR3 Lerp(const VECTOR3& start, const VECTOR3& end, float t);
	void SetupModelMaterial(int modelHandle);
protected:
	VECTOR3 pos_;
	float angleY_;
	VECTOR3 dir_;
	bool Active_;
	int currentFloor_;
	int radius_;
	// アニメーション関連
	int hModel_;
	int currentAnimIndex_;  // アニメーション番号
	int attachAnimIndex_;   // アタッチ番号
	float animTime_;        // 現在の再生時間
	float animTotalTime_;   // 総再生時間
	int lightHandle_ = -1;
};




























