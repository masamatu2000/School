#pragma once
#include"Character.h"
#include"Stage.h"
class Stage;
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

private:
	bool IsDashed_;
	bool IsGoal_;
	Stage* stage_;
	bool canUseLanding_;
};
