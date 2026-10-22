#pragma once
#include"Character.h"
class Player : public Character
{
public:
	Player();
	Player(const VECTOR3& pos);
	~Player();
	void Update() override;
	void Draw() override;
	bool IsDashing() const { return IsDashed_; }

private:
	bool IsDashed_;

};
