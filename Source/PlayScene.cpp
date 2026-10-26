#include "PlayScene.h"
#include"Player.h"
#include"Enemy.h"
#include"Stage.h"

PlayScene::PlayScene()
{
	
	new Stage();
	//new Player();
	//new Enemy();
	player_ = FindGameObject<Player>();
}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	
//	ImGui::Begin("PlayScene");
//	ImGui::InputInt("state", (int*)&state);
//	ImGui::End();
	VECTOR3 playerPos = player_->GetPosition();
	SetCameraPositionAndTarget_UpVecY(
		VGet(playerPos.x, playerPos.y + 200.0f, playerPos.z - 200.0f),
		VGet(playerPos.x, playerPos.y, playerPos.z + 200.0f)
	);
	if (Input::IsKeyOnTrig(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}

}

void PlayScene::Draw()
{
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
	
}


