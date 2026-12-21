#include "Stage.h"
#include "csvReader.h"
#include "Player.h"
#include "Enemy.h"
#include"StageData.h"
#include"StageRender.h"
#include <algorithm>
#include <cmath>
#include<math.h>
#include <limits>
#include <string>
#include <vector>
#include<cassert>
using namespace STAGE_DATA;
namespace {

}
// ------------------------------------------------------------
// 生成・初期化
// ------------------------------------------------------------

Stage::Stage()
{
    currentGoalFloorIndex_ = -1;
    PatorolPoint_.clear();
    openList_.clear();
    goalPoint_.clear();
    stairs.clear();
    LoadFloors();
    // Stageの初期化時に1回
    classroomModel_ = MV1LoadModel("Assets/Model/ClassRoom.mv1");
    MV1SetScale(classroomModel_, VGet(400.0f, 180.0f, 400.0f));
    // マテリアルの数を取得
    int materialNum = MV1GetMaterialNum(classroomModel_);

    // 全マテリアルの環境光反射率を変更
    for (int i = 0; i < materialNum; i++)
    {
        MV1SetMaterialAmbColor(
            classroomModel_,
            i,
            GetColorF(1.0f, 1.0f, 1.0f, 1.0f)
        );
    }
    // マップの幅を計算して、ステージの左下を原点にするためのオフセットを求める。
    float maxColumns = 0.0f;
    for (const auto& floorData : floors_)
    {
        if (floorData.map.empty())
        {
            continue;
        }

        float columns = static_cast<float>(floorData.map[0].size());
        if (columns > maxColumns)
        {
            maxColumns = columns;
        }
    }
    float mapWidth = maxColumns * BOX_SIZE;
    StartX = -mapWidth / 2.0f;
    // マップの高さを計算して、ステージの左下を原点にするためのオフセットを求める。
    maxRows = 0.0f;
    for (const auto& floorData : floors_)
    {
        float rows = static_cast<float>(floorData.map.size());
        if (rows > maxRows)
        {
            maxRows = rows;
        }
    }
   
    for (int i = 0; i < static_cast<int>(floors_.size()); ++i)
    {
        CollectFloorPoints(floors_[i]);
    }
    CollectAllStairs();
    SelectRandomGoal();
    guide_ = new Guide(*this, floors_, currentGoalFloorIndex_);
    collision_ = new StageCollision(*this, floors_);
    render_ = new StageRender(*this);
    for (int i = 0; i < static_cast<int>(floors_.size()); ++i)
    {
        SpawnFloorObjects(floors_[i], i);
    }
 
    
    floortile_ = LoadGraph("Assets/Model/floortile.png");
}

Stage::~Stage()
{
    currentGoalFloorIndex_ = -1;
    PatorolPoint_.clear();
    openList_.clear();
    goalPoint_.clear();
    stairs.clear();
	delete guide_;
	delete collision_;
}

void Stage::Update()
{
}

void Stage::LoadFloors()
{
    CsvReader settings(STAGE_DIRECTORY + "MapFloors.csv");
    // 先頭行は見出しなので、1行目から読み込む。
    for (int row = 1; row < settings.GetLines(); ++row)
    {
        FloorData floor;
        floor.height = settings.GetFloat(row, 1);
        ReadFloorMap(STAGE_DIRECTORY + settings.GetString(row, 0), floor);
        floors_.push_back(floor);
    }
}

void Stage::ReadFloorMap(const std::string& path, FloorData& floor)
{
    CsvReader csv(path);
    for (int z = 0; z < csv.GetLines(); ++z)
    {
        std::vector<int> row;
        for (int x = 0; x < csv.GetColumns(z); ++x)
        {
            row.push_back(csv.GetInt(z, x));
        }
        floor.map.push_back(row);
    }
}

void Stage::CollectFloorPoints(FloorData& floor)
{
    for (int z = 0; z < static_cast<int>(floor.map.size()); ++z)
    {
        for (int x = 0; x < static_cast<int>(floor.map[z].size()); ++x)
        {
            CollectCellPoint(floor, x, z);
        }
    }
}

void Stage::CollectCellPoint(FloorData& floor, int x, int z)
{
    switch (floor.map[z][x])
    {
    case static_cast<int>(GoalType::TeacherRoom):
    case static_cast<int>(GoalType::ScienceRoom):
    case static_cast<int>(GoalType::MusicRoom):
    case static_cast<int>(GoalType::Gym):
        floor.goalPoints.push_back(GetCellCenter(x, z, floor));
        break;
    case PATROL_POINT_NUMBER:
        floor.patrolPoints.push_back(GetCellCenter(x, z, floor));
        break;
    }
}

