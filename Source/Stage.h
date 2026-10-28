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
class Stage :public Character
{
public:
    Stage();
    ~Stage() override;

    void Update() override;
    void Draw() override;

    bool IsWalkable(int x,int z);//歩けるかどうかを判定する関数
    VECTOR3 GetPatorolPoint(const VECTOR3& pos);//巡回する場所を探索する関数
    bool IsOnMap(int x,int y);//マップ内かどうかを判定する関数
    VECTOR3 PositionOptimizer(int x,int z);//ポジションを最適化する関数
    std::vector<VECTOR3> Navigation(const VECTOR3 & Goal, const VECTOR3 & pos);//行きたい場所までの案内する関数
    std::vector<VECTOR3>GetGoalPoint() { return goalPoint_; }
    bool IsGoal(const VECTOR3& pos);
    void UpdateGuide(const VECTOR3& playerPos);
private:
    void TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ);
    VECTOR3 GetCellCenter(int x, int z);
    void PosToMap(const VECTOR3& pos,int &x,int &z);
    void DrawGuide();
    std::vector<std::vector<int>> mapData_;
    std::vector<SearchNode>openList_;
    std::vector<SearchNode>alreadyNode_;
    std::vector<VECTOR3>PatorolPoint_;
    std::vector<VECTOR3>goalPoint_;
    VECTOR3 currentGoal_;           
    bool isInitialized_ = false;
    std::vector<VECTOR3> guideRoute_;
};