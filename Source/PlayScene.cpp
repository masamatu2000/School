#include "PlayScene.h"
#include "Field.h"



PlayScene::PlayScene()
{
	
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


