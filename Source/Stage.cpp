#include "Stage.h"
#include "csvReader.h"
#include "Player.h"
#include "Enemy.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <vector>
#include<cassert>
namespace
{
    const std::string STAGE_DIRECTORY = "Assets/Stage/";
  const  float BOX_SIZE = 100.0f;
   const float BOX_HEIGHT = 30.0f;
    const int WALL = 0;
    const int CAN_WALKABLE = 1;
    const int PLAYER_SPAWNPOS_NUMBER = 2;
    const int ENEMY_SPAWNPOS_NUMBER = 3;
    const int PATROL_POINT_NUMBER = 4;
    const int STAIR_START_NUMBER = 5;
    const int STAIR_LANDING_NUMBER = 6;
    const int STAIR_UP_NUMBER = 7;
    const int DOWN_STAIR_LANDING_NUMBER = 8;
} // namespace

// ------------------------------------------------------------
// 生成・初期化
// ------------------------------------------------------------

Stage::Stage()
{
    currentGoalFloorIndex_ = -1;
    mapData_.clear();
    PatorolPoint_.clear();
    openList_.clear();
    goalPoint_.clear();
    stairs.clear();

    LoadFloors();
    CollectAllStairs();
    SelectRandomGoal();
    guide_ = new Guide(*this,floors_,currentGoalFloorIndex_);
}

Stage::~Stage()
{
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
        CollectFloorPoints(floor);
        SpawnFloorObjects(floor, static_cast<int>(floors_.size()));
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
    for (const auto& floor : floors_)
    {
        DrawFloor(floor);
    }
    DrawStairs();
    DrawStairLanding();
    DrawGuide();
}

void Stage::DrawFloor(const FloorData& floor)
{
    for (int z = 0; z < static_cast<int>(floor.map.size()); ++z)
    {
        for (int x = 0; x < static_cast<int>(floor.map[z].size()); ++x)
        {
            DrawCell(floor, x, z);
        }
    }
}

void Stage::DrawCell(const FloorData& floor, int x, int z)
{
    const int tile = floor.map[z][x];
    switch (tile)
    {
    case WALL:
        DrawCellBlock(floor, x, z, false, false);
        break;
    case STAIR_LANDING_NUMBER:
        DrawCellBlock(floor, x, z, false,true);
        break;
    case CAN_WALKABLE:
    case PLAYER_SPAWNPOS_NUMBER:
    case ENEMY_SPAWNPOS_NUMBER:
    case PATROL_POINT_NUMBER:
        DrawCellBlock(floor, x, z, true);
        break;
    case static_cast<int>(GoalType::TeacherRoom):
    case static_cast<int>(GoalType::ScienceRoom):
    case static_cast<int>(GoalType::MusicRoom):
    case static_cast<int>(GoalType::Gym):
        DrawGoalMarker(GetCellCenter(x, z, floor));
        break;
    }
}

void Stage::DrawCellBlock(const FloorData& floor, int x, int z, bool isFloor,bool isLanding)
{
    VECTOR3 minPos = PositionOptimizer(x, z, floor);
    float boxHeight =BOX_HEIGHT;
    unsigned int Color = GetColor(255, 255, 255);
    if (isLanding)
    {
        minPos.y += BOX_HEIGHT * 0.5f;
        Color = GetColor(255, 255, 255);
    }
    else if (isFloor)
    {
        minPos.y -= BOX_HEIGHT * 0.5;
        boxHeight = BOX_HEIGHT * 0.5;
        Color=GetColor(255, 255, 0);
    }
    const VECTOR3 maxPos = { minPos.x + BOX_SIZE, minPos.y +boxHeight, minPos.z + BOX_SIZE };
    DrawCube3D(minPos, maxPos, Color, Color, TRUE);
}


void Stage::DrawGoalMarker(VECTOR3 center)
{
    center.y += 1.0f;
    const float size = BOX_SIZE * 0.3f;
    const VECTOR3 tip = VGet(center.x, center.y, center.z + size);
    const VECTOR3 left = VGet(center.x - size, center.y, center.z - size);
    const VECTOR3 right = VGet(center.x + size, center.y, center.z - size);
    DrawTriangle3D(tip, left, right, GetColor(255, 220, 0), TRUE);
}

