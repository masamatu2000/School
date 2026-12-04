#pragma once
#include"Character.h"
#include"Stage.h"
class Stage;
enum class PlayerAnimation
{
	Idle = 2,
	Walk = 4,
	Run = 5,
	Sprint = 18
};
class Player : public Character
{
public:
	Player();
	Player(const VECTOR3& pos,const int&floorIndex);
	~Player();
	void Update() override;
	void Draw() override;
	bool IsDashing(){ return IsDashed_; }
	bool DidArrivalGoal() { return IsGoal_; }
	void DrawSpeedLines();
	void UpdateAnimation();
	void ChangeAnimation(int animIndex);
private:
	bool IsDashed_;
	bool IsGoal_;
	Stage* stage_;
	bool canUseLanding_;
	int SpeedLineImage_;
	int modelHandle_;
	int currentAnimIndex_;  // アニメーション番号
	int attachAnimIndex_;   // アタッチ番号
	float animTime_;        // 現在の再生時間
	float animTotalTime_;   // 総再生時間
};
