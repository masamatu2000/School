#include "EnemyPatrolState.h"
#include"Enemy.h"
namespace 
{
    const int WAIT_TIMER=180.0f;
}
EnemyPatrolState::EnemyPatrolState()
{
  
}

void EnemyPatrolState::Enter(Enemy& enemy)
{
   
    enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Walk));
    if (patrolPoints_.empty())
    {
        patrolPoints_ = enemy.GetPatrolPoints();
        currentPointIndex_ = 0;
    }
}

void EnemyPatrolState::Update(Enemy& enemy)
{
    if (enemy.CanSeePlayer())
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
    bool isIndexInRange = currentPointIndex_ >= 0 && currentPointIndex_ < patrolPoints_.size();
    enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Walk));
    if (isIndexInRange &&enemy.MoveTo(patrolPoints_[currentPointIndex_]))
    {
        currentPointIndex_++;
        if (currentPointIndex_ >= patrolPoints_.size()) ps_ = PatrolState::Waiting;
    }
}

void EnemyPatrolState::PatrolIdle(Enemy& enemy)
{
    enemy.ChangeAnimation(static_cast<int>(EnemyAnimation::Idle));
    timer++;
    if (timer >= WAIT_TIMER)
    {
        currentPointIndex_ = 0;
        std::reverse(patrolPoints_.begin(), patrolPoints_.end());
        ps_= PatrolState::Moving;
        timer= 0;
    }
}

