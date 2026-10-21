#pragma once
#include "../Library/GameObject.h"

/// <summary>
/// 画面のフェードをやる
///                Author : N.Hanai
/// </summary>
class Fade : public GameObject {
public:
	Fade();
	~Fade();
	void Update() override;
	void Draw() override;

	void FadeIn(float time);
	void FadeOut(float time);
	void SetColor(unsigned int color);
	bool IsFinished();
private:
	float startAlpha;
	float endAlpha;
	float maxTime;
	float time;
	float currentAlpha;
	unsigned int fadeColor;
};