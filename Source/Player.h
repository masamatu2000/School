#pragma once
#include"Character.h"
#include"Stage.h"
class Stage;
class Player : public Character
{
public:
	Player();
	Player(const VECTOR3& pos);
	~Player();
	void Update() override;
	void Draw() override;
	bool IsDashing() const { return IsDashed_; }
	bool DidArrivalGoal() { return IsGoal_; }
private:
	bool IsDashed_;
	bool IsGoal_;
	Stage* stage_;
};
