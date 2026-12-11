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
	const float ON_STAIR_CAMERA_Y = 180.0f;
	const float ADDITIONAL_OFFSET = 40.0f;
    const int NONE_STAIR = -1;

}
using namespace STAGE_DATA;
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
    // 壁があれば、その直前の位置が残る
    VECTOR3 cameraPos = playerPos;
    float targetRate = 0.0f;
    VECTOR3 checkPos;
    for (int i = 1; i <= CHECK_COUNT; ++i)
    {
        targetRate = static_cast<float>(i) / CHECK_COUNT;


        checkPos = VAdd(playerPos, VScale(offset, targetRate));

        if (collision_->IsCameraBlocked(
            checkPos, CAMERA_RADIUS, player_->GetCurrentFloor()))
        {
            targetRate = static_cast<float>(i - 1) / CHECK_COUNT;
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
    targetHeight_ = CameraLerp(CAMERA_MAX_Y, PLAYER_TO_CAMERA.y, currentRate_);
	
    const int stairIndex = player_->GetStairIndex();
 
    
    const VECTOR3 cameraCandidate = VAdd(playerPos, offset);
    if (stairIndex != NONE_STAIR)
    {
        const auto& stairs = stage_->GetStairs();
        const auto& stair = stairs[stairIndex];

        targetHeight_ = ON_STAIR_CAMERA_Y;
		lastStairIndex_ = stairIndex;
        if (stair.length > 0.0f)
        {
            const float playerDistance = std::clamp(
                VDot(VSub(playerPos, stair.startPos), stair.upDir),
                0.0f, stair.length);

            
            const float cameraDistance = VDot(VSub(cameraCandidate, stair.startPos), stair.upDir);
            if (cameraDistance > stair.length)
            {
                targetHeight_ = ON_STAIR_CAMERA_Y + ADDITIONAL_OFFSET;
				//カメラを少しプレイヤーに近づける
                const float distanceXZ = std::hypot(offset.x, offset.z);
                if (distanceXZ > 0.0f)
                {
                    const float moveDistance = (std::min)(distanceXZ, 30.0f);
                    const float scale = (distanceXZ - moveDistance) / distanceXZ;
                    offset.x *= scale;
                    offset.z *= scale;
                }
            }
            else {
                const float uphillDistance = VDot(VGet(offset.x, 0.0f, offset.z), stair.upDir);
                const float remainingDistance = stair.length - playerDistance;
                const float riseDistance = std::clamp(uphillDistance, 0.0f, remainingDistance);

                targetHeight_ += riseDistance * (stair.height / stair.length);
            }
        }
    }
    else  // プレイヤーは階段の外。カメラ候補のマスを確認する
    {
        const int floorIndex = player_->GetCurrentFloor();
        int x, z;
        stage_->PosToMap(cameraCandidate, x, z, floorIndex);
        const auto& stairs = stage_->GetStairs();
        // カメラが階段の上にいても、カメラが階段に埋まっているときには、カメラの高さを上げる
        if (lastStairIndex_ != NONE_STAIR)
        {
            const auto& stair = stairs[lastStairIndex_];
            const float cameraDistance = VDot(VSub(cameraCandidate, stair.startPos), stair.upDir);
            bool isInsideStair = cameraCandidate.y < (stair.height * (cameraDistance / stair.length));// カメラが階段の上にいるかどうかかつカメラの高さが階段の高さより低いかどうか
            if (stage_->IsOnMap(x, z, floorIndex) && isInsideStair)
            {
                const int tile = stage_->GetMapNumber(x, z, floorIndex);
                if (tile == STAIR_START_NUMBER || tile == DOWN_STAIR_NUMBER)
                    targetHeight_ = ON_STAIR_CAMERA_Y + ADDITIONAL_OFFSET;
            }

        }
    }
    previousHeight_ = CameraLerp(previousHeight_, targetHeight_, followRate);
    offset.y = previousHeight_;


    cameraPos = VAdd(playerPos, offset);
 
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