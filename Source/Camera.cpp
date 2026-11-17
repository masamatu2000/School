#include "Camera.h"

namespace {
	const VECTOR3 PLAYER_TO_CAMERA = { 0.0f,100.0f,-200.0f };
	const float TARGET_CAMERA_SPEED = 0.01f;
    const int CHECK_COUNT = 100;
    const float CAMERA_RADIUS = 5.0f;
}
Camera::Camera()
{
    player_ = nullptr;
    stage_ = nullptr;
    collision_ = nullptr;
}

void Camera::Update()
{
    if (player_ == nullptr)
        player_ = FindGameObject<Player>();

    if (stage_ == nullptr)
        stage_ = FindGameObject<Stage>();

    if (stage_ != nullptr && collision_ == nullptr)
        collision_ = stage_->GetCollision();

    if (player_ == nullptr ||
        stage_ == nullptr ||
        collision_ == nullptr)
    {
        return;
    }
   
    VECTOR3 playerPos = player_->GetPosition();

    MATRIX rotation =
        MGetRotY(player_->GetRotationY() * DegToRad);

    VECTOR3 offset =
        VTransform(PLAYER_TO_CAMERA, rotation);

    // 壁があれば、その直前の位置が残る
    VECTOR3 cameraPos = playerPos;
    float targetRate = 0.0f;
    for (int i = 1; i <= CHECK_COUNT; ++i)
    {
        targetRate= static_cast<float>(i) / CHECK_COUNT;

        VECTOR3 checkPos =
            VAdd(playerPos, VScale(offset, targetRate));

        if (collision_->IsCameraBlocked(
            checkPos, CAMERA_RADIUS,player_->GetCurrentFloor()))
        {
            break;
        }
    }
    //距離を縮める
    if (targetRate < currentRate_)
    {
        currentRate_ = targetRate;
    }
    //ゆっくりと離れる
    else
    {
        currentRate_ += (targetRate - currentRate_) * 0.1f;
    }
    cameraPos = VAdd(playerPos, VScale(offset, currentRate_));
    SetCameraPositionAndTarget_UpVecY(
        cameraPos, playerPos);
}