#pragma once
#include"Character.h"

class Stage;
class Camera;
enum class PlayerAnimation
{
	Idle = 2,
	Walk = 4,
	Run = 5,
	Sprint = 18
};
class Player : public Character
{
public:
	Player();
	Player(const VECTOR3& pos,const int&floorIndex);
	~Player();
	void Update() override;
	void Draw() override;
	bool IsDashing(){ return IsDashed_; }
	bool DidArrivalGoal() { return IsGoal_; }
	void DrawSpeedLines();
	void DrawShadows();
	int GetStairIndex() const { return stairIndex_; }
private:
	bool IsDashed_;
	bool IsGoal_;
	Stage* stage_;
	bool canUseLanding_;
	int SpeedLineImage_;
	Camera* camera_;
	float targetAngle_;
	int stairIndex_ = -1;
	int shadowHandle_ = -1;
	float  groundHeight_;
};
