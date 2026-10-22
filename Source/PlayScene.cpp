#include "PlayScene.h"
#include"Player.h"
#include"Enemy.h"
#include"Stage.h"
PlayScene::PlayScene()
{
	SetCameraPositionAndTarget_UpVecY(
		VGet(0.0f, 300.0f, -200.0f),
		VGet(0.0f, 0.0f, 200.0f)
	);
	new Stage();
	//new Player();
	//new Enemy();
}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	
//	ImGui::Begin("PlayScene");
//	ImGui::InputInt("state", (int*)&state);
//	ImGui::End();
	if (Input::IsKeyOnTrig(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}
}

void PlayScene::Draw()
{
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
	
}


