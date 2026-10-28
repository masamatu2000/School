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
	
private:
	Player* player_ = nullptr;
	Stage* stage_ = nullptr;
	PlayState ps_;
	int timer_;
	std::vector<VECTOR3>GoalPoint_;
};
