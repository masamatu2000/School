#pragma once
#include "EnemyState.h"
#include"../Library/myDxLib.h"
#include<vector>
class Enemy;
enum class PatrolState
{
    Moving,     // 巡回地点へ移動
    Waiting     // 巡回地点で待機
};

class EnemyPatrolState :
    public EnemyState
{
public:
    EnemyPatrolState();
    ~EnemyPatrolState()override {};
    void Enter(Enemy& enemy) override;
    void Update(Enemy& enemy) override;
    void Exit(Enemy& enemy) override;
    void PatrolMove(Enemy& enemy);
    void PatrolIdle(Enemy& enemy);
private:
    PatrolState ps_;
    int currentPointIndex_ = 0;
    std::vector<VECTOR3> patrolPoints_;// 巡回地点の座標
};
