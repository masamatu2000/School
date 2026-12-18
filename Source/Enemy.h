#pragma once
#include"Character.h"
#include"EnemyPatrolState.h"
#include"EnemyAttentionState.h"
#include"EnemyAngryState.h"
#include<vector>
class EnemyState;
class EnemyPatrolState;
class EnemyAttentionState;
class EnemyAngryState;
enum class EnemyAnimation
{
	Idle = 2,
	Walk = 4,
	Run = 5
};
enum class PatrolState
{
	Moving,     // 巡回地点へ移動
	Waiting     // 巡回地点で待機
};
enum class EnemyBehaviour
{
	Patrol,
	Attention,
	Angry,
	Return,
	MAX
};
class Player;
class Stage;
class Camera;
class Enemy :public Character {
public:
	Enemy(const VECTOR3&pos,const int&currentIndex,const bool& CanUseStair);
	~Enemy();
	void Update()override;
	void Draw()override;
	bool FindPlayerRunning();
	bool CanSeePlayer();
	//EnemyState GetState() { return state_; }
	float GetAngryGauge() {return attention_.GetDiscoveredAmount();}
	void ChangeState(EnemyBehaviour nextBe);
	int GetCurrentPointIndex() { return currentPointIndex_; }
	void SetCurrentPointIndex(int index) { currentPointIndex_ = index; }
	bool MoveTo(const VECTOR3& targetPos);
	std::vector<VECTOR3>GetPatrolPoints();
	VECTOR3 GetPlayerPosition() const;
	void RotateTo(const VECTOR3& targetPos);
	bool ConsumePenalty();
	void RequestPenalty() { penaltyRequested_ = true; };
private:
	void UpdatePatrol();                 // 巡回処理
	void UpdateAttention();              // プレイヤーへの注目処理
	void UpdateReturning();              // 復帰処理
	void UpdateAngry();
	void DrawAngryGauge(float GaugeRate);
private:
	float targetAngleY_;//目標の回転角度
	EnemyPatrolState patrol_;
	EnemyAttentionState attention_;
	EnemyAngryState angry_;
	EnemyState* currentState_;
	EnemyBehaviour behaviour_;
	//PatrolState patrolState_;
	
	int currentPointIndex_;
	float waitTimer_;// 待機時間のタイマ－
	Player* player_ = nullptr;
	Stage* stage_ = nullptr;
	bool CanUseStair_;
	VECTOR3 forward;
	bool penaltyRequested_ = false;
	Camera* camera_ =nullptr;
};