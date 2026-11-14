#pragma once
#include"../Library/myDxLib.h"
#include"StageData.h"
class Stage;
class StageCollision
{
public:
	StageCollision(const Stage& stage, const std::vector<FloorData>& floors);
	~StageCollision();
	void Collision(const VECTOR3& pos, VECTOR3& dir, float& height, int& floorIndex);

    bool CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos,const int& floorIndex);
    void ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir, int floorIndex);
    bool IsInsideStair(const VECTOR3& pos, const StairData& stair);
    void TryChangeFloor(
        const VECTOR3& pos,
        const VECTOR3& nextPos,
        int& floorIndex
    );
    bool TryGetStairHeight(const VECTOR3& pos, const StairData& stair, float& height);
    bool TryGetLandingHeight(const VECTOR3& pos, float& height);

private:
    const Stage& stage_;
    const std::vector<FloorData>& floors_;
    bool onStair_;
};