void Stage::SpawnFloorObjects(const FloorData& floor, int floorIndex)
{
    for (int z = 0; z < static_cast<int>(floor.map.size()); ++z)
    {
        for (int x = 0; x < static_cast<int>(floor.map[z].size()); ++x)
        {
            SpawnCellObject(floor, x, z, floorIndex);
        }
    }
}

void Stage::SpawnCellObject(const FloorData& floor, int x, int z, int floorIndex)
{
    switch (floor.map[z][x])
    {
    case PLAYER_SPAWNPOS_NUMBER:
        new Player(GetCellCenter(x, z, floor), floorIndex);
        break;
    case ENEMY_SPAWNPOS_NUMBER:
        new Enemy(GetCellCenter(x, z, floor), floorIndex, false);
        break;
    }
}

void Stage::CollectAllStairs()
{
    for (int i = 0; i + 1 < static_cast<int>(floors_.size()); ++i)
    {
        CollectStairs(floors_[i], floors_[i + 1], i, i + 1);
    }
}

void Stage::SelectRandomGoal()
{
    std::vector<int> goalFloors;
    for (int i = 0; i < static_cast<int>(floors_.size()); ++i)
    {
        if (floors_[i].goalPoints.empty())
        {
            continue;
        }
        goalFloors.push_back(i);
    }
    if (goalFloors.empty())
    {
        return;
    }

    const int index = GetRand(static_cast<int>(goalFloors.size()) - 1);
    currentGoalFloorIndex_ = goalFloors[index];
    const auto& goals = floors_[currentGoalFloorIndex_].goalPoints;
    const int goalIndex = GetRand(static_cast<int>(goals.size()) - 1);
    currentGoal_ = goals[goalIndex];

}

// ------------------------------------------------------------
// 描画
// ------------------------------------------------------------

void Stage::Draw()
{
    render_->Render();
}


// ------------------------------------------------------------
// 階段データの収集
// ------------------------------------------------------------

void Stage::CollectStairs(const FloorData& lowerFloor, const FloorData& upperFloor,
    const int& lowFloorIndex, const int& upFloorIndex)
{
    const float stairHeight = (upperFloor.height - lowerFloor.height) * 0.5f;
    for (int z = 0; z < static_cast<int>(lowerFloor.map.size()); ++z)
    {
        for (int x = 0; x < static_cast<int>(lowerFloor.map[z].size()); ++x)
        {
            CollectStairAt(lowerFloor, { x, z }, stairHeight, lowFloorIndex, upFloorIndex);
        }
    }
}

bool Stage::HasTile(const FloorData& floor, const MapCell& cell, int tile)const
{
    if (cell.z < 0 || cell.z >= static_cast<int>(floor.map.size()))
    {
        return false;
    }
    if (cell.x < 0 || cell.x >= static_cast<int>(floor.map[cell.z].size()))
    {
        return false;
    }
    return floor.map[cell.z][cell.x] == tile;
}

bool Stage::FindAdjacentTile(const FloorData& floor, const MapCell& origin, int tile,
    const std::vector<MapCell>& directions, MapCell& result)const
{

    for (const auto& direction : directions)
    {
        const MapCell next = { origin.x + direction.x, origin.z + direction.z };
        if (!HasTile(floor, next, tile))
        {
            continue;
        }

        result = next;
        return true;
    }
    return false;
}
std::vector<MapCell> Stage::FindAdjacentTiles(
    const FloorData& floor,
    const MapCell& origin,
    int tile,
    const std::vector<MapCell>& directions) const
{
    std::vector<MapCell> results;

    for (const auto& direction : directions)
    {
        MapCell next = {
            origin.x + direction.x,
            origin.z + direction.z
        };

        if (HasTile(floor, next, tile))
        {
            results.push_back(next);
        }
    }

    return results;
}
void Stage::CollectStairAt(const FloorData& floor, const MapCell& start, float stairHeight,
    int lowFloorIndex, int upFloorIndex)
{
    if (!HasTile(floor, start, STAIR_START_NUMBER))
    {
        return;
    }

    // 従来と同じ探索順（左・右・上・下）で最初の踊り場を選ぶ。
    MapCell landing;
    MapCell Upper;
    StairData stair{};
    StairData SecondStair{};
    stair.type = StairType::PassLanding;
    if (!FindAdjacentTile(floor, start, STAIR_LANDING_NUMBER, directions, landing))
    {
        if (!FindAdjacentTile(floor, start, STAIR_UP_NUMBER, directions, Upper))
        {
            return;
        }
        stair.type = StairType::Direct;
    }
    switch (stair.type)
    {
    case StairType::PassLanding:
        stair.reachesUpper = false;
        stair.upDir = VGet(landing.x - start.x, 0, start.z - landing.z);
        stair.startPos = VSub(
            GetCellCenter(start.x, start.z, floor),
            VScale(stair.upDir, BOX_SIZE*0.5f)
        );
        stair.length = BOX_SIZE;
        stair.height = stairHeight;
        stair.width = BOX_SIZE;
        stair.lowFloorIndex = lowFloorIndex;
        stair.upFloorIndex = upFloorIndex;
        stairs.push_back(stair);
        break;
    case StairType::Direct:

        stair.reachesUpper = false;
        stair.upDir = VGet(Upper.x - start.x, 0, start.z - Upper.z);
        stair.startPos = VSub(
            GetCellCenter(start.x, start.z, floor),
            VScale(stair.upDir, BOX_SIZE * 0.5f)
        );
        stair.length = BOX_SIZE;
        stair.height = stairHeight;
        stair.width = BOX_SIZE;
        stair.lowFloorIndex = lowFloorIndex;
        stair.upFloorIndex = upFloorIndex;
        stairs.push_back(stair);
        SecondStair.reachesUpper = true;
        SecondStair.upDir = stair.upDir;
        SecondStair.startPos = VAdd(stair.startPos, VScale(stair.upDir, stair.length));
       
        SecondStair.startPos.y = stair.startPos.y + stair.height;
        SecondStair.length = BOX_SIZE;
        SecondStair.height = stairHeight;
        SecondStair.width = BOX_SIZE;
        SecondStair.lowFloorIndex = lowFloorIndex;
        SecondStair.upFloorIndex = upFloorIndex;
        SecondStair.type = StairType::Direct;
        stairs.push_back(SecondStair);
        //RegisterUpperStair(floor, { start }, stairHeight, lowFloorIndex, upFloorIndex, true);
        return;
    }
    const auto landingCells = CollectLandingCells(floor, landing);
    RegisterLandings(floor, landingCells, stairHeight);
    RegisterUpperStair(floor, landingCells, stairHeight, lowFloorIndex, upFloorIndex);
}

std::vector<MapCell> Stage::CollectLandingCells(const FloorData& floor, const MapCell& start)
{
    std::vector<std::vector<bool>> visited;
    for (const auto& row : floor.map)
    {
        visited.emplace_back(row.size(), false);
    }

    std::vector<MapCell> cells = { start };
    visited[start.z][start.x] = true;
    for (size_t i = 0; i < cells.size(); ++i)
    {
        // push_back後の再配置に備えて、現在のマスはコピーで保持する。
        const MapCell current = cells[i];
        AddLandingNeighbors(floor, current, visited, cells);
    }
    return cells;
}

void Stage::AddLandingNeighbors(const FloorData& floor, const MapCell& current,
    std::vector<std::vector<bool>>& visited,
    std::vector<MapCell>& cells)
{
    // 幅優先探索の順序は、元の下・上・右・左を維持する。
    const MapCell directions[] = { {0, 1}, {0, -1}, {1, 0}, {-1, 0} };
    for (const auto& direction : directions)
    {
        const MapCell next = { current.x + direction.x, current.z + direction.z };
        if (!HasTile(floor, next, STAIR_LANDING_NUMBER))
        {
            continue;
        }
        if (visited[next.z][next.x])
        {
            continue;
        }
        visited[next.z][next.x] = true;
        cells.push_back(next);
    }
}

void Stage::RegisterLandings(const FloorData& floor, const std::vector<MapCell>& cells,
    float stairHeight)
{
    for (const auto& cell : cells)
    {
        VECTOR3 position = GetCellCenter(cell.x, cell.z, floor);
        position.y = floor.height + stairHeight;
        stairLandingPositions_.push_back(position);
    }
}

void Stage::RegisterUpperStair(const FloorData& floor, const std::vector<MapCell>& cells,
    float stairHeight, int lowFloorIndex, int upFloorIndex, const bool& Direct)
{
    StairData stair{};
    MapCell upperCell;


    for (const auto& cell : cells)
    {

        if (!FindAdjacentTile(floor, cell, STAIR_UP_NUMBER, directions,
            upperCell))
        {
            continue;
        }
        stair.upDir = VGet(upperCell.x - cell.x, 0, cell.z - upperCell.z);
        stair.reachesUpper = true;
        stair.startPos = VSub(
            GetCellCenter(upperCell.x, upperCell.z, floor),
            VScale(stair.upDir, BOX_SIZE * 0.5f)
        );
        stair.startPos.y = floor.height + stairHeight;
        stair.length = BOX_SIZE;
        stair.height = stairHeight;
        stair.width = BOX_SIZE;
        stair.lowFloorIndex = lowFloorIndex;
        stair.upFloorIndex = upFloorIndex;
        stair.type = StairType::PassLanding;
        stairs.push_back(stair);
        return;
    }

}

