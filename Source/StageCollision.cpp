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
		onStair_ = true;
        return;
    }
    height = floors_[floorIndex].height;
	onStair_ = false;
    return;
}

bool StageCollision::CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos,const int& floorIndex)
{
    // 上階へ出る移動は、上階のマップで移動先を確認する
    for (const auto& stair : stage_.stairs)
    {
        if (floorIndex != stair.lowFloorIndex)
        {
            continue;
        }

        if (!onStair_ || !IsInsideStair(pos, stair))
        {
            continue;
        }

        // ここからは、現在乗っている階段の移動判定
        VECTOR3 offset = VSub(nextPos, stair.startPos);
        float distance = VDot(offset, stair.upDir);

        float sideX = offset.x - stair.upDir.x * distance;
        float sideZ = offset.z - stair.upDir.z * distance;

        // 横からは出られない
        if (std::fabs(sideX) > stair.width * 0.5f ||
            std::fabs(sideZ) > stair.width * 0.5f)
        {
            return false;
        }

        // 階段の範囲内なら移動可能
        if (distance >= 0.0f && distance <= stair.length)
        {
            return true;
        }

        // 上階につながる上端を越えた場合
        if (stair.reachesUpper && distance > stair.length)
        {
            int targetX, targetZ;
            int targetFloor = stair.upFloorIndex;

            stage_.PosToMap(nextPos, targetX, targetZ, targetFloor);

            if (!stage_.IsOnMap(targetX, targetZ, targetFloor))
            {
                return false;
            }

            return floors_[targetFloor].map[targetZ][targetX] != WALL;
        }
    }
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
 
    //上の廊下から下の階段or踊り場に直でいけないようにする
    if (pretile == CAN_WALKABLE && (nexttile == DOWN_STAIR_LANDING_NUMBER||nexttile == DOWN_STAIR_NUMBER))
    {
        return false;
    }
	//踊り場から廊下に直でいけないようにする
    if (pretile == STAIR_LANDING_NUMBER && nexttile == CAN_WALKABLE) {
        return false;
    }
	//踊り場から上の廊下に直でいけないようにする
    if (pretile == DOWN_STAIR_LANDING_NUMBER && nexttile == CAN_WALKABLE) {
        return false;
    }
    if (pretile == CAN_WALKABLE && nexttile == DOWN_STAIR_NUMBER)
    {
		return false;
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
            int checkfloorIndex = floorIndex - 1;
            pretile = floors_[checkfloorIndex].map[prez][prex];
            nexttile = floors_[checkfloorIndex].map[nextz][nextx];
            if (pretile == STAIR_START_NUMBER && nexttile == STAIR_LANDING_NUMBER) {
                floorIndex--;
              
                return;
            }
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
