#pragma once
#include"../Library/myDxLib.h"
#include"StageData.h"
struct GroundInfo 
{
    float height=0.0f;
    int stairIndex=-1;
};
class Stage;
class StageCollision
{
public:
	StageCollision(const Stage& stage, const std::vector<FloorData>& floors);
	~StageCollision();
	void Collision(const VECTOR3& pos, VECTOR3& dir, float& height, const float& radius, int& floorIndex,int &stairIndex);

    bool CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos,const int& floorIndex);
    void ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir,const int& floorIndex);
    bool IsInsideStair(const VECTOR3& pos, const StairData& stair);
    void TryChangeFloor(
        const VECTOR3& pos,
        const VECTOR3& nextPos,
        int& floorIndex
    );
    bool TryGetStairHeight(const VECTOR3& pos, const StairData& stair, float& height);
    bool TryGetLandingHeight(const VECTOR3& pos, float& height, int currentIndex);
    StageCollision* GetThisPointer() { return this; }
    bool IsCameraBlocked(VECTOR3& pos,const float& radius, int floorIndex);
    VECTOR3 Push(const VECTOR3& pos, const float& radius, const int& floorIndex);
private:
   GroundInfo GetGroundHeight(const VECTOR3& pos, int floorIndex);
    const Stage& stage_;
    const std::vector<FloorData>& floors_;
    GroundInfo GInfo_;
};