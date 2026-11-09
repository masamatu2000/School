#pragma once
#include"Character.h"
#include<vector>
enum class GoalType
{
    Min=10,
    TeacherRoom = 11,
    ScienceRoom=12,
    MusicRoom=13,
    Gym=14,
    Max=15,
};
/// <summary>
/// 探索する時のデータ
/// </summary>
struct SearchNode
{
    int x=-1;//マップ上の行きたい場所のx
    int z=-1;//マップ上の行きたい場所のz
    int g=-1;//ここまで来たコスト
    int h=-1;//ゴールまでのコスト
    int parentX=-1;//元々の位置ｘ
    int parentZ=-1;//元々の位置z
};
struct FloorData //一階分のデータ
{
    float height;
    std::vector<std::vector<int>> map;
    std::vector<VECTOR3> patrolPoints;
    std::vector<VECTOR3>goalPoints;
};
struct StairData
{
	VECTOR3 startPos;
    VECTOR3 upDir;
    float length;
    float height;
    float width;
    int lowFloorIndex;
    int upFloorIndex;
    bool reachesUpper = false;
};
class Stage :public Character
{
public:
    Stage();
    ~Stage() override;

    void Update() override;
    void Draw() override;

    bool IsWalkable(const int& x,const int& z,const int& floorIndex,const bool& CanUseStair);//歩けるかどうかを判定する関数
    VECTOR3 GetPatorolPoint(const VECTOR3& pos,const int& floorIndex);//巡回する場所を探索する関数
    bool IsOnMap(const int& x,const int& y,const int& floorIndex);//マップ内かどうかを判定する関数
    VECTOR3 PositionOptimizer(const int& x,const int& z, const FloorData& floor);//ポジションを最適化する関数
    std::vector<VECTOR3> Navigation(const VECTOR3 & Goal, const VECTOR3 & pos,const int& floorIndex,const bool& CanUseStair);//行きたい場所までの案内する関数
    std::vector<VECTOR3>GetGoalPoint() { return goalPoint_; }
    bool IsGoal(const VECTOR3& pos,const int& floorIndex);
    void UpdateGuide(const VECTOR3& playerPos,const int& floorIndex);
	int CheckFloorIndex(const VECTOR3& pos,int& floorIndex);
	bool IsHitCollider(const VECTOR3& pos, VECTOR3& dir,float& height,int& floorIndex);
private:
    void TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ, int floorIndex,const bool& CanUseStair);
    VECTOR3 GetCellCenter(int x, int z, const FloorData& floor);
    void PosToMap(const VECTOR3& pos,int &x,int &z,const int& floorIndex);
    void DrawGuide();
	void DrawStairs();
	void DrawStairLanding();
    void CollectStairs(const FloorData& lowerFloor, const FloorData& upperFloor,const int&lowFloorIndex,const int& upFloorIndex);
    std::vector<FloorData> floors_;
    std::vector<std::vector<int>> mapData_;
    std::vector<SearchNode>openList_;
    std::vector<SearchNode>alreadyNode_;
    std::vector<VECTOR3>PatorolPoint_;
    std::vector<VECTOR3>goalPoint_;
    VECTOR3 currentGoal_;           
    bool isInitialized_ = false;
    std::vector<VECTOR3> guideRoute_;
    int currentGoalFloorIndex_;
    std::vector<StairData> stairs;
    std::vector<VECTOR3> stairLandingPositions_;
};