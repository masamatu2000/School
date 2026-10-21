#pragma once
#include "../Library/GameObject.h"

class DataHolder : public GameObject
{
public:
	DataHolder();
	~DataHolder();
	void Update() override;

	int stageNumber;
	bool debugView;
};