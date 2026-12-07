#pragma once
#include"Character.h"
#include"Stage.h"
class Stage;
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
private:
	bool IsDashed_;
	bool IsGoal_;
	Stage* stage_;
	bool canUseLanding_;
	int SpeedLineImage_;
};