void Stage::DrawGuide()
{
    const float halfSize = BOX_SIZE * 0.2f;
    for (const auto& point : guideRoute_)
    {
        // 案内表示を床上面より少し上に配置する
        const float guideY = point.y + BOX_HEIGHT;
        VECTOR3 minPos = VGet(point.x - halfSize, guideY, point.z - halfSize);

        VECTOR3 maxPos = VGet(point.x + halfSize, guideY + 0.2f, point.z + halfSize);

        DrawCube3D(minPos, maxPos, GetColor(255, 220, 0), GetColor(255, 220, 0), TRUE);
    }
}

void Stage::DrawStairs()
{
    const int STEP_COUNT = 10;

    for (const auto& stair : stairs)
    {
        const VECTOR3 stairPos = stair.startPos;
        const VECTOR3 stairDir = stair.upDir;

        const float stepLength = stair.length / STEP_COUNT;
        const float stepHeight = stair.height / STEP_COUNT;

        // 階段の進行方向に対して横向きのベクトル
        const VECTOR3 sideDir = VGet(-stairDir.z, 0.0f, stairDir.x);

        for (int i = 0; i < STEP_COUNT; i++)
        {
            // 1段分の水平方向の中心位置
            const float distance = (i + 0.5f) * stepLength;

            const VECTOR3 center = VAdd(stairPos, VScale(stairDir, distance));

            // X・Zそれぞれの方向の半サイズ
            // ±X・±Z方向の階段に対応
            const float halfX = std::fabs(stairDir.x) * stepLength * 0.5f +
                std::fabs(sideDir.x) * stair.width * 0.5f;

            const float halfZ = std::fabs(stairDir.z) * stepLength * 0.5f +
                std::fabs(sideDir.z) * stair.width * 0.5f;

            // 奥の段ほど上面が高くなる
            const float topY = stairPos.y + (i + 1) * stepHeight;

            // 箱の底は階段の開始高さにそろえる
            const VECTOR3 minPos = VGet(center.x - halfX, stairPos.y, center.z - halfZ);

            const VECTOR3 maxPos = VGet(center.x + halfX, topY, center.z + halfZ);

            // 段の境界が見やすいように枠線を付ける
            DrawCube3D(minPos, maxPos, GetColor(180, 180, 190), GetColor(70, 70, 80), TRUE);
        }
    }
}

void Stage::DrawStairLanding()
{
    const float halfSize = BOX_SIZE * 0.5f;

    for (const auto& pos : stairLandingPositions_)
    {
        VECTOR3 minPos = VGet(pos.x - halfSize, pos.y - BOX_HEIGHT, pos.z - halfSize);

        VECTOR3 maxPos = VGet(pos.x + halfSize, pos.y, pos.z + halfSize);

        DrawCube3D(minPos, maxPos, GetColor(180, 180, 190), GetColor(70, 70, 80), TRUE);
    }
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

bool Stage::HasTile(const FloorData& floor, const MapCell& cell, int tile)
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
    const std::vector<MapCell>& directions, MapCell& result)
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

void Stage::CollectStairAt(const FloorData& floor, const MapCell& start, float stairHeight,
    int lowFloorIndex, int upFloorIndex)
{
    if (!HasTile(floor, start, STAIR_START_NUMBER))
    {
        return;
    }

    // 従来と同じ探索順（左・右・上・下）で最初の踊り場を選ぶ。
    MapCell landing;
    if (!FindAdjacentTile(floor, start, STAIR_LANDING_NUMBER, { {-1, 0}, {1, 0}, {0, -1}, {0, 1} },
        landing))
    {
        return;
    }

    StairData stair{};
    stair.reachesUpper = false;
    stair.startPos = GetCellCenter(start.x, start.z, floor);
    stair.upDir = VGet(landing.x - start.x, 0, start.z - landing.z);
    stair.length = BOX_SIZE;
    stair.height = stairHeight;
    stair.width = BOX_SIZE;
    stair.lowFloorIndex = lowFloorIndex;
    stair.upFloorIndex = upFloorIndex;
    stairs.push_back(stair);

    const auto landingCells = CollectLandingCells(floor, landing);
    RegisterLandings(floor, landingCells, stairHeight);
    RegisterUpperStair(floor, landingCells, stairHeight, lowFloorIndex, upFloorIndex);
}

