#pragma once
/// <summary>
/// プレイヤーや敵を案内するクラス（A*探索）
/// </summary>
#include"../Library/myDxLib.h"
#include<vector>
#include"StageData.h"
#include"Stage.h"
class Stage;
class Guide
{
public:
	Guide(const Stage& stage,const std::vector<FloorData>&floors,const int&currentGoalFloor);
	~Guide();
	VECTOR3 GetPatorolPoint(const VECTOR3& pos, const int& floorIndex);
	std::vector<VECTOR3> Navigation(const VECTOR3& Goal, const VECTOR3& pos, const int& floorIndex,
		const bool& CanUseStair, const bool& usePlayerGuide = false);
private:
	struct SearchNode
	{
		int x = -1;
		int z = -1;
		int g = -1;
		int h = -1;
		int parentX = -1;
		int parentZ = -1;
	};
	bool FindNearestStairTarget(const VECTOR3& pos, int floorIndex, int& goalX, int& goalZ);
	bool GetStairEntrance(const StairData& stair, int floorIndex, VECTOR3& entrance);
	void TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ,
		int floorIndex, const bool& CanUseStair);
	int FindLowestCostNodeIndex();
	bool FindParentNode(const SearchNode& child, SearchNode& parent);
	std::vector<VECTOR3> BuildPath(const SearchNode& goalNode, int floorIndex);
	std::vector<SearchNode> openList_;
	std::vector<SearchNode> alreadyNode_;
	const std::vector<FloorData>& floors_;
	const int& currentGoalFloorIndex_;
	const Stage& stage_;
};

