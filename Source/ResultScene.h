#pragma once
#pragma once
#include "../Library/SceneBase.h"
/// <summary>
/// リザルトシーンを制御する
/// </summary>
class ResultScene : public SceneBase
{
public:
	ResultScene();
	~ResultScene();
	void Update() override;
	void Draw() override;

private:
	
	int timer_;
};
