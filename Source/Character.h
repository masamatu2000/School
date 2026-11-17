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
protected:
	int hModel_;
	VECTOR3 pos_;
	float angleY_;
	VECTOR3 dir_;
	bool Active_;
	int currentFloor_;
	int radius_;
};




























