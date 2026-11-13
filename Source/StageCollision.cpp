#include "StageCollision.h"
#include <cmath>
#include"Stage.h"
using namespace STAGE_DATA;
StageCollision::StageCollision(const Stage& stage,const std::vector<FloorData>& floors)
    :stage_(stage), floors_(floors)
{ 
}

StageCollision::~StageCollision()
{
}

bool StageCollision::IsHitCollider(const VECTOR3& pos, VECTOR3& dir, float& height, int& floorIndex)
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return false;
    }
    static bool EnterdDownStair = false;
	static bool StairMove = false;
    VECTOR3 nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;
    // 先に全階段の出口を調べる
   /* for (const auto& stair : stage_.stairs)
    {
        if (TryChangeFloorOnStair(
            pos, nextPos, stair, height, floorIndex))
        {
            return true;
        }
    }*/
    ApplyWallSliding(pos, dir, floorIndex);
    nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;
    if (!CanMoveTo(pos, nextPos, floorIndex, stage_.stairs[0]))
    {
        return false;
    }
    // 元の処理と同じく、階段ごとに「端を越えた判定 → 階段上の判定」を行う。
    for (const auto& stair : stage_.stairs)
    {

        if (TryGetStairHeight(nextPos, stair, height))
        {
            return true;
        }
    }
    if (TryGetLandingHeight(nextPos, height))
    {
        return true;
    }

    height = floors_[floorIndex].height;
    return true;
}

bool StageCollision::CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos, int& floorIndex, const StairData& stair)
{

    int prex, prez;
    stage_.PosToMap(pos, prex, prez, floorIndex);
    int nextx, nextz;
    stage_.PosToMap(nextPos, nextx, nextz, floorIndex);
    if (!stage_.IsOnMap(prex, prez, floorIndex) || !stage_.IsOnMap(nextx, nextz, floorIndex))
    {
        return false;
    }
    int pretile = floors_[floorIndex].map[prez][prex];
    int nexttile = floors_[floorIndex].map[nextz][nextx];
    //二階から降りるとき(踊場経由)
    if (pretile == STAIR_START_NUMBER && nexttile == DOWN_STAIR_LANDING_NUMBER)
    {
        if(floorIndex > 0)
        {
            int checkfloorIndex = floorIndex - 1;
            pretile = floors_[checkfloorIndex].map[prez][prex];
            nexttile = floors_[checkfloorIndex].map[nextz][nextx];
            if (pretile == STAIR_START_NUMBER && nexttile == STAIR_LANDING_NUMBER) {
                floorIndex--;
                return true;
            }
        }
    }
    //二階から降りるとき（ダイレクト）
    else if (pretile == STAIR_START_NUMBER && nexttile == DOWN_STAIR_NUMBER)
    {
        if(floorIndex > 0)
        {
            floorIndex--;
            return true;
        }
    }
    //上の廊下から下の階段の踊り場に直でいけないようにする
    if (pretile == CAN_WALKABLE && nexttile == DOWN_STAIR_LANDING_NUMBER)
    {
        return false;
    }
    //踊り場から下の階の廊下に直でいけないようにする
    if (pretile == STAIR_LANDING_NUMBER && nexttile == CAN_WALKABLE) {
        return false;
    }
    if (IsInsideStair(pos, stair) && !IsInsideStair(nextPos, stair)) {
        if (pretile == STAIR_UP_NUMBER) 
        {
			floorIndex++;
        }
        return true;
    }

    if(pretile != WALL && nexttile != WALL)
    {
        return true;
    }
    return false;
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

//bool StageCollision::TryChangeFloorOnStair(const VECTOR3& pos, const VECTOR3& nextPos, const StairData& stair, float& height, int& floorIndex)
//{
//    const float previousDistance = VDot(VSub(pos, stair.startPos), stair.upDir);
//    const float nextDistance = VDot(VSub(nextPos, stair.startPos), stair.upDir);
//    if (!IsInsideStair(pos, stair))
//    {
//        return false;
//    }
//    const bool crossedUpperExit =
//        stair.reachesUpper && previousDistance <= stair.length && nextDistance > stair.length;
//    const bool crossedLowerExit =
//        !stair.reachesUpper && previousDistance >= 0.0f && nextDistance < 0.0f;
//    if (stair.type == StairType::Direct && stair.reachesUpper)
//    {
//        const bool crossedUpperExitDirect =
//            previousDistance <= stair.length &&
//            nextDistance > stair.length;
//
//        if (!crossedUpperExitDirect)
//        {
//              return false;
//        }
//
//        const int targetFloorIndex = stair.upFloorIndex;
//        if (targetFloorIndex < 0 ||
//            targetFloorIndex >= static_cast<int>(floors_.size()))
//        {
//            return false;
//        }
//
//        int x, z;
//        stage_.PosToMap(nextPos, x, z, targetFloorIndex);
//
//        if (!stage_.IsOnMap(x, z, targetFloorIndex) ||
//            !stage_.IsWalkable(x, z, targetFloorIndex, true))
//        {
//            return false;
//        }
//
//        floorIndex = targetFloorIndex;
//        height = floors_[targetFloorIndex].height;
//        return true;
//    }
//    if (!crossedUpperExit && !crossedLowerExit)
//    {
//        return false;
//    }
//    const int targetFloorIndex = crossedUpperExit ? stair.upFloorIndex : stair.lowFloorIndex;
//    if (targetFloorIndex < 0 || targetFloorIndex >= static_cast<int>(floors_.size()))
//    {
//        return false;
//    }
//    floorIndex = targetFloorIndex;
//    height = floors_[targetFloorIndex].height;
//    return true;
//}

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
