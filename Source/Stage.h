#pragma once

#include "Character.h"
#include"StageCollision.h"
#include <string>
#include <vector>
#include"Guide.h"

// CSVに記録する目的地のマス番号。
enum class GoalType
{
    Min = 10,
    TeacherRoom = 11,
    ScienceRoom = 12,
    MusicRoom = 13,
    Gym = 14,
    Max = 15,
};

// A*探索で使用するノード。座標はワールド座標ではなくマップの添字。
struct SearchNode
{
    int x = -1;
    int z = -1;
    int g = -1;       // 開始地点からここまでの移動コスト。
    int h = -1;       // ここから目的地までの推定コスト。
    int parentX = -1; // 経路復元に使う、直前のノードのX座標。
    int parentZ = -1; // 経路復元に使う、直前のノードのZ座標。
};



class Guide;
class StageCollision;
class Stage : public Character
{
public:
    // 生成・更新・描画
    Stage();
    ~Stage() override;

    void Update() override;
    void Draw() override;

    // マップ判定・座標変換
    bool IsWalkable(const int& x, const int& z, const int& floorIndex, const bool& CanUseStair, const bool& PlayerWalk=false)const;
    bool CanMoveBetween(
        int fromX, int fromZ,
        int toX, int toZ,
        int floorIndex,
        bool canUseStair) const;
    bool IsOnMap(const int& x, const int& y, const int& floorIndex)const;
    VECTOR3 PositionOptimizer(const int& x, const int& z, const FloorData& floor)const;

  
    std::vector<VECTOR3>Navigation(const VECTOR3& pos,const int&floorIndex,const bool& CanUseStair,const bool&PlayerGuide=false);
    // ゴール判定・案内表示
    std::vector<VECTOR3> GetGoalPoint() { return goalPoint_; }
    bool IsGoal(const VECTOR3& pos, const int& floorIndex);
    void UpdateGuide(const VECTOR3& playerPos, const int& floorIndex);

    // 階数・移動先の判定
    int CheckFloorIndex(const VECTOR3& pos, int& floorIndex);
    // 壁すり後の移動量・床の高さ・階数を参照引数へ反映する。
    void Collision(const VECTOR3& pos, VECTOR3& dir, float& height, int& floorIndex); 
    std::vector<StairData> stairs;
    VECTOR3 GetCellCenter(int x, int z, const FloorData& floor)const;
    void PosToMap(const VECTOR3& pos, int& x, int& z, const int& floorIndex)const;
    std::vector<VECTOR3> stairLandingPositions_;
    bool HasTile(const FloorData& floor, const MapCell& cell, int tile);
private:
    // 初期化・読み込み
    void LoadFloors();
    void ReadFloorMap(const std::string& path, FloorData& floor);
    void CollectFloorPoints(FloorData& floor);
    void CollectCellPoint(FloorData& floor, int x, int z);
    void SpawnFloorObjects(const FloorData& floor, int floorIndex);
    void SpawnCellObject(const FloorData& floor, int x, int z, int floorIndex);
    void CollectAllStairs();
    void SelectRandomGoal();

    // フロア・目的地・案内・階段の描画
    void DrawFloor(const FloorData& floor);
    void DrawCell(const FloorData& floor, int x, int z);
    void DrawCellBlock(const FloorData& floor, int x, int z,bool isFloor,bool isLanding=false);
    void DrawGoalMarker(VECTOR3 center);
    void DrawGuide();
    void DrawStairs();
    void DrawStairLanding();
   
    // 階段データの収集（開始マス → 踊り場 → 上段）
    void CollectStairs(const FloorData& lowerFloor, const FloorData& upperFloor,
        const int& lowFloorIndex, const int& upFloorIndex);
    void CollectStairAt(const FloorData& floor, const MapCell& start, float stairHeight,
        int lowFloorIndex, int upFloorIndex);
   
    bool FindAdjacentTile(const FloorData& floor, const MapCell& origin, int tile,
        const std::vector<MapCell>& directions, MapCell& result);
    std::vector<MapCell> CollectLandingCells(const FloorData& floor, const MapCell& start);
    void AddLandingNeighbors(const FloorData& floor, const MapCell& current,
        std::vector<std::vector<bool>>& visited, std::vector<MapCell>& cells);
    void RegisterLandings(const FloorData& floor, const std::vector<MapCell>& cells,
        float stairHeight);
    void RegisterUpperStair(const FloorData& floor, const std::vector<MapCell>& cells,
        float stairHeight, int lowFloorIndex, int upFloorIndex, const bool& Direct=false);

    // 移動・壁すり・階段・踊り場の判定
    bool CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos, int& floorIndex,const bool&EnterDown=false);
    void ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir, int floorIndex);
    bool IsInsideStair(const VECTOR3& pos, const StairData& stair);
    bool TryChangeFloorOnStair(const VECTOR3& pos, const VECTOR3& nextPos, const StairData& stair,
        float& height, int& floorIndex);
    bool TryGetStairHeight(const VECTOR3& pos, const StairData& stair, float& height);
    bool TryGetLandingHeight(const VECTOR3& pos, float& height);

    // フロア・階段
    std::vector<FloorData> floors_;
    
    

    // A*探索中の作業データ
    std::vector<SearchNode> openList_;
    std::vector<SearchNode> alreadyNode_;

    // 現在の目的地・案内経路
    VECTOR3 currentGoal_;
    int currentGoalFloorIndex_;
    std::vector<VECTOR3> guideRoute_;

    // 既存コードとの互換性のため、元のメンバーも維持する。
    std::vector<std::vector<int>> mapData_;
    std::vector<VECTOR3> PatorolPoint_;
    std::vector<VECTOR3> goalPoint_;
    
    bool isInitialized_ = false;
    Guide* guide_;
	StageCollision* collision_;
    float StartX;
    float maxRows;
};