std::vector<Stage::MapCell> Stage::CollectLandingCells(const FloorData& floor, const MapCell& start)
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
    float stairHeight, int lowFloorIndex, int upFloorIndex)
{
    for (const auto& cell : cells)
    {
        MapCell upperCell;
        if (!FindAdjacentTile(floor, cell, STAIR_UP_NUMBER, { {0, 1}, {0, -1}, {1, 0}, {-1, 0} },
            upperCell))
        {
            continue;
        }

        StairData stair{};
        stair.reachesUpper = true;
        stair.startPos = GetCellCenter(cell.x, cell.z, floor);
        stair.startPos.y = floor.height + stairHeight;
        stair.upDir = VGet(upperCell.x - cell.x, 0, cell.z - upperCell.z);
        stair.length = BOX_SIZE;
        stair.height = stairHeight;
        stair.width = BOX_SIZE;
        stair.lowFloorIndex = lowFloorIndex;
        stair.upFloorIndex = upFloorIndex;
        stairs.push_back(stair);
        return;
    }
}

// ------------------------------------------------------------
// マップ判定・座標変換
// ------------------------------------------------------------

bool Stage::IsWalkable(const int& x, const int& z, const int& floorIndex, const bool& CanUseStair)const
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
    return tile != WALL;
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
    float mapWidth = floor.map[z].size() * BOX_SIZE;
    float startX = -mapWidth / 2.0f;

    float worldX = startX + x * BOX_SIZE;
    float worldZ = BOX_SIZE * floor.map.size() - BOX_SIZE * z;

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
    x = static_cast<int>(std::floor(floor.map[0].size() / 2.0f + pos.x / BOX_SIZE));

    z = static_cast<int>(std::ceil(floor.map.size() - pos.z / BOX_SIZE));
}

// ------------------------------------------------------------
// 巡回・経路探索
// ------------------------------------------------------------

//VECTOR3 Stage::GetPatorolPoint(const VECTOR3& pos, const int& floorIndex)
//{
//    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
//    {
//        return {};
//    }
//    const auto& floor = floors_[floorIndex];
//    float nearestdis = (std::numeric_limits<float>::max)();
//    VECTOR3 ReturnPos = VZero;
//    for (auto Points : floor.patrolPoints)
//    {
//        // 各パトロールポイントの距離を比較
//        float distance =
//            powf(Points.x - pos.x, 2) + powf(Points.y - pos.y, 2) + powf(Points.z - pos.z, 2);
//        if (nearestdis > distance)
//        {
//            nearestdis = distance;
//            ReturnPos = Points;
//        }
//    }
//
//    return ReturnPos;
//}

