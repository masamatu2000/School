#include "Camera.h"
namespace {
	VECTOR3 PLAYER_TO_CAMERA = { 0.0f,100.0f,-200.0f };
}
Camera::Camera()
{
	player_ = FindGameObject<Player>();
}

void Camera::Update()
{
	if (player_ != nullptr) {
		VECTOR3 playerpos = player_->GetPosition();
		MATRIX rotation = MGetRotY(player_->GetRotationY() * DegToRad);
		VECTOR3 offset = VTransform(PLAYER_TO_CAMERA, rotation);
		VECTOR3 cameraPos = VAdd(playerpos, offset);
		SetCameraPositionAndTarget_UpVecY(
			cameraPos,
			playerpos
		);
	}
}
