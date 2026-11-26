#pragma once
#include "../Library/SceneBase.h"
#include"Player.h"
#include<vector>
enum class PlayState{
	READY,
	PLAY,
	END
};
class Stage;
class Player;
/// <summary>
/// ゲームプレイのシーンを制御する
/// </summary>
class PlayScene : public SceneBase
{
public:
	PlayScene();
	~PlayScene();
	void Update() override;
	void Draw() override;
	void SetPlayTimer(int timer) { timer_ += timer * 60; }
private:
	Player* player_ = nullptr;
	Stage* stage_ = nullptr;
	PlayState ps_;
	int timer_;
	int invalidtimer_;
	std::vector<VECTOR3>GoalPoint_;
	bool IsPlayerWatched_;
	bool IsPlayerGetAngry_;
	int RedEffectImage_;
	int AttentionImage_;
	int RedEffectCounter_;
};