//std::vector<VECTOR3> Stage::Navigation(const VECTOR3& Goal, const VECTOR3& pos,
//    const int& floorIndex, const bool& CanUseStair,const bool&usePlayerGuide)
//{
//    openList_.clear();
//    alreadyNode_.clear();
//    const int goalFloorIndex =
//        usePlayerGuide ? currentGoalFloorIndex_ : floorIndex;
//
//    if (floorIndex < 0 ||
//        floorIndex >= static_cast<int>(floors_.size()) ||
//        goalFloorIndex < 0 ||
//        goalFloorIndex >= static_cast<int>(floors_.size()))
//    {
//        return {};
//    }
//
//    const auto& floor = floors_[floorIndex];
//    const auto& goalFloor = floors_[goalFloorIndex];
//
//    if (floor.map.empty() || floor.map[0].empty() ||
//        goalFloor.map.empty() || goalFloor.map[0].empty())
//    {
//        return {};
//    }
//
//    int startX, startZ, goalX, goalZ;
//    PosToMap(pos, startX, startZ, floorIndex);
//
//    if (floorIndex != goalFloorIndex)
//    {
//        // 現在の階にある階段入口を目的地にする
//        if (!FindNearestStairTarget(pos, floorIndex, goalX, goalZ))
//        {
//            return {};
//        }
//    }
//    else
//    {
//        PosToMap(Goal, goalX, goalZ, floorIndex);
//    }
//
//    // 実際に探索するのは、出発点も目的地も現在の階
//    if (!IsWalkable(startX, startZ, floorIndex, CanUseStair) ||
//        !IsWalkable(goalX, goalZ, floorIndex, CanUseStair))
//    {
//        return {};
//    }
//
//    const SearchNode startNode = { startX, startZ, 0, abs(goalX - startX) + abs(goalZ - startZ),
//                                  -1,     -1 };
//    openList_.push_back(startNode);
//    while (!openList_.empty())
//    {
//        const int index = FindLowestCostNodeIndex();
//        const SearchNode current = openList_[index];
//        alreadyNode_.push_back(current);
//        openList_.erase(openList_.begin() + index);
//        if (current.x == goalX && current.z == goalZ)
//        {
//            return BuildPath(current, floorIndex);
//        }
//
//        TryAddNode(current.x + 1, current.z, current, goalX, goalZ, floorIndex, CanUseStair);
//        TryAddNode(current.x - 1, current.z, current, goalX, goalZ, floorIndex, CanUseStair);
//        TryAddNode(current.x, current.z + 1, current, goalX, goalZ, floorIndex, CanUseStair);
//        TryAddNode(current.x, current.z - 1, current, goalX, goalZ, floorIndex, CanUseStair);
//    }
//    return {};
//}

//bool Stage::FindNearestStairTarget(const VECTOR3& pos, int floorIndex, int& goalX, int& goalZ)
//{
//    float nearestDistance = (std::numeric_limits<float>::max)();
//    bool found = false;
//    for (const auto& stair : stairs)
//    {
//        VECTOR3 entrance;
//        if (!GetStairEntrance(stair, floorIndex, entrance))
//        {
//            continue;
//        }
//        const float dx = entrance.x - pos.x;
//        const float dz = entrance.z - pos.z;
//        const float distance =
//            floorIndex < currentGoalFloorIndex_ ? powf(dx, 2) + powf(dz, 2) : dx * dx + dz * dz;
//        if (!(nearestDistance > distance))
//        {
//            continue;
//        }
//        nearestDistance = distance;
//        PosToMap(entrance, goalX, goalZ, floorIndex);
//        found = true;
//    }
//    return found;
//}

//bool Stage::GetStairEntrance(const StairData& stair, int floorIndex, VECTOR3& entrance)
//{
//    if (floorIndex < currentGoalFloorIndex_ && stair.lowFloorIndex == floorIndex &&
//        !stair.reachesUpper)
//    {
//        entrance = stair.startPos;
//        return true;
//    }
//    if (floorIndex <= currentGoalFloorIndex_ || stair.upFloorIndex != floorIndex ||
//        !stair.reachesUpper)
//    {
//        return false;
//    }
//
//    // 下りでは、後半の階段の上端を入口にする。
//    entrance = stair.startPos;
//    entrance.x += stair.upDir.x * stair.length;
//    entrance.z += stair.upDir.z * stair.length;
//    entrance.y += stair.height;
//    return true;
//}

//int Stage::FindLowestCostNodeIndex()
//{
//    int minimumIndex = 0;
//    int minimumScore = (std::numeric_limits<int>::max)();
//    for (int i = 0; i < static_cast<int>(openList_.size()); ++i)
//    {
//        const int score = openList_[i].g + openList_[i].h;
//        if (score >= minimumScore)
//        {
//            continue;
//        }
//        minimumScore = score;
//        minimumIndex = i;
//    }
//    return minimumIndex;
//}

//bool Stage::FindParentNode(const SearchNode& child, SearchNode& parent)
//{
//    for (const auto& node : alreadyNode_)
//    {
//        if (node.x != child.parentX || node.z != child.parentZ)
//        {
//            continue;
//        }
//        parent = node;
//        return true;
//    }
//    return false;
//}

