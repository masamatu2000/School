#include "StageCollision.h"
#include <cmath>
#include"Stage.h"
#include <algorithm>
#include <cstdio>
#include<Windows.h>

using namespace STAGE_DATA;

StageCollision::StageCollision(const Stage& stage,const std::vector<FloorData>& floors)
	:stage_(stage), floors_(floors)
{ 
}

StageCollision::~StageCollision()
{
}

void StageCollision::Collision(const VECTOR3& pos, VECTOR3& dir, float& height, const float&radius,int& floorIndex, int& stairIndex)
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return;
    }
 
    ApplyWallSliding(pos, dir, floorIndex);

    
    VECTOR3 push = Push(pos,radius, floorIndex);
    dir = VAdd(dir, push);
    VECTOR3 nextPos = VAdd(pos, dir);
    TryChangeFloor(pos, nextPos, floorIndex);
   
    GInfo_ = GetGroundHeight(nextPos, floorIndex);
    height = GInfo_.height;
    stairIndex = GInfo_.stairIndex;

    return;
}



bool StageCollision::CanMoveTo(
    const VECTOR3& pos,
    const VECTOR3& nextPos,
    const int& floorIndex)
{
   
    int nextFloorIndex = floorIndex;
    GroundInfo current = GetGroundHeight(pos, floorIndex);
    TryChangeFloor(pos, nextPos, nextFloorIndex);
    GroundInfo next = GetGroundHeight(nextPos, nextFloorIndex);
    float difference = std::fabs(next.height - current.height);

    const float MAX_STEP_HEIGHT = 10.0f;
    if (difference > MAX_STEP_HEIGHT) {
        return false;
    }

    int preX, preZ;
    int nextX, nextZ;

    stage_.PosToMap(pos, preX, preZ, floorIndex);
    stage_.PosToMap(nextPos, nextX, nextZ, nextFloorIndex);

    if (!stage_.IsOnMap(preX, preZ, floorIndex) ||
        !stage_.IsOnMap(nextX, nextZ, nextFloorIndex))
    {
        return false;
    }

    const int preTile =(floors_[floorIndex].map[preZ][preX]);

    const int nextTile =(floors_[nextFloorIndex].map[nextZ][nextX]);

    // 階段上での移動判定
    if (current.stairIndex!=-1)
    {
        const auto& stairs = stage_.GetStairs();
        const auto& stair = stairs[current.stairIndex];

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
        }
    return preTile != WALL && nextTile != WALL;
}

void StageCollision::ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir,const int& floorIndex)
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

    for (const auto& stair : stage_.GetStairs())
    {
        float prevdistance = VDot(VSub(pos, stair.startPos), stair.upDir);
        float nextdistance = VDot(VSub(nextPos, stair.startPos), stair.upDir);
		// 上階から直接降りる場合の判定
        const bool entersDirectStairFromAbove =
            stair.type == StairType::Direct &&
            stair.reachesUpper &&
            floorIndex == stair.upFloorIndex &&
            prevdistance > stair.length &&
            nextdistance <= stair.length &&
            IsInsideStair(nextPos, stair);

        if (entersDirectStairFromAbove)
        {
            floorIndex = stair.lowFloorIndex;
            return;
        }

        if (!stair.reachesUpper ||
            floorIndex != stair.lowFloorIndex)
        {
            continue;
        }
      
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

bool StageCollision::TryGetLandingHeight(const VECTOR3& pos, float& height,int currentIndex)
{ 
    const float halfSize = BOX_SIZE * 0.5f;
    for (const auto& landing : stage_.GetLandings())
    {
        if (currentIndex != landing.Index)
        {
            continue;
        }
        if (!(std::fabs(pos.x - landing.pos.x) <= halfSize && std::fabs(pos.z - landing.pos.z) <= halfSize))
        {
            continue;
        }

        height = landing.pos.y;
        return true;
    }
    return false;
}


bool StageCollision::IsCameraBlocked(
    VECTOR3& pos,const float& radius,int floorIndex)
{
  
    if (floorIndex < 0 ||
        floorIndex >= static_cast<int>(floors_.size()))
    {
        return true;
    }

    int x, z;
    stage_.PosToMap(pos, x, z, floorIndex);

    if (!stage_.IsOnMap(x, z, floorIndex))
    {
        return true;
    }
    VECTOR3 push = Push(pos,radius, floorIndex);
    pos = pos+push;
    return push.Size() > 0.0f;
}

VECTOR3 StageCollision::Push(const VECTOR3& pos,const float&radius,const int&floorIndex)
{
    int x, z;
    stage_.PosToMap(pos,x,z,floorIndex);
    MapCell start = { x,z };
    auto floor = stage_.GetFloors();
    auto walls = stage_.FindAdjacentTiles(floor[floorIndex], start, WALL, directions);
    VECTOR3 correctedPos = pos;
    bool hasOpenUpperExit = false;
    MapCell upperExitCell{};
    for (const auto& stair : stage_.GetStairs())
    {
        if (!stair.reachesUpper ||
            floorIndex != stair.lowFloorIndex ||
            !IsInsideStair(pos, stair))
        {
            continue;
        }

        // 上端の境界からわずかに先を調べて、出口側のセルを取る
        constexpr float exitOffset = 0.01f;
        const VECTOR3 exitPos = VAdd(
            stair.startPos, VScale(stair.upDir, stair.length + exitOffset));

        int upperX, upperZ;
        stage_.PosToMap(exitPos, upperX, upperZ, stair.upFloorIndex);

        if (!stage_.IsOnMap(upperX, upperZ, stair.upFloorIndex))
        {
            continue;
        }

        // 出口の通行条件がほかにもあるなら、CanMoveTo の上階出口と揃える
        if (floor[stair.upFloorIndex].map[upperZ][upperX] == WALL)
        {
            continue;
        }

        // walls は下階から取得しているので、除外する座標も下階で求める
        stage_.PosToMap(exitPos, upperExitCell.x, upperExitCell.z, floorIndex);
        hasOpenUpperExit = true;
        break;
    }
    for (const auto& wall : walls)
    {
        if (hasOpenUpperExit &&
            wall.x == upperExitCell.x &&
            wall.z == upperExitCell.z)
        {
            continue;
        }


        VECTOR3 push = VZero;
        float halfSize = BOX_SIZE * 0.5f;
        VECTOR3 wallCenter = stage_.GetCellCenter(wall.x, wall.z, floor[floorIndex]);
        float minX = wallCenter.x - halfSize;
        float maxX = wallCenter.x + halfSize;
        float minZ = wallCenter.z - halfSize;
        float maxZ = wallCenter.z + halfSize;
        VECTOR3 closestPoint = correctedPos;
        closestPoint.x = std::clamp(correctedPos.x, minX, maxX);
        closestPoint.z = std::clamp(correctedPos.z, minZ, maxZ);
        VECTOR3 difference = VSub(correctedPos, closestPoint);
        float distance = difference.Size();
        if (distance > 0.0f && distance < radius)
        {
            VECTOR3 normal = VScale(difference, 1.0f / distance);
            float pushDistance = radius - distance;
            // この分だけプレイヤーの位置を押し戻す
            push = VScale(normal, pushDistance);
        }
        else if (distance <= 0.0f)
        {
            float left = correctedPos.x - minX;
            float right = maxX - correctedPos.x;
            float back = correctedPos.z - minZ;
            float front = maxZ - correctedPos.z;
            float NearX = (std::min)(left, right);
            float NearZ = (std::min)(back, front);
            if (NearX <= NearZ)
            {
                // 左の面なら−X、右の面なら＋X
                float pushX = (left <= right)
                    ? -(left + radius)
                    : (right + radius);

                push = VECTOR3{ pushX, 0.0f, 0.0f };
            }
            else
            {
                // 奥の面（minZ）なら−Z、手前の面（maxZ）なら＋Z
                float pushZ = (back <= front)
                    ? -(back + radius)
                    : (front + radius);

                push = VECTOR3{ 0.0f, 0.0f, pushZ };
            }
        }
        if (push.x != 0.0f || push.z != 0.0f)
        {
            char message[160];
            std::snprintf(
                message, sizeof(message),
                "floor=%d wall=(%d,%d) distance=%.2f radius=%.2f push=(%.2f,%.2f)\n",
                floorIndex, wall.x, wall.z, distance, radius, push.x, push.z);
            OutputDebugStringA(message);
        }
        correctedPos = VAdd(correctedPos, push);
    }
    return VSub(correctedPos, pos);
}

GroundInfo StageCollision::GetGroundHeight(const VECTOR3& pos, int floorIndex)
{
    GroundInfo info;
    float bestDifference = (std::numeric_limits<float>::max)();
    const auto& stairs = stage_.GetStairs();
    for (int i = 0;i < stairs.size();i++)
    {
        const bool matchesFloor =
            stairs[i].lowFloorIndex == floorIndex ||
            (stairs[i].reachesUpper && stairs[i].upFloorIndex == floorIndex);

        float candidateHeight = 0.0f;
        if (!matchesFloor || !TryGetStairHeight(pos, stairs[i], candidateHeight))
        {
            continue;
        }

        const float difference = std::fabs(candidateHeight - pos.y);
        if (difference < bestDifference)
        {
            bestDifference = difference;
            info.height = candidateHeight;
            info.stairIndex = i;
        }
    }
    if (info.stairIndex != -1) return info;
    float height = pos.y;
    if (TryGetLandingHeight(pos, info.height, floorIndex))
    {
        return info;
    }
    info.height = floors_[floorIndex].height;
    return info;
}
