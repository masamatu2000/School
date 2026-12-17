#include "EnemyPatrolState.h"
#include"Enemy.h"

EnemyPatrolState::EnemyPatrolState()
{
    ps_ = PatrolState::Moving;
}

void EnemyPatrolState::Enter(Enemy& enemy)
{
    enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Walk));
    patrolPoints_=enemy.GetPatrolPoints();
}

void EnemyPatrolState::Update(Enemy& enemy)
{
    if (enemy.CanSeePlayer())
    {
        enemy.ChangeState(EnemyBehaviour::Attention);
        return;
    }
    if (enemy.DidFindPlayerRunning())
    {
        enemy.ChangeState(EnemyBehaviour::Attention);
        return;
    }
    switch (ps_)
    {
    case PatrolState::Moving:
        PatrolMove(enemy);
        break;
    case PatrolState::Waiting:
        PatrolIdle(enemy);
        break;
    default:
        break;
    }
}

void EnemyPatrolState::Exit(Enemy& enemy)
{
}

void EnemyPatrolState::PatrolMove(Enemy& enemy)
{
    if (enemy.MoveTo(patrolPoints_[currentPointIndex_]))
    {
        currentPointIndex_++;
        if (currentPointIndex_ >= patrolPoints_.size()) ps_ = PatrolState::Waiting;
    }
}

void EnemyPatrolState::PatrolIdle(Enemy& enemy)
{
    currentPointIndex_ = 0;
    std::reverse(patrolPoints_.begin(), patrolPoints_.end());
}

