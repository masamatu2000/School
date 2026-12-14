#pragma once
#include"../Library/GameObject.h"
#include"Player.h"
#include"StageCollision.h"
#include"Stage.h"
class Player;
class StageCollision;
class Stage;
class Camera :public GameObject{
public:
	Camera();
	void Update()override;
	VECTOR3 GetPosition() { return pos_; }
	MATRIX GetRotation() { return MGetRotY(angle_Y * DegToRad); }
private:
	float CameraLerp(float start, float end, float t);
	VECTOR3 pos_;
	VECTOR3 target_;
	VECTOR3 offset_;
	Player* player_;
	StageCollision* collision_;
	Stage* stage_;
	float currentRate_ = 0.0f;
	float previousHeight_;
	float targetHeight_;
	float angle_Y;
	float stairScale = 1.0f;
	float stairCameraHeight_ = 0.0f;
};