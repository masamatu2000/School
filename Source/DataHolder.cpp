#include "DataHolder.h"

DataHolder::DataHolder()
{
	DontDestroyOnSceneChange();

	stageNumber = 0;
	debugView = false;
}

DataHolder::~DataHolder()
{
}

void DataHolder::Update()
{
	if (Input::IsKeyOnTrig(KEY_INPUT_V))
		debugView = !debugView;
}
