#pragma once
#include"../Library/GameObject.h"
#include"Player.h"
class Player;
class Camera :public GameObject{
public:
	Camera();
	void Update()override;
private:
	VECTOR3 pos_;
	VECTOR3 target_;
	VECTOR3 offset_;
	Player* player_;
};