#pragma once
#include "../Library/GameObject.h"

class Logo : public GameObject {
public:
	Logo();
	~Logo();
	void Update();
	void Draw();
private:
	int hImage;
	VECTOR3 position;
	float time;
};