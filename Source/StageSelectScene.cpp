#include "StageSelectScene.h"
#include "DataHolder.h"

// AとDでステージを選択
// スペースを押したら、PlaySceneへ
// Mを押したらTitleSceneへ
StageSelectScene::StageSelectScene()
{
}

StageSelectScene::~StageSelectScene()
{
}

void StageSelectScene::Update()
{
	DataHolder* dh = FindGameObject<DataHolder>();

	if (Input::IsKeyOnTrig(KEY_INPUT_A)) {
		dh->stageNumber--;
		if (dh->stageNumber < 0) {
			dh->stageNumber = 0;
		}
	}
	if (Input::IsKeyOnTrig(KEY_INPUT_D)) {
		dh->stageNumber++;
		if (dh->stageNumber > 2) {
			dh->stageNumber = 2;
		}
	}
	if (Input::IsKeyOnTrig(KEY_INPUT_SPACE)) {
		SceneManager::ChangeScene("PLAY");
	}
	if (Input::IsKeyOnTrig(KEY_INPUT_M)) {
		SceneManager::ChangeScene("TITLE");
	}
}

void StageSelectScene::Draw()
{
//	DrawString(0, 0, "STAGE SELECT SCENE", COL_WHITE);
	int size = GetFontSize();
	SetFontSize(34);
	DrawString(400, 200, "SELECT STAGE", COL_WHITE);
	DataHolder* dh = FindGameObject<DataHolder>();
	DrawFormatString(400, 270, COL_WHITE, "Stage %d", dh->stageNumber);
	DrawString(450, 400, "Push SPACE KEY To Start", COL_WHITE);
	SetFontSize(size);
}
