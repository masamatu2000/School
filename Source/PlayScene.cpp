#include "PlayScene.h"
#include"Enemy.h"
#include"Stage.h"
#include"Camera.h"
#include"Screen.h"
namespace {
	const int START_WAIT_TIME = 5 * 60;
	const int START_TIME = START_WAIT_TIME + 2 * 60;
	const int PLAY_TIMER = 180 * 60;
	const int END_TIME = 5 * 60;
	const int PENALTY_TIME = 20 * 60;
	const int PENALTY_INVALID = 3 * 60;
	const int DRAW_RED_EFFECT_TIMER = 3 * 60;
}
PlayScene::PlayScene()
{
	stage_ = new Stage();
	player_ = FindGameObject<Player>();
	new Camera();
	ps_ = PlayState::READY;
	timer_ = 0;
	invalidtimer_ = 0;
	RedEffectImage_ = LoadGraph("Assets/Model/Red.png");
	AttentionImage_ = LoadGraph("Assets/Model/Attention.png");
	RedEffectCounter_ = 0;
	// 光が直接当たらない面にも、弱い環境光を当てる
	SetUseLighting(TRUE);
	SetLightEnable(TRUE);

	// 斜め上から光を当てる
	ChangeLightTypeDir(VNorm(VGet(0.5f, -1.0f, 0.5f)));

	// 環境光
	SetGlobalAmbientLight(
		GetColorF(0.5f, 0.5f, 0.5f, 1.0f)
	);
	SetLightAmbColor(GetColorF(0.1f, 0.1f, 0.1f, 1.0f));

	// 拡散光
	SetLightDifColor(GetColorF(0.7f, 0.7f, 0.7f, 1.0f));

	// 鏡面反射光（まずは無効にして確認）
	SetLightSpcColor(GetColorF(0.0f, 0.0f, 0.0f, 1.0f));

}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	VECTOR3 playerPos = VZero;
	if (player_ != nullptr) {
		playerPos = player_->GetPosition();
	}
	else {
		player_ = FindGameObject<Player>();
	}
	switch (ps_)
	{
	case PlayState::READY:
		timer_++;
		if (timer_ >= START_WAIT_TIME)
		{
			if (timer_ >= START_TIME)
			{
				ps_ = PlayState::PLAY;

				player_->SetActive(true);
				std::list enemies = FindGameObjects<Enemy>();
				for (auto& em : enemies) {
					em->SetActive(true);
				}
				timer_ = 0;
				break;
			}
			else {
				timer_++;
			}
			break;
		}
		break;
	case PlayState::PLAY:
	{
	
		std::list enemies = FindGameObjects<Enemy>();
		bool isAngry = false;
		for (auto& em : enemies)
		{
			if (em->ConsumePenalty())
			{
				isAngry = true;
			}
		}
		if (isAngry)
		{
			timer_ += PENALTY_TIME;
		}
		else {
			timer_++;
		}
		if (player_->DidArrivalGoal() || timer_ >= PLAY_TIMER)
		{
			player_->SetActive(false);
			std::list enemies = FindGameObjects<Enemy>();
			for (auto& em : enemies) {
				em->SetActive(false);
			}
			ps_ = PlayState::END;
		}

		if (Input::IsKeyOnTrig(KEY_INPUT_T))
		{
			SceneManager::ChangeScene("TITLE");
		}
	}
	break;
	case PlayState::END:
		timer_++;
		if (timer_ >= END_TIME)
		{
			SceneManager::ChangeScene("RESULT");
		}
		break;
	default:
		break;
	}


}

void PlayScene::Draw()
{
	int remainingSeconds = (PLAY_TIMER - timer_ + 59) / 60;
	int starttimer = (START_WAIT_TIME - timer_) / 60;
	switch (ps_)
	{
	case PlayState::READY:
		DrawString(400, 0, "制限時間内に指定された場所へ向かえ！", GetColor(255, 255, 0));
		if (timer_ <= START_WAIT_TIME) {
			DrawFormatString(400, 100, GetColor(255, 255, 0), "スタートまで%d", starttimer + 1);
		}
		else {
			DrawString(400, 100, "スタート！", GetColor(255, 255, 0));
		}
		break;
	case PlayState::PLAY: {
		DrawFormatString(400, 0, GetColor(255, 255, 0), "残り時間%d:%d", remainingSeconds / 60, remainingSeconds % 60);
		std::list enemies = FindGameObjects<Enemy>();
		float maxGauge = 0.0f;
		bool IsPlayerWatched = false;
		for (const auto& em : enemies)
		{
			maxGauge=(std::max)(em->GetAngryGauge(),maxGauge);
		}
		for (const auto& em : enemies)
		{
			IsPlayerWatched = em->FindPlayerRunning()&&em->CanSeePlayer();
			if (IsPlayerWatched) break;
		}
		if (IsPlayerWatched)
		{
			//DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, AttentionImage_, true);
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(255 * maxGauge));
			DrawExtendGraph(0, 0, Screen::WIDTH, Screen::HEIGHT, RedEffectImage_, true);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
		if (player_)
		{
			player_->DrawSpeedLines();
		}
		break;
	}
	case PlayState::END:
		DrawString(400, 0, "終了！！", GetColor(255, 255, 0));
		break;
	default:
		break;
	}
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));

}


