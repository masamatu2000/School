#pragma once
#include"Stage.h"
#include "StageData.h"
class Stage;
class StageRender
{
public:
	StageRender(const Stage& stage);
    ~StageRender();
	void Render();
private:
    void DrawFloor(const FloorData& floor, int floorIndex);
    void DrawCell(const FloorData& floor, int x, int z, int floorIndex);
    void DrawCellBlock(const FloorData& floor, int x, int z, const int& Cell, int floorIndex);
    void DrawGoalMarker(VECTOR3 center);
    void DrawGuide();
    void DrawStairs();
    void DrawStairLanding();
    void DrawFloorTile(const VECTOR3& center, float floorY);
	const Stage& stage_;
    int floortile_;
    int classroomModel_;
};