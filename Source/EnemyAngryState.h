#pragma once
#include "EnemyState.h"
class Enemy;
class EnemyAngryState : public EnemyState
{
public:
	EnemyAngryState();
	~EnemyAngryState()override {};
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy) override;
	void Exit(Enemy& enemy) override;
private:
	int timer = 0;
};