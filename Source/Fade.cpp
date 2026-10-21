#include "Fade.h"
#include "Lerp.h"
#include "Screen.h"

Fade::Fade()
{
	SetDrawOrder(-1000000);
	currentAlpha = 0;
	fadeColor = GetColor(0, 0, 0);
	time = 1.0f;
	maxTime = 1.0f;
	startAlpha = 0.0f;
	endAlpha = 0.0f;
}

Fade::~Fade()
{
}

void Fade::Update()
{
	if (time < maxTime) {
		time += Time::DeltaTime();
		currentAlpha = Lerp<float>(startAlpha, endAlpha, time / maxTime);
	}
}

void Fade::Draw()
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, currentAlpha);
	DrawBox(0, 0, Screen::WIDTH, Screen::HEIGHT, fadeColor, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Fade::FadeIn(float time_)
{
	startAlpha = 255;
	endAlpha = 0;
	maxTime = time_;
	this->time = 0.0f; // メンバー変数の方
}

void Fade::FadeOut(float time_)
{
	startAlpha = 0;
	endAlpha = 255;
	maxTime = time_;
	this->time = 0.0f; // メンバー変数の方
}

void Fade::SetColor(unsigned int color)
{
	fadeColor = color;
}

bool Fade::IsFinished()
{
	//if (time >= maxTime) {
	//	return true;
	//} 
	//return false;
	return (time >= maxTime);
}