// ------------------------------------------------------------
// マップ判定・座標変換
// ------------------------------------------------------------

bool Stage::IsWalkable(const int& x, const int& z, const int& floorIndex, const bool& CanUseStair, const bool& PlayerWalk)const
{
    if (!IsOnMap(x, z, floorIndex))
    {
        return false;
    }
    const auto& floor = floors_[floorIndex];
    int tile = floor.map[z][x];

    if (!CanUseStair)
    {
        if (floorIndex != 0) {
            return tile != WALL &&
                tile != STAIR_START_NUMBER &&
                tile != STAIR_LANDING_NUMBER &&
                tile != STAIR_UP_NUMBER &&
                tile != DOWN_STAIR_LANDING_NUMBER;
        }
        else {
            return tile != WALL &&
                tile != STAIR_START_NUMBER &&
                tile != STAIR_LANDING_NUMBER &&
                tile != STAIR_UP_NUMBER;
        }
    }

    return tile != WALL && tile != STAIR_LANDING_NUMBER && tile != STAIR_UP_NUMBER && tile != DOWN_STAIR_NUMBER;
}


bool Stage::IsOnMap(const int& x, const int& y, const int& floorIndex)const
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return false;
    }
    const auto& map = floors_[floorIndex].map;
    if (y < 0 || y >= static_cast<int>(map.size()))
    {
        return false;
    }
    return x >= 0 && x < static_cast<int>(map[y].size());
}

VECTOR3 Stage::PositionOptimizer(const int& x, const int& z, const FloorData& floor)const
{
    //共通の原点を基準にして、マップの左下を原点とする座標系に変換する
    float worldX = StartX + x * BOX_SIZE;
    //一番大きいマップのz座標を基準にして、マップの上方向を正のz軸とする座標系に変換する
    float worldZ = BOX_SIZE * maxRows - BOX_SIZE * z;
    return VGet(worldX, floor.height, worldZ);
}

VECTOR3 Stage::GetCellCenter(int x, int z, const FloorData& floor)const
{
    VECTOR3 center = PositionOptimizer(x, z, floor);
    center.x += BOX_SIZE * 0.5f;
    center.z += BOX_SIZE * 0.5f;
    return center;
}

void Stage::PosToMap(const VECTOR3& pos, int& x, int& z, const int& floorIndex)const
{
    x = -1;
    z = -1;
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return;
    }
    const auto& floor = floors_[floorIndex];
    if (floor.map.empty() || floor.map[0].empty())
    {
        return;
    }
    x = static_cast<int>(std::floor((pos.x - StartX) / BOX_SIZE));
    z = static_cast<int>(std::ceil(maxRows - pos.z / BOX_SIZE));
}

// ------------------------------------------------------------
// 巡回・経路探索
// ------------------------------------------------------------
std::vector<VECTOR3> Stage::Navigation(const VECTOR3& pos, const int& floorIndex, const bool& CanUseStair, const bool& PlayerGuide)
{
        VECTOR3 PatorolPos = guide_->GetPatorolPoint(pos, floorIndex);
        std::vector<VECTOR3>ReturnRoute = guide_->Navigation(PatorolPos, pos, floorIndex, CanUseStair, PlayerGuide);
        return ReturnRoute;
}
// ------------------------------------------------------------
// ゴール判定・案内更新
// ------------------------------------------------------------
bool Stage::IsGoal(const VECTOR3& pos, const int& floorIndex)
{
    if (currentGoalFloorIndex_ < 0 || floorIndex != currentGoalFloorIndex_)
    {
        return false;
    }

    int x, z;
    PosToMap(pos, x, z, floorIndex);
    if (!IsOnMap(x, z, floorIndex))
    {
        return false;
    }
    int goalX, goalZ;
    PosToMap(currentGoal_, goalX, goalZ, floorIndex);
    if (!IsOnMap(goalX, goalZ, floorIndex))
    {
        return false;
    }
    return x == goalX && z == goalZ;
}

void Stage::UpdateGuide(const VECTOR3& playerPos, const int& floorIndex)
{
    guideRoute_.clear();

    if (currentGoalFloorIndex_ < 0)
    {
        return;
    }

    guideRoute_ = guide_->Navigation(currentGoal_, playerPos, floorIndex, true, true);
}


void Stage::Collision(const VECTOR3& pos, VECTOR3& dir, float& height, const float& radius, int& floorIndex,int &stairIndex)
{
    collision_->Collision(pos, dir, height, radius, floorIndex,stairIndex);
}

