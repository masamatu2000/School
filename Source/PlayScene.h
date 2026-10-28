#pragma once
#include "../Library/SceneBase.h"
#include"Player.h"
enum class PlayState{
	READY,
	PLAY,
	END
};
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
	PlayState ps_;
	int timer_;
};