//std::vector<VECTOR3> Stage::BuildPath(const SearchNode& goalNode, int floorIndex)
//{
//    std::vector<SearchNode> route;
//    SearchNode current = goalNode;
//    while (true)
//    {
//        route.push_back(current);
//        if (current.parentX == -1 && current.parentZ == -1)
//        {
//            break;
//        }
//        SearchNode parent;
//        if (!FindParentNode(current, parent))
//        {
//            return {};
//        }
//        current = parent;
//    }
//
//    std::reverse(route.begin(), route.end());
//    std::vector<VECTOR3> path;
//    for (const auto& node : route)
//    {
//        path.push_back(GetCellCenter(node.x, node.z, floors_[floorIndex]));
//    }
//    return path;
//}

//void Stage::TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ,
//    int floorIndex, const bool& CanUseStair)
//{
//    if (!IsWalkable(x, z, floorIndex, CanUseStair))
//    {
//        return;
//    }
//    for (auto& node : alreadyNode_)
//    {
//        if (x == node.x && z == node.z)
//        {
//            return;
//        }
//    }
//    int nextG = currentNode.g + 1;
//    for (auto& node : openList_)
//    {
//        if (x != node.x || z != node.z)
//        {
//            continue;
//        }
//        if (node.g > nextG)
//        {
//            node.g = nextG;
//            node.parentX = currentNode.x;
//            node.parentZ = currentNode.z;
//        }
//        return;
//    }
//    SearchNode newNode = {
//        x, z, nextG, abs(goalX - x) + abs(goalZ - z), currentNode.x, currentNode.z };
//    openList_.push_back(newNode);
//}

// ------------------------------------------------------------
// ゴール判定・案内更新
// ------------------------------------------------------------

std::vector<VECTOR3> Stage::Navigation(const VECTOR3& pos,const int&floorIndex,const bool&CanUseStair, const bool& PlayerGuide)
{
    VECTOR3 PatorolPos=guide_->GetPatorolPoint(pos,floorIndex);
    std::vector<VECTOR3>ReturnRoute = guide_->Navigation(PatorolPos,pos,floorIndex,CanUseStair,PlayerGuide);
    return ReturnRoute;
}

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

    guideRoute_ = guide_->Navigation(currentGoal_, playerPos, floorIndex, true,true);
}

// ------------------------------------------------------------
// 移動・階段・床の当たり判定
// ------------------------------------------------------------

int Stage::CheckFloorIndex(const VECTOR3& pos, int& floorIndex)
{
    for (int i = 0; i < static_cast<int>(floors_.size()); ++i)
    {
        if (pos.y >= floors_[i].height && pos.y < floors_[i].height)
        {
            return floorIndex = i;
        }
    }
    return floorIndex;
}

bool Stage::IsHitCollider(const VECTOR3& pos, VECTOR3& dir, float& height, int& floorIndex)
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return false;
    }
    static bool EnterdDownStair = false;
    ApplyWallSliding(pos, dir, floorIndex);
    VECTOR3 nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;
    if (!CanMoveTo(pos,nextPos, floorIndex))
    {
        return false;
    }

    // 元の処理と同じく、階段ごとに「端を越えた判定 → 階段上の判定」を行う。
    for (const auto& stair : stairs)
    {
        if (TryChangeFloorOnStair(pos, nextPos, stair, height, floorIndex))
        {
            return true;
        }
        if (!CanMoveTo(pos, nextPos, floorIndex, EnterdDownStair)) {
            return false;
        }
        if (TryGetStairHeight(nextPos, stair, height))
        {
            return true;
        }
    }
    if (TryGetLandingHeight(nextPos, height))
    {
        return true;
    }

    height = floors_[floorIndex].height;
    return true;
}

bool Stage::CanMoveTo(const VECTOR3& pos, const VECTOR3& nextPos, int& floorIndex,const bool&EnterDown)
{
    int prex, prez;
    PosToMap(pos, prex, prez, floorIndex);
	int nextx, nextz;
	PosToMap(nextPos, nextx, nextz, floorIndex);
    if (!IsOnMap(prex, prez, floorIndex)||!IsOnMap(nextx, nextz, floorIndex))
    {
        return false;
    }
    int pretile = floors_[floorIndex].map[prez][prex];
    int nexttile = floors_[floorIndex].map[nextz][nextx];
    //二階から降りるとき
    if (pretile==STAIR_START_NUMBER&&nexttile==DOWN_STAIR_LANDING_NUMBER)
    {
        int checkfloorIndex = floorIndex - 1;
        pretile = floors_[checkfloorIndex].map[prez][prex];
        nexttile = floors_[checkfloorIndex].map[nextz][nextx];
        if (pretile == STAIR_UP_NUMBER && nexttile == STAIR_LANDING_NUMBER) {
            floorIndex--;
            return true;
        }
    }
    //上の廊下から下の階段の踊り場に直でいけないようにする
    if(pretile == CAN_WALKABLE && nexttile == DOWN_STAIR_LANDING_NUMBER)
    {
        return false;
    }
   //踊り場から下の階の廊下に直でいけないようにする
    if (pretile == STAIR_LANDING_NUMBER && nexttile == CAN_WALKABLE) {
        return false;
    }
    return pretile != WALL && nexttile != WALL;
}

void Stage::ApplyWallSliding(const VECTOR3& pos, VECTOR3& dir, int floorIndex)
{
    VECTOR3 nextPos = pos;
    nextPos.x += dir.x;
    if (!CanMoveTo(pos,nextPos, floorIndex))
    {
        dir.x = 0.0f;
    }

    // 通れる分のX移動を反映してから、Z方向を調べる。
    nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;
    if (!CanMoveTo(pos,nextPos, floorIndex))
    {
        dir.z = 0.0f;
    }
}

bool Stage::IsInsideStair(const VECTOR3& pos, const StairData& stair)
{
    const VECTOR3 offset = VSub(pos, stair.startPos);
    const float distance = VDot(offset, stair.upDir);
    const float sideX = offset.x - stair.upDir.x * distance;
    const float sideZ = offset.z - stair.upDir.z * distance;
    return distance >= 0.0f && distance <= stair.length && std::fabs(sideX) <= stair.width * 0.5f &&
        std::fabs(sideZ) <= stair.width * 0.5f;
}

bool Stage::TryChangeFloorOnStair(const VECTOR3& pos, const VECTOR3& nextPos,
    const StairData& stair, float& height, int& floorIndex)
{
    const float previousDistance = VDot(VSub(pos, stair.startPos), stair.upDir);
    const float nextDistance = VDot(VSub(nextPos, stair.startPos), stair.upDir);
    if (!IsInsideStair(pos, stair))
    {
        return false;
    }
    const bool crossedUpperExit =
        stair.reachesUpper && previousDistance <= stair.length && nextDistance > stair.length;
    const bool crossedLowerExit =
        !stair.reachesUpper && previousDistance >= 0.0f && nextDistance < 0.0f;
  

    if (!crossedUpperExit && !crossedLowerExit)
    {
        return false;
    }
    const int targetFloorIndex = crossedUpperExit ? stair.upFloorIndex : stair.lowFloorIndex;
    if (targetFloorIndex < 0 || targetFloorIndex >= static_cast<int>(floors_.size()))
    {
        return false;
    }
    floorIndex = targetFloorIndex;
    height = floors_[targetFloorIndex].height;
    return true;
}

bool Stage::TryGetStairHeight(const VECTOR3& pos, const StairData& stair, float& height)
{
    if (!IsInsideStair(pos, stair))
    {
        return false;
    }
    const float distance = VDot(VSub(pos, stair.startPos), stair.upDir);
    height = stair.startPos.y + (distance / stair.length) * stair.height;
    return true;
}

bool Stage::TryGetLandingHeight(const VECTOR3& pos, float& height)
{
    const float halfSize = BOX_SIZE * 0.5f;
    for (const auto& landing : stairLandingPositions_)
    {
        if (!(std::fabs(pos.x - landing.x) <= halfSize && std::fabs(pos.z - landing.z) <= halfSize))
        {
            continue;
        }
  
        height = landing.y;
        return true;
    }
    return false;
}
