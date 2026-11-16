#include "StageCollision.h"
#include <cmath>
#include"Stage.h"
using namespace STAGE_DATA;
StageCollision::StageCollision(const Stage& stage,const std::vector<FloorData>& floors)
	:stage_(stage), floors_(floors), onStair_(false)
{ 
}

StageCollision::~StageCollision()
{
}

void StageCollision::Collision(const VECTOR3& pos, VECTOR3& dir, float& height, int& floorIndex)
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return;
    }
    
    ApplyWallSliding(pos, dir, floorIndex);
    VECTOR3 nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;

    TryChangeFloor(pos, nextPos, floorIndex);

    // 元の処理と同じく、階段ごとに「端を越えた判定 → 階段上の判定」を行う。
    for (const auto& stair : stage_.stairs)
    {

        if (TryGetStairHeight(nextPos, stair, height))
        {
			onStair_ = true;
            return;
        }
    }
    if (TryGetLandingHeight(nextPos, height))
    {
        return;
    }
    height = floors_[floorIndex].height;
	onStair_ = false;
    return;
}

bool StageCollision::CanMoveTo(
    const VECTOR3& pos,
    const VECTOR3& nextPos,
    const int& floorIndex)
{
    int preX, preZ;
    int nextX, nextZ;

    stage_.PosToMap(pos, preX, preZ, floorIndex);
    stage_.PosToMap(nextPos, nextX, nextZ, floorIndex);

    if (!stage_.IsOnMap(preX, preZ, floorIndex) ||
        !stage_.IsOnMap(nextX, nextZ, floorIndex))
    {
        return false;
    }

    // 移動判定では、スポーンマスも廊下として扱う
    const auto ToMovementTile = [](int tile) -> int
        {
            if (tile == PLAYER_SPAWNPOS_NUMBER)
            {
                return CAN_WALKABLE;
            }

            return tile;
        };

    const int preTile =
        ToMovementTile(floors_[floorIndex].map[preZ][preX]);

    const int nextTile =
        ToMovementTile(floors_[floorIndex].map[nextZ][nextX]);

    // 階段上での移動判定
    if (onStair_)
    {
        for (const auto& stair : stage_.stairs)
        {
            const bool matchesFloor =
                floorIndex == stair.lowFloorIndex ||
                floorIndex == stair.upFloorIndex;

            if (!matchesFloor)
            {
                continue;
            }

            // 上階からは、上階につながる階段だけを判定する
            if (floorIndex == stair.upFloorIndex &&
                !stair.reachesUpper)
            {
                continue;
            }

            if (!IsInsideStair(pos, stair))
            {
                continue;
            }

            const VECTOR3 offset = VSub(nextPos, stair.startPos);
            const float distance = VDot(offset, stair.upDir);

            const float sideX =
                offset.x - stair.upDir.x * distance;
            const float sideZ =
                offset.z - stair.upDir.z * distance;

            // 階段の横からは出られない
            const float halfWidth = stair.width * 0.5f;

            if (std::fabs(sideX) > halfWidth ||
                std::fabs(sideZ) > halfWidth)
            {
                return false;
            }

            // 階段の範囲内なら移動可能
            if (distance >= 0.0f && distance <= stair.length)
            {
                return true;
            }

            // 上階へ出る場合は、上階のマップで確認する
            if (stair.reachesUpper && distance > stair.length)
            {
                const int targetFloor = stair.upFloorIndex;
                int targetX, targetZ;

                stage_.PosToMap(
                    nextPos, targetX, targetZ, targetFloor);

                if (!stage_.IsOnMap(
                    targetX, targetZ, targetFloor))
                {
                    return false;
                }

                return floors_[targetFloor].map[targetZ][targetX]
                    != WALL;
            }
        }
    }

    // タイル間の移動制限
    switch (preTile)
    {
    case CAN_WALKABLE:
        // 廊下から直接入れない場所
        switch (nextTile)
        {
        case STAIR_START_NUMBER:
        case DOWN_STAIR_LANDING_NUMBER:
        case DOWN_STAIR_NUMBER:
            return false;

        default:
            break;
        }
        break;

    case STAIR_UP_NUMBER:
    case STAIR_LANDING_NUMBER:
    case DOWN_STAIR_LANDING_NUMBER:
        // 階段・踊り場から直接廊下へは出られない
        if (nextTile == CAN_WALKABLE)
        {
            return false;
        }
        break;
    }
    // 移動制限に該当せず、両方とも壁でなければ移動可能
    return preTile != WALL && nextTile != WALL;
}

void StageCollision::ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir, int floorIndex)
{
    VECTOR3 nextPos = pos;
    nextPos.x += dir.x;
    if (!CanMoveTo(pos, nextPos, floorIndex))
    {
        dir.x = 0.0f;
    }

    // 通れる分のX移動を反映してから、Z方向を調べる。
    nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;
    if (!CanMoveTo(pos, nextPos, floorIndex))
    {
        dir.z = 0.0f;
    }
}

bool StageCollision::IsInsideStair(const VECTOR3& pos, const StairData& stair)
{
    const VECTOR3 offset = VSub(pos, stair.startPos);
    const float distance = VDot(offset, stair.upDir);
    const float sideX = offset.x - stair.upDir.x * distance;
    const float sideZ = offset.z - stair.upDir.z * distance;
    return distance >= 0.0f && distance <= stair.length && std::fabs(sideX) <= stair.width * 0.5f &&
        std::fabs(sideZ) <= stair.width * 0.5f;
}

void StageCollision::TryChangeFloor(const VECTOR3& pos, const VECTOR3& nextPos, int& floorIndex)
{
    int prex, prez;
    stage_.PosToMap(pos, prex, prez, floorIndex);
    int nextx, nextz;
    stage_.PosToMap(nextPos, nextx, nextz, floorIndex);
    int pretile = floors_[floorIndex].map[prez][prex];
    int nexttile = floors_[floorIndex].map[nextz][nextx];

   
    
    //二階から降りるとき(踊場経由)
    if (pretile == STAIR_START_NUMBER && nexttile == DOWN_STAIR_LANDING_NUMBER)
    {
        if (floorIndex > 0)
        {
            floorIndex--;
			return;
        }
    }
    //二階から降りるとき（ダイレクト）
    else if (pretile == STAIR_START_NUMBER && nexttile == DOWN_STAIR_NUMBER)
    {
        if (floorIndex > 0)
        {
            floorIndex--;
            return ;
        }
    }
    for (const auto& stair : stage_.stairs)
    {
        if (!stair.reachesUpper ||
            floorIndex != stair.lowFloorIndex)
        {
            continue;
        }
        float prevdistance = VDot(VSub(pos, stair.startPos), stair.upDir);
		float nextdistance = VDot(VSub(nextPos, stair.startPos), stair.upDir);
        bool crossedUpperExit =
            prevdistance <= stair.length &&
            nextdistance > stair.length;
        if (IsInsideStair(pos, stair) && crossedUpperExit)
        {
            floorIndex++;
            
            return ;
        }
    }
    
}



bool StageCollision::TryGetStairHeight(const VECTOR3& pos, const StairData& stair, float& height)
{
    if (!IsInsideStair(pos, stair))
    {
        return false;
    }
    const float distance = VDot(VSub(pos, stair.startPos), stair.upDir);
    height = stair.startPos.y + (distance / stair.length) * stair.height;
    return true;
}

bool StageCollision::TryGetLandingHeight(const VECTOR3& pos, float& height)
{ 
    const float halfSize = BOX_SIZE * 0.5f;
    for (const auto& landing : stage_.stairLandingPositions_)
    {
        if (!(std::fabs(pos.x - landing.x) <= halfSize && std::fabs(pos.z - landing.z) <= halfSize))
        {
            continue;
        }

        height = landing.y;
        return true;
    }
    return false;
}
