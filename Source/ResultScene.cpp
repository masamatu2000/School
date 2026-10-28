#include "ResultScene.h"

namespace {
	const int RESULT_TIME = 8*60;
}
ResultScene::ResultScene()
{
	timer_ = 0;
}

ResultScene::~ResultScene()
{ 

}

void ResultScene::Update()
{
	timer_++;
	if (timer_ >= RESULT_TIME||CheckHitKey(KEY_INPUT_T))
	{
		SceneManager::ChangeScene("TITLE");
	}
}

void ResultScene::Draw()
{
	DrawString(400, 0, "お疲れ様！！", GetColor(255, 255, 0));
}
