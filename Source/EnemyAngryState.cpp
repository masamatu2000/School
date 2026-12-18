#include "EnemyAngryState.h"
#include"Enemy.h"
namespace {
	const int ANGRY_TIME = 60 * 3;
}
EnemyAngryState::EnemyAngryState()
{
}

void EnemyAngryState::Enter(Enemy& enemy)
{
	//怒らせるアニメーション（とりあえず今はIdle）
	enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Idle));
	enemy.RequestPenalty();
}

void EnemyAngryState::Update(Enemy& enemy)
{
	timer++;
	enemy.RotateTo(enemy.GetPlayerPosition());
	if (timer >= ANGRY_TIME)
	{
		enemy.ChangeState(EnemyBehaviour::Patrol);
	}
}

void EnemyAngryState::Exit(Enemy& enemy)
{

}
