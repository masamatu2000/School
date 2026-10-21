#include "Logo.h"
#include "Screen.h"

Logo::Logo()
{
	hImage = LoadGraph("data/image/title.png");
	position = VZero;
}

Logo::~Logo()
{
}

void Logo::Update()
{
}

void Logo::Draw()
{
	int width, height;
	GetGraphSize(hImage, &width, &height);
	DrawGraph((Screen::WIDTH-width)/2, 200, hImage, TRUE);
}
