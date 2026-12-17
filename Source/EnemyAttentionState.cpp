#include "EnemyAttentionState.h"
#include"Enemy.h"
EnemyAttentionState::EnemyAttentionState()
{
}

void EnemyAttentionState::Enter(Enemy& enemy)
{
	enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Idle));
	DiscoveredAmount_ = 0;
}

void EnemyAttentionState::Update(Enemy& enemy)
{
	if (!enemy.CanSeePlayer()) 
	{
		enemy.ChangeState(EnemyBehaviour::Patrol);
		return;
	}
}

void EnemyAttentionState::Exit(Enemy& enemy)
{

}
