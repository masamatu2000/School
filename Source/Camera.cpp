#include "Camera.h"
#include<cmath>
#include "../ImGui/imgui_internal.h"
#include <algorithm>
namespace {
	const VECTOR3 PLAYER_TO_CAMERA = { 0.0f,100.0f,-200.0f };
    const float ABS_CAMERA = 5.0f;
	const float TARGET_CAMERA_SPEED = 0.01f;
    const int CHECK_COUNT = 100;
    const float CAMERA_RADIUS = 30.0f;
    const float CAMERA_SPACE = 40.0f;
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
    VECTOR3 checkPos;
    for (int i = 1; i <= CHECK_COUNT; ++i)
    {
        targetRate= static_cast<float>(i) / CHECK_COUNT;

     
           checkPos=VAdd(playerPos, VScale(offset, targetRate));

        if (collision_->IsCameraBlocked(
            checkPos, CAMERA_RADIUS,player_->GetCurrentFloor()))
        {
            targetRate = static_cast<float>(i-1) / CHECK_COUNT;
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

    //壁の境界線間際でカメラが止まるので少し余裕を持たせる
    //プレイヤーが壁際まで来たらoffsetのｙ座標だけ少しだけ足す
    float Space=std::fabs(PLAYER_TO_CAMERA.z)*targetRate;//余裕があるスペース
    float rate = (Space -CAMERA_SPACE) / (std::fabs(PLAYER_TO_CAMERA.z)-CAMERA_SPACE);//これが割合
    rate = std::clamp(rate,0.0f,1.0f);
    if (rate < targetRate)
    {
        offset.y = offset.y + offset.y * currentRate_;
    }
    else {
        offset = VScale(offset, currentRate_);
    }
    cameraPos = VAdd(playerPos, offset);
    SetCameraPositionAndTarget_UpVecY(
        cameraPos,playerPos);
}