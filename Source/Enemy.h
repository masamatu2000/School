#pragma once
#include"Character.h"
#include<vector>
enum class EnemyState {
	None,
	Patrol,// 巡回
	Attention,// プレイヤーへの注目
	Angry,// 走っているプレイヤーへのデバフ(制限時間減少)
	Return,// 元の位置に戻る
	Max
};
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
class Player;
class Stage;
class Camera;
class Enemy :public Character {
public:
	Enemy(const VECTOR3&pos,const int&currentIndex,const bool& CanUseStair);
	~Enemy();
	void Update()override;
	void Draw()override;
	bool DidFindPlayerRunning() { return FindPlayerRun; }
	EnemyState GetState() { return state_; }
	float GetAngryGauge() {return Discoveredamount_;}
private:
	void UpdatePatrol();                 // 巡回処理
	void UpdateAttention();              // プレイヤーへの注目処理
	void UpdateReturning();              // 復帰処理
	void UpdateAngry();
	bool MoveTo(const VECTOR& targetPos); // 目的地へ移動
	void DrawAngryGauge();
private:
	float targetAngleY_;//目標の回転角度
	EnemyState state_;
	PatrolState patrolState_;
	std::vector<VECTOR3> patrolPoints_;// 巡回地点の座標
	int currentPointIndex_;
	float waitTimer_;// 待機時間のタイマ－
	Player* player_ = nullptr;
	Stage* stage_ = nullptr;
	bool FindPlayerRun;
	bool CanUseStair_;
	VECTOR3 forward;
	float Discoveredamount_;
	Camera* camera_ =nullptr;
};