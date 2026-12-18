#include "EnemyAttentionState.h"
#include"Enemy.h"
constexpr float FPS = 60.0f;
constexpr float ANGRY_TIME = 1.5f;

constexpr float ANGRY_GAUGE_INCREASE = 1.0f / (FPS * ANGRY_TIME);
EnemyAttentionState::EnemyAttentionState()
{
}

void EnemyAttentionState::Enter(Enemy& enemy)
{
	enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Idle));
}

void EnemyAttentionState::Update(Enemy& enemy)
{
	if (!enemy.CanSeePlayer()) 
	{
		enemy.ChangeState(EnemyBehaviour::Patrol);
		return;
	}
	enemy.RotateTo(enemy.GetPlayerPosition());
	if (enemy.FindPlayerRunning())
	{
		DiscoveredAmount_ += ANGRY_GAUGE_INCREASE;
	}
	if (DiscoveredAmount_ >= 1.0f)
	{
		DiscoveredAmount_ = 0.0f;
		enemy.ChangeState(EnemyBehaviour::Angry);
	}
}

void EnemyAttentionState::Exit(Enemy& enemy)
{

}
