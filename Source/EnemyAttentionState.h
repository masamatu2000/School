#pragma once
#include "EnemyState.h"
class EnemyAttentionState : public EnemyState
{
public:
	EnemyAttentionState();
	~EnemyAttentionState()override {};
	void Enter(Enemy& enemy) override;
	void Update(Enemy& enemy) override;
	void Exit(Enemy& enemy) override;
	float GetDiscoveredAmount() const { return DiscoveredAmount_; };
private:
	float DiscoveredAmount_=0;
};