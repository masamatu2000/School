#include "Camera.h"
#include <cmath>
#include "../ImGui/imgui_internal.h"
#include <algorithm>

namespace {
    // カメラの基本設定
    const VECTOR3 PLAYER_TO_CAMERA = { 0.0f, 100.0f, -100.0f };
    const float ABS_CAMERA = 5.0f;
    const float TARGET_CAMERA_SPEED = 0.01f;
    const float RAPID = 0.35f;
    const float SLOW = 0.1f;
    // カメラの遮蔽判定
    const int CHECK_COUNT = 100;        // 遮蔽判定の分割数
    const float CAMERA_RADIUS = 10.0f;   // カメラの判定半径
    const float CAMERA_SPACE = 40.0f;    // 壁際で確保したい距離
    const float CAMERA_MAX_Y = 180.0f;   // 壁際でのカメラの高さ

    // 階段上でのカメラ設定
    const float ON_STAIR_CAMERA_Y = 180.0f;
    const float ADDITIONAL_OFFSET = 40.0f;
    const int NONE_STAIR = -1;
    const float STAIR_CAMERA_MARGIN = 50.0f;
    const float CAMERA_PIVOT_HEIGHT = 40.0f;
}

using namespace STAGE_DATA;


Camera::Camera()
{
    player_ = nullptr;
    stage_ = nullptr;
    collision_ = nullptr;

    // 0で壁際、1で通常のカメラ距離
    currentRate_ = 1.0f;

    previousHeight_ = PLAYER_TO_CAMERA.y;
    targetHeight_ = PLAYER_TO_CAMERA.y;

    angle_Y = 0.0f;
}


/// <summary>
/// カメラの線形補間
/// </summary>
float Camera::CameraLerp(float start, float end, float t)
{
    return start + (end - start) * t;
}


/// <summary>
/// カメラの更新処理
/// </summary>
void Camera::Update()
{
    //--------------------------------------------------
    // 1. 必要なオブジェクトの取得
    //--------------------------------------------------

    if (player_ == nullptr)
        player_ = FindGameObject<Player>();

    if (stage_ == nullptr)
        stage_ = FindGameObject<Stage>();

    if (stage_ != nullptr && collision_ == nullptr)
        collision_ = stage_->GetCollision();

    // 必要なオブジェクトが取得できなければ終了
    if (player_ == nullptr ||
        stage_ == nullptr ||
        collision_ == nullptr)
    {
        return;
    }


    //--------------------------------------------------
    // 2. カメラの回転処理
    //--------------------------------------------------

    if (CheckHitKey(KEY_INPUT_LEFT))
    {
        angle_Y -= 2.0f;
    }

    if (CheckHitKey(KEY_INPUT_RIGHT))
    {
        angle_Y += 2.0f;
    }

    VECTOR3 playerPos = player_->GetPosition();

    // Y軸を中心とした回転行列を作成
    MATRIX rotation = MGetRotY(angle_Y * DegToRad);

    // プレイヤーからカメラまでの相対座標を回転
    VECTOR3 offset = VTransform(PLAYER_TO_CAMERA, rotation);


    //--------------------------------------------------
    // 3. プレイヤーとカメラの間の壁を確認
    //--------------------------------------------------

    VECTOR3 cameraPos = playerPos;
    float targetRate = 0.0f;
    VECTOR3 checkPos;

    // プレイヤーからカメラに向かって分割探索
    for (int i = 1; i <= CHECK_COUNT; ++i)
    {
        targetRate = static_cast<float>(i) / CHECK_COUNT;

        // 現在の判定地点を取得
        checkPos = VAdd(playerPos, VScale(offset, targetRate));

        // 壁に衝突した場合、直前の地点まで戻す
        if (collision_->IsCameraBlocked(
            checkPos,
            CAMERA_RADIUS,
            player_->GetCurrentFloor()))
        {
            targetRate = static_cast<float>(i - 1) / CHECK_COUNT;
            break;
        }
    }


    //--------------------------------------------------
    // 4. 壁との距離に応じたカメラの補正
    //--------------------------------------------------

    // プレイヤーとカメラの水平方向の距離
    const float horizontalDistance = std::hypot(offset.x, offset.z);

    // 壁までに確保できる水平方向の距離
    const float space = horizontalDistance * targetRate;

    // CAMERA_SPACEを考慮して距離の割合を求める
    float rate =
        (space - CAMERA_SPACE) /
        (horizontalDistance - CAMERA_SPACE);

    rate = std::clamp(rate, 0.0f, 1.0f);

    // カメラが近づくときは速く、離れるときはゆっくり補間
    const float followRate =
        (rate < currentRate_) ? RAPID: SLOW;

    currentRate_ = CameraLerp(currentRate_, rate, followRate);

    // 壁を越えないように移動可能な割合を制限
    currentRate_ = (std::min)(currentRate_, targetRate);

    // 水平方向のカメラ距離を補正
    offset.x *= currentRate_;
    offset.z *= currentRate_;

    // 壁に近づくほどカメラの目標の高さを上げる
    targetHeight_ = CameraLerp(
        CAMERA_MAX_Y,
        PLAYER_TO_CAMERA.y,
        currentRate_
    );


    //--------------------------------------------------
    // 5. 階段の判定に必要な情報を取得
    //--------------------------------------------------

    const int stairIndex = player_->GetStairIndex();

    // 高さの補間前のカメラ候補座標
    const VECTOR3 cameraCandidate = VAdd(playerPos, offset);


    //--------------------------------------------------
    // 6. プレイヤーが階段に乗っている場合
    //--------------------------------------------------

    if (stairIndex != NONE_STAIR)
    {
        const auto& stairs = stage_->GetStairs();
        const auto& stair = stairs[stairIndex];

        // 階段用のカメラの高さに変更
        targetHeight_ = ON_STAIR_CAMERA_Y;

      

        if (stair.length > 0.0f)
        {
            // 階段の始点からプレイヤーまでの
            // 登り方向に沿った距離を取得
            const float playerDistance = std::clamp(
                VDot(VSub(playerPos, stair.startPos), stair.upDir),
                0.0f,
                stair.length
            );

            // 階段の始点からカメラ候補までの
            // 登り方向に沿った距離を取得
            const float cameraDistance = VDot(
                VSub(cameraCandidate, stair.startPos),
                stair.upDir
            );

            // カメラが階段の上端より先にある場合
            if (cameraDistance > stair.length)
            {
                // カメラの目標の高さをさらに上げる
                targetHeight_ =
                    ON_STAIR_CAMERA_Y + ADDITIONAL_OFFSET;

                // カメラをプレイヤーに少し近づける
                const float distanceXZ =
                    std::hypot(offset.x, offset.z);

                if (distanceXZ > 0.0f)
                {
                    const float moveDistance =
                        (std::min)(distanceXZ, 30.0f);

                    const float scale =
                        (distanceXZ - moveDistance) / distanceXZ;

                    offset.x *= scale;
                    offset.z *= scale;
                }
            }
            else
            {
                // カメラがプレイヤーから登り方向に
                // どれだけ離れているかを取得
                const float uphillDistance = VDot(
                    VGet(offset.x, 0.0f, offset.z),
                    stair.upDir
                );

                // プレイヤーから階段の上端までの残り距離
                const float remainingDistance =
                    stair.length - playerDistance;

                // 階段の上端を超えないように距離を制限
                const float riseDistance = std::clamp(
                    uphillDistance,
                    0.0f,
                    remainingDistance
                );

                // 階段の傾斜に応じてカメラの高さを追加
                targetHeight_ +=
                    riseDistance * (stair.height / stair.length);
            }
        }
    }


    //--------------------------------------------------
    // 7. プレイヤーが階段に乗っていない場合
    //--------------------------------------------------
    //共通処理
    previousHeight_ = CameraLerp(
        previousHeight_,
        targetHeight_,
        followRate
    );
    offset.y = previousHeight_;
    // 補間後のカメラ候補座標
    const VECTOR3 adjustedCameraCandidate = VAdd(playerPos, offset);
    // 最後に乗っていた階段が存在する場合
    const int floorIndex = player_->GetCurrentFloor();

    VECTOR3 pivot = VAdd(
        playerPos,
        VGet(0.0f, CAMERA_PIVOT_HEIGHT, 0.0f)
    );

    // プレイヤーからカメラ候補へのベクトル
    VECTOR3 playerToCamera =
        VSub(adjustedCameraCandidate, pivot);

    const StairData* nearestStair = nullptr;
    VECTOR3 nearestNormal = VGet(0.0f, 0.0f, 0.0f);
    float nearestT = 1.0f;
    for (const auto& stair : stage_->GetStairs())
    {
        // 関係のない階段を除外
        if (floorIndex != stair.lowFloorIndex &&
            floorIndex != stair.upFloorIndex)
        {
            continue;
        }

        if (stair.length <= 0.0f)
        {
            continue;
        }

     

       

        // 階段の始点からカメラ候補までの距離
        const float cameraDistance = VDot(
            VSub(adjustedCameraCandidate, stair.startPos),
            stair.upDir
        );
        bool isInsideStair =
            adjustedCameraCandidate.y <
            (stair.height * (cameraDistance / stair.length)
                + stair.startPos.y);

        // 階段の登り方向と長さを持つベクトル

        bool isStairBlocked = false;

        // 前回の判定地点と階段との高さの差
        float previousDiff = 0.0f;

        //--------------------------------------------------
        // 8. プレイヤーとカメラの間の階段を確認
        //--------------------------------------------------
   // 階段の傾斜ベクトル
        VECTOR3 stairUpDir = stair.upDir * stair.length;
        stairUpDir.y = stair.height;

        // 横方向ベクトル
        VECTOR3 right = VCross(
            VGet(0.0f, 1.0f, 0.0f),
            stair.upDir
        );

        // 階段の法線ベクトル
        VECTOR3 normal = VNorm(VCross(stairUpDir, right));


        float numerator = VDot(
            normal,
            VSub(stair.startPos, pivot)
        );


        float denominator = VDot(normal, playerToCamera);

        if (std::abs(denominator) > 0.0001f)
        {
            float t = numerator / denominator;
            const float MIN = 0.00001f;
            // 線分の範囲内か確認
            if (t > MIN && t <= nearestT)
            {
                // 交点までの相対座標
                VECTOR3 hitOffset = VScale(playerToCamera, t);

                // 交点のワールド座標
                VECTOR3 hitPos = hitOffset + pivot;

                // 階段の範囲内か確認
                if (collision_->IsInsideStair(hitPos, stair))
                {
                    isStairBlocked = true;
                    nearestT = t;
                    nearestStair = &stair;
                    nearestNormal = normal;
                    //// カメラ方向の単位ベクトル
                    //VECTOR3 dir = VNorm(playerToCamera);

                    //// 戻す距離を制限
                    //float marginDistance =
                    //    (std::min)(CAMERA_RADIUS, VSize(hitOffset));

                    //VECTOR3 margin = VScale(dir, marginDistance);

                    //// 補正後のワールド座標
                    //VECTOR3 correctedPos = VSub(hitPos, margin);

                    //// プレイヤーからの相対座標に戻す
                    //offset = VSub(correctedPos,playerPos);
                }
            }
        }

    }


 //--------------------------------------------------
 // 9. 階段によるカメラの高さ補正
 //--------------------------------------------------

    float targetStairHeight = 0.0f;

    // 階段が視界を遮っている場合
    if (nearestStair != nullptr)
    {
        targetStairHeight = (std::max)(
            0.0f,
            ON_STAIR_CAMERA_Y + ADDITIONAL_OFFSET - offset.y
            );
    }

    // 上昇時と下降時で補間速度を変更
    

    const float stairFollowRate =
        (targetStairHeight > stairCameraHeight_)
        ? RAPID
        : SLOW;

    // 階段による追加の高さを補間
    stairCameraHeight_ = CameraLerp(
        stairCameraHeight_,
        targetStairHeight,
        stairFollowRate
    );

    // カメラの高さに反映
    offset.y += stairCameraHeight_;
    //--------------------------------------------------
    // 10. カメラの最終座標を決定
    //--------------------------------------------------



    cameraPos = VAdd(playerPos, offset);


    //--------------------------------------------------
    // 11. カメラの注視点を設定
    //--------------------------------------------------

    // カメラの正面方向を取得
    VECTOR3 forward = VTransform(
        VGet(0.0f, 0.0f, 1.0f),
        rotation
    );

    // カメラが近いほど注視点を前方に移動
    float lookAhead = 60.0f * currentRate_;

    if (lookAhead <= 5.0f)
    {
        lookAhead = 5.0f;
    }

    // プレイヤーの前方に注視点を設定
    VECTOR3 targetPos = VAdd(
        playerPos,
        VScale(forward, lookAhead)
    );
    targetPos.y += 40;
    //プレイヤーが階段　に乗っているときはカメラの注視点はプレイヤーの前方ちょい先に向くようにしたい
    if (stairIndex != NONE_STAIR)
    {
        MATRIX PlayerRotY = MGetRotY(player_->GetRotationY()*DegToRad);
        VECTOR3 playerforward = VTransform(VGet(0.0f, 0.0f, 1.0f), PlayerRotY);
        const float forwordScale=10.0f;
        targetPos = VAdd(playerPos , VScale(playerforward,forwordScale));
    }
    SetCameraPositionAndTarget_UpVecY(cameraPos, targetPos);

    // 最終的なカメラ座標を保存
    pos_ = cameraPos;
}