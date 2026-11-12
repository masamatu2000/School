#pragma once
#include"../Library/myDxLib.h"
#include"StageData.h"
class Stage;
class StageCollision
{
public:
	StageCollision(const Stage& stage, const std::vector<FloorData>& floors);
	~StageCollision();
	bool IsHitCollider(const VECTOR3& pos, VECTOR3& dir, float& height, int& floorIndex);

    bool CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos, int& floorIndex, const bool& EnterDown = false);
    void ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir, int floorIndex);
    bool IsInsideStair(const VECTOR3& pos, const StairData& stair);
    bool TryChangeFloorOnStair(const VECTOR3& pos, const VECTOR3& nextPos, const StairData& stair,
        float& height, int& floorIndex);
    bool TryGetStairHeight(const VECTOR3& pos, const StairData& stair, float& height);
    bool TryGetLandingHeight(const VECTOR3& pos, float& height);

private:
    const Stage& stage_;
    const std::vector<FloorData>& floors_;

};