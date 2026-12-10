#include "Camera.h"
#include<cmath>
#include "../ImGui/imgui_internal.h"
#include <algorithm>
namespace {
	const VECTOR3 PLAYER_TO_CAMERA = { 0.0f,100.0f,-250.0f };
    const float ABS_CAMERA = 5.0f;
	const float TARGET_CAMERA_SPEED = 0.01f;
    const int CHECK_COUNT = 100;
    const float CAMERA_RADIUS = 10.0f;
    const float CAMERA_SPACE = 40.0f;
    const float CAMERA_MAX_Y = 180.0f;
    const int NONE_STAIR = -1;
 
}
Camera::Camera()
{
    player_ = nullptr;
    stage_ = nullptr;
    collision_ = nullptr;
    currentRate_ = 1.0f;// currentRate_ が 0 なら壁際の高さ、1 なら通常の高さ
    previousHeight_ = PLAYER_TO_CAMERA.y;
    targetHeight_ = PLAYER_TO_CAMERA.y;
	angle_Y = 0.0f;
}
float Camera::CameraLerp(float start, float end, float t) {
    return start + (end - start) * t;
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
    if (CheckHitKey(KEY_INPUT_LEFT))
    {
		angle_Y -= 2.0f;
    }
    if (CheckHitKey(KEY_INPUT_RIGHT))
    {
        angle_Y += 2.0f;
    }
    VECTOR3 playerPos = player_->GetPosition();

    MATRIX rotation =
        MGetRotY(angle_Y * DegToRad);

    VECTOR3 offset =
        VTransform(PLAYER_TO_CAMERA, rotation);
    float targetScale = 1.0f;  // 通常の水平距離
    const int stairIndex = player_->GetStairIndex();
    if (stairIndex != NONE_STAIR)
    {
        const auto& stairs = stage_->GetStairs();
        const auto& stair = stairs[stairIndex];
        const VECTOR3 toCamera = VGet(offset.x, 0.0f, offset.z);

        if (VDot(stair.upDir, toCamera) > 0.0f)
        {
            targetScale = 0.75f;  // カメラが坂の上側にあるので少し近づける
        }
    }
    stairScale = CameraLerp(stairScale, targetScale, 0.1f);
    offset.x *= stairScale;
    offset.z *= stairScale;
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
   

    //壁の境界線間際でカメラが止まるので少し余裕を持たせる
    //プレイヤーが壁際まで来たらoffsetのｙ座標だけ少しだけ足す
    const float horizontalDistance = std::hypot(offset.x, offset.z);
    const float space = horizontalDistance * targetRate;
    float rate = (space - CAMERA_SPACE) / (horizontalDistance - CAMERA_SPACE);
    rate = std::clamp(rate, 0.0f, 1.0f);
    //距離を縮めるかゆっくりと離れるか
    const float followRate = (rate < currentRate_) ? 0.35f : 0.1f;
    currentRate_ = CameraLerp(currentRate_, rate, followRate);
    currentRate_ = (std::min)(currentRate_, targetRate);
    offset.x *= currentRate_;
    offset.z *= currentRate_;
	targetHeight_ = CameraLerp(CAMERA_MAX_Y, PLAYER_TO_CAMERA.y, currentRate_);//目標の高さ
    previousHeight_ = CameraLerp(previousHeight_, targetHeight_, followRate);//目標の高さまで補間する
	offset.y = previousHeight_;
   

    cameraPos = VAdd(playerPos, offset);
    if (stairIndex != NONE_STAIR)
    {
        const auto& stairs = stage_->GetStairs();
        const auto& stair = stairs[stairIndex];

        float stairY = 0.0f;
        if (collision_->TryGetStairHeight(cameraPos, stair, stairY))
        {
            cameraPos.y = (std::max)(cameraPos.y, stairY + CAMERA_RADIUS);
        }
    }
    VECTOR3 forward = VTransform(VGet(0.0f, 0.0f, 1.0f), rotation);
    float lookAhead = 20.0f * (1.0f - currentRate_);
    if (lookAhead <= 5.0f)
    {
        lookAhead = 5.0f;
    }
    VECTOR3 targetPos = VAdd(playerPos, VScale(forward, lookAhead));
    SetCameraPositionAndTarget_UpVecY(cameraPos, targetPos);
	pos_ = cameraPos;
}