#include "Stage.h"
#include "csvReader.h"
#include "Player.h"
#include "Enemy.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <vector>

namespace
{
    const std::string STAGE_DIRECTORY = "Assets/Stage/";
    float BOX_SIZE = 100.0f;
    float BOX_HEIGHT = 20.0f;
    const int WALL = 0;
    const int WALKABLE = 1;
    const int PLAYER_SPAWNPOS_NUMBER = 2;
    const int ENEMY_SPAWNPOS_NUMBER = 3;
    const int PATROL_POINT_NUMBER = 4;
    const int STAIR_START_NUMBER = 5;
    const int STAIR_LANDING_NUMBER = 6;
    const int STAIR_UP_NUMBER = 7;
    const int stepCount = 10;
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
    // フロア設定から各階のCSVと高さを読み込む。
    CsvReader floorSettings(STAGE_DIRECTORY + "MapFloors.csv");
    for (int i = 1; i < floorSettings.GetLines(); i++)
    {
        std::string mapfile = floorSettings.GetString(i, 0);
        CsvReader cs(STAGE_DIRECTORY + mapfile);
        FloorData tmp;
        tmp.height = floorSettings.GetFloat(i, 1);

        // 先にマップ全体を読み込む。
        for (int z = 0; z < cs.GetLines(); z++)
        {
            std::vector<int> row;

            for (int x = 0; x < cs.GetColumns(z); x++)
            {
                row.push_back(cs.GetInt(z, x));
            }

            tmp.map.push_back(row);
        }

        // ゴール・巡回ポイント・階段の情報を収集する。
        for (int z = 0; z < tmp.map.size(); z++)
        {
            for (int x = 0; x < tmp.map[z].size(); x++)
            {
                switch (tmp.map[z][x])
                {
                case static_cast<int>(GoalType::TeacherRoom):
                case static_cast<int>(GoalType::ScienceRoom):
                case static_cast<int>(GoalType::MusicRoom):
                case static_cast<int>(GoalType::Gym):
                    tmp.goalPoints.push_back(GetCellCenter(x, z, tmp));
                    break;
                case PATROL_POINT_NUMBER:
                    tmp.patrolPoints.push_back(GetCellCenter(x, z, tmp));
                    break;
                }
            }
        }
        // 出現マスにプレイヤーと敵を生成する。
        for (int z = 0; z < tmp.map.size(); z++)
        {
            for (int x = 0; x < tmp.map[z].size(); x++)
            {
                const int floorIndex = static_cast<int>(floors_.size());
                if (tmp.map[z][x] == PLAYER_SPAWNPOS_NUMBER)
                {
                    new Player(GetCellCenter(x, z, tmp), floorIndex);
                }
                else if (tmp.map[z][x] == ENEMY_SPAWNPOS_NUMBER)
                {

                    new Enemy(GetCellCenter(x, z, tmp), floorIndex,false);
                }
            }
        }
        floors_.push_back(tmp);
    }
	
    for (int i = 0;i < floors_.size();i++)
    {
        if (i + 1 < floors_.size())
        {
            CollectStairs(floors_[i], floors_[i + 1],i,i+1);
		}
    }

    std::vector<int> goalFloors;

    for (int i = 0; i < floors_.size(); i++)
    {
        if (!floors_[i].goalPoints.empty())
        {
            goalFloors.push_back(i);
        }
    }

    if (!goalFloors.empty())
    {
        int index = GetRand(static_cast<int>(goalFloors.size()) - 1);
        currentGoalFloorIndex_ = goalFloors[index];
        const auto& goals = floors_[currentGoalFloorIndex_].goalPoints;
        int goalIndex = GetRand(static_cast<int>(goals.size()) - 1);
        currentGoal_ = goals[goalIndex];
    }
}


Stage::~Stage()
{
}

// ------------------------------------------------------------
// 更新・描画
// ------------------------------------------------------------

void Stage::Update()
{
}

void Stage::Draw()
{
    for (const auto& floor : floors_)
    {
        for (int y = 0; y < floor.map.size(); y++)
        {
            for (int x = 0; x < floor.map[y].size(); x++)
            {
                switch (floor.map[y][x])
                {
                case WALL:
                {
                    VECTOR3 CubePosA = PositionOptimizer(x, y, floor);
                    VECTOR3 CubePosB = {
                        CubePosA.x + BOX_SIZE,
                        CubePosA.y + BOX_HEIGHT,
                        CubePosA.z + BOX_SIZE
                    };

                    DrawCube3D(
                        CubePosA, CubePosB,
                        GetColor(255, 255, 255),
                        GetColor(255, 255, 255),
                        TRUE
                    );
                    break;
                }
                case STAIR_LANDING_NUMBER: {
                    VECTOR3 CubePosA = PositionOptimizer(x, y, floor);
                    CubePosA.y += BOX_HEIGHT * 0.5f; // 踊り場は半分の高さにする
                    VECTOR3 CubePosB = {
                        CubePosA.x + BOX_SIZE,
                        CubePosA.y + 0.5f,
                        CubePosA.z + BOX_SIZE
                    };

                    DrawCube3D(
                        CubePosA, CubePosB,
                        GetColor(255, 255, 255),
                        GetColor(255, 255, 255),
                        TRUE
                    );
                    break;
                }
                case static_cast<int>(GoalType::TeacherRoom):
                case static_cast<int>(GoalType::ScienceRoom):
                case static_cast<int>(GoalType::MusicRoom):
                case static_cast<int>(GoalType::Gym):

                    VECTOR3 center = GetCellCenter(x, y, floor);

                    // 床の表面より少し上にする
                    // center.y が床の中心なら、床上面までの高さも足す
                    center.y += 1.0f;

                    const float size = BOX_SIZE * 0.3f;

                    VECTOR3 tip = VGet(center.x, center.y, center.z + size);
                    VECTOR3 left = VGet(center.x - size, center.y, center.z - size);
                    VECTOR3 right = VGet(center.x + size, center.y, center.z - size);

                    DrawTriangle3D(tip, left, right, GetColor(255, 220, 0), TRUE);
                    break;

                }
            }
        }
    }
    DrawStairs();
    DrawStairLanding();
    DrawGuide();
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
            const VECTOR3 sideDir = VGet(
                -stairDir.z,
                0.0f,
                stairDir.x
            );

            for (int i = 0; i < STEP_COUNT; i++)
            {
                // 1段分の水平方向の中心位置
                const float distance = (i + 0.5f) * stepLength;

                const VECTOR3 center = VAdd(
                    stairPos,
                    VScale(stairDir, distance)
                );

                // X・Zそれぞれの方向の半サイズ
                // ±X・±Z方向の階段に対応
                const float halfX =
                    std::fabs(stairDir.x) * stepLength * 0.5f +
                    std::fabs(sideDir.x) * stair.width * 0.5f;

                const float halfZ =
                    std::fabs(stairDir.z) * stepLength * 0.5f +
                    std::fabs(sideDir.z) * stair.width * 0.5f;

                // 奥の段ほど上面が高くなる
                const float topY =
                    stairPos.y + (i + 1) * stepHeight;

                // 箱の底は階段の開始高さにそろえる
                const VECTOR3 minPos = VGet(
                    center.x - halfX,
                    stairPos.y,
                    center.z - halfZ
                );

                const VECTOR3 maxPos = VGet(
                    center.x + halfX,
                    topY,
                    center.z + halfZ
                );

                // 段の境界が見やすいように枠線を付ける
                DrawCube3D(
                    minPos,
                    maxPos,
                    GetColor(180, 180, 190),
                    GetColor(70, 70, 80),
                    TRUE
                );
            }
        }
       
 }

 void Stage::DrawStairLanding()
 {
     const float halfSize = BOX_SIZE * 0.5f;

     for (const auto& pos : stairLandingPositions_)
     {
         VECTOR3 minPos = VGet(
             pos.x - halfSize,
             pos.y - BOX_HEIGHT,
             pos.z - halfSize
         );

         VECTOR3 maxPos = VGet(
             pos.x + halfSize,
             pos.y,
             pos.z + halfSize
         );

         DrawCube3D(
             minPos, maxPos,
             GetColor(180, 180, 190),
             GetColor(70, 70, 80),
             TRUE
         );
     }
 }


void Stage::CollectStairs(const FloorData& lowerFloor, const FloorData& upperFloor,const int&lowFloorIndex,const int&upFloorIndex)
{
    struct MapCell
    {
        int x;
        int z;
    };
    const float stairHeight =
        (upperFloor.height - lowerFloor.height) * 0.5f;
    for(int z=0;z<lowerFloor.map.size();z++)
    {
        for(int x=0;x<lowerFloor.map[z].size();x++)
        {
            std::vector<MapCell> landingCells;

            std::vector<std::vector<bool>> visited;
            visited.resize(lowerFloor.map.size(), std::vector<bool>(lowerFloor.map[0].size(), false));//falseで初期化
            if(lowerFloor.map[z][x]!=STAIR_START_NUMBER)
            {
                continue;
            }
            int landingX = -1;
            int landingZ = -1;
			MapCell landingCell;

            StairData stair{};
            stair.reachesUpper = false;
            StairData UpStair{};
            UpStair.reachesUpper = true;
            if (x-1>=0&&lowerFloor.map[z][x - 1] == STAIR_LANDING_NUMBER)
            {
				stair.upDir = VGet(-1, 0, 0);
                landingX = x - 1;
				landingZ = z;
            }
            else if(x+1<lowerFloor.map[z].size()&&lowerFloor.map[z][x + 1] == STAIR_LANDING_NUMBER)
            {
                stair.upDir = VGet(1, 0, 0);
				landingX = x + 1;
				landingZ = z;
            }
            else if(z-1>=0&&lowerFloor.map[z - 1][x] == STAIR_LANDING_NUMBER)
            {
                stair.upDir = VGet(0, 0, 1);
				landingX = x;
				landingZ = z - 1;
               
            }
            else if(z+1<lowerFloor.map.size()&&lowerFloor.map[z + 1][x] == STAIR_LANDING_NUMBER)
            {
                stair.upDir = VGet(0, 0, -1);
				landingX = x;
				landingZ = z + 1;
            }
            if (stair.upDir.x == 0.0f && stair.upDir.z == 0.0f)
            {
                continue;
            }
            else 
            {
                landingCells.push_back(MapCell{ landingX, landingZ });
                visited[landingZ][landingX] = true;
				stair.startPos = GetCellCenter(x, z, lowerFloor);
                stair.length = BOX_SIZE;
                stair.height = stairHeight;
                stair.width = BOX_SIZE;
                stair.lowFloorIndex = lowFloorIndex;
                stair.upFloorIndex = upFloorIndex;
				stairs.push_back(stair);
            }
            for (int i = 0; i < landingCells.size(); i++)
            {
                const MapCell la = landingCells[i];

                if (la.z + 1 < lowerFloor.map.size() &&
                    lowerFloor.map[la.z + 1][la.x] == STAIR_LANDING_NUMBER &&
                    !visited[la.z + 1][la.x])
                {
                    visited[la.z + 1][la.x] = true;
                    landingCells.push_back(MapCell{ la.x, la.z + 1 });
                }

                if (la.z > 0 &&
                    lowerFloor.map[la.z - 1][la.x] == STAIR_LANDING_NUMBER &&
                    !visited[la.z - 1][la.x])
                {
                    visited[la.z - 1][la.x] = true;
                    landingCells.push_back(MapCell{ la.x, la.z - 1 });
                }

                if (la.x + 1 < lowerFloor.map[la.z].size() &&
                    lowerFloor.map[la.z][la.x + 1] == STAIR_LANDING_NUMBER &&
                    !visited[la.z][la.x + 1])
                {
                    visited[la.z][la.x + 1] = true;
                    landingCells.push_back(MapCell{ la.x + 1, la.z });
                }

                if (la.x > 0 &&
                    lowerFloor.map[la.z][la.x - 1] == STAIR_LANDING_NUMBER &&
                    !visited[la.z][la.x - 1])
                {
                    visited[la.z][la.x - 1] = true;
                    landingCells.push_back(MapCell{ la.x - 1, la.z });
                }
            }
            for (const MapCell& cell : landingCells)
            {
                VECTOR3 pos = GetCellCenter(cell.x, cell.z, lowerFloor);
                pos.y = lowerFloor.height + stairHeight;

                stairLandingPositions_.push_back(pos);
            }
            // 収集した踊り場から7を探す
            for (const MapCell& la : landingCells)
            {
                if (la.z + 1 < lowerFloor.map.size() &&
                    lowerFloor.map[la.z + 1][la.x] == STAIR_UP_NUMBER)
                {
                    UpStair.upDir = VGet(0, 0, -1);

                    UpStair.startPos =
                        GetCellCenter(la.x, la.z, lowerFloor);

                    UpStair.startPos.y = lowerFloor.height + stairHeight;
                    break;
                }
                if (la.z-1 >= 0 &&
                    lowerFloor.map[la.z - 1][la.x] == STAIR_UP_NUMBER)
                {
                    UpStair.upDir = VGet(0, 0, 1);
                    UpStair.startPos =
                        GetCellCenter(la.x, la.z, lowerFloor);
                    UpStair.startPos.y = lowerFloor.height + stairHeight;
                    break;
				}
                if(la.x + 1 < lowerFloor.map[la.z].size() &&
                    lowerFloor.map[la.z][la.x + 1] == STAIR_UP_NUMBER)
                {
                    UpStair.upDir = VGet(1, 0, 0);
                    UpStair.startPos =
                        GetCellCenter(la.x, la.z, lowerFloor);
                    UpStair.startPos.y = lowerFloor.height + stairHeight;
                    break;
                }
                if(la.x - 1 >= 0 &&
                    lowerFloor.map[la.z][la.x - 1] == STAIR_UP_NUMBER)
                {
                    UpStair.upDir = VGet(-1, 0, 0);
                    UpStair.startPos =
                        GetCellCenter(la.x, la.z, lowerFloor);
                    UpStair.startPos.y = lowerFloor.height + stairHeight;
                    break;
                }
            }
            if (UpStair.upDir.x != 0.0f || UpStair.upDir.z != 0.0f)
            {
                UpStair.length = BOX_SIZE;
                UpStair.height = stairHeight;
                UpStair.width = BOX_SIZE;
                UpStair.lowFloorIndex = lowFloorIndex;
                UpStair.upFloorIndex = upFloorIndex;
                stairs.push_back(UpStair);
            }
        }
    }
}

// ------------------------------------------------------------
// マップの判定・座標変換
// ------------------------------------------------------------

bool Stage::IsWalkable(const int &x, const int& z, const int& floorIndex,const bool& CanUseStair)
{
    if (!IsOnMap(x, z, floorIndex))
    {
        return false;
    }
    const auto& floor = floors_[floorIndex];
    int tile = floor.map[z][x];
    if(!CanUseStair)
    {
		return tile != WALL && tile != STAIR_START_NUMBER && tile != STAIR_LANDING_NUMBER && tile != STAIR_UP_NUMBER;
    }
    return tile != WALL;
}

bool Stage::IsOnMap(const int& x, const int& y, const int& floorIndex)
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return false;
    }
    const auto& floor = floors_[floorIndex];
    if ((y >= 0 && y < floor.map.size()) && (x >= 0 && x < floor.map[y].size()))
        return true;
    return false;
}

VECTOR3 Stage::PositionOptimizer(const int& x, const int& z, const FloorData& floor)
{
    float mapWidth = floor.map[z].size() * BOX_SIZE;
    float startX = -mapWidth / 2.0f;

    float worldX = startX + x * BOX_SIZE;
    float worldZ = BOX_SIZE * floor.map.size() - BOX_SIZE * z;

    return VGet(worldX, floor.height, worldZ);
}

VECTOR3 Stage::GetCellCenter(int x, int z, const FloorData& floor)
{
    VECTOR3 center = PositionOptimizer(x, z, floor);
    center.x += BOX_SIZE * 0.5f;
    center.z += BOX_SIZE * 0.5f;
    return center;
}

void Stage::PosToMap(const VECTOR3& pos, int& x, int& z, const int& floorIndex)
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

VECTOR3 Stage::GetPatorolPoint(const VECTOR3& pos,const int& floorIndex)
{
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return {};
    }
    const auto& floor = floors_[floorIndex];
    float nearestdis = (std::numeric_limits<float>::max)();
    VECTOR3 ReturnPos = VZero;
    for (auto Points : floor.patrolPoints)
    {
        // 各パトロールポイントの距離を比較
        float distance =
            powf(Points.x - pos.x, 2) + powf(Points.y - pos.y, 2) + powf(Points.z - pos.z, 2);
        if (nearestdis > distance)
        {
            nearestdis = distance;
            ReturnPos = Points;
        }
    }

    return ReturnPos;
}

std::vector<VECTOR3> Stage::Navigation(const VECTOR3& Goal, const VECTOR3& pos, const int& floorIndex,const bool& CanUseStair)
{
    
    openList_.clear();
    alreadyNode_.clear();
    if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
    {
        return {};
    }
    const auto& floor = floors_[floorIndex];
    const auto& goal= floors_[currentGoalFloorIndex_];
    if (floor.map.empty() || floor.map[0].empty()|| goal.map.empty() || goal.map[0].empty())
    {
        return {};
    }
    int x = static_cast<int>(std::floor(floor.map[0].size() / 2.0f + pos.x / BOX_SIZE));

    int z = static_cast<int>(std::ceil(floor.map.size() - pos.z / BOX_SIZE));

    int Goalx = static_cast<int>(std::floor(goal.map[0].size() / 2.0f + Goal.x / BOX_SIZE));

    int Goalz = static_cast<int>(std::ceil(goal.map.size() - Goal.z / BOX_SIZE));
    bool startWalkable = IsWalkable(x, z, floorIndex, CanUseStair);
    bool goalWalkable = IsWalkable(Goalx, Goalz, currentGoalFloorIndex_, CanUseStair);

    if (!startWalkable || !goalWalkable)
    {
        return {};
    }
    //ラムダ式で一番近い階段を探す関数
    auto NearestStair = [&](const int& x, const int& z) {
        float distance = 0;
        float mindis = FLT_MAX;
        bool IsFind = false;
        for (const auto& stair : stairs)
        {
            distance = powf(stair.startPos.x - pos.x, 2) + powf(stair.startPos.z - pos.z, 2);
            if (floorIndex< currentGoalFloorIndex_ && stair.lowFloorIndex == floorIndex && mindis>distance&&!stair.reachesUpper)
            {
                mindis = distance;

                Goalx = static_cast<int>(std::floor(floors_[floorIndex].map[0].size() / 2.0f + stair.startPos.x / BOX_SIZE));
                Goalz = static_cast<int>(std::ceil(floors_[floorIndex].map.size() - stair.startPos.z / BOX_SIZE));
                IsFind = true;
            }
            else if (floorIndex > currentGoalFloorIndex_ && stair.upFloorIndex == floorIndex&&stair.reachesUpper)
            {
                VECTOR3 entrance = stair.startPos;
                entrance.x += stair.upDir.x * stair.length;
                entrance.z += stair.upDir.z * stair.length;
                entrance.y += stair.height;
                float dx = entrance.x - pos.x;
                float dz = entrance.z - pos.z;
                float entranceDistance = dx * dx + dz * dz;
                if (mindis > entranceDistance)
                {
                    mindis = entranceDistance;
                    Goalx = static_cast<int>(std::floor(floors_[floorIndex].map[0].size() / 2.0f + entrance.x / BOX_SIZE));
                    Goalz = static_cast<int>(std::ceil(floors_[floorIndex].map.size() - entrance.z / BOX_SIZE));
                    IsFind = true;
                }
            }
        }
        return IsFind;
    };

    if (floorIndex != currentGoalFloorIndex_)
    {
        if (!NearestStair(x, z)) {
            return {};
        }
    }
    SearchNode startNode{};
    startNode = { x, z, 0, abs(Goalx - x) + abs(Goalz - z), -1, -1 };
    openList_.push_back(startNode);
    SearchNode currentNode;
    bool FoundGoal = false;
    while (!openList_.empty())
    {
        int minimumIndex = 0;
        int minimum = (std::numeric_limits<int>::max)();

        // 合計コストが最小のノードを選ぶ
        for (int i = 0; i < openList_.size(); i++)
        {
            int score = openList_[i].g + openList_[i].h;
            if (minimum > score)
            {
                minimum = score;
                minimumIndex = i;
            }
        }
        // 候補から取り出し、探索済みに移す
        currentNode = openList_[minimumIndex];
        alreadyNode_.push_back(currentNode);
        openList_.erase(openList_.begin() + minimumIndex);
        // 選んだノードがゴールならループを抜ける
        if (currentNode.x == Goalx && currentNode.z == Goalz)
        {
            FoundGoal = true;
            break;
        }

        // 選んだノードの上下左右を調べて候補を追加
        TryAddNode(currentNode.x + 1, currentNode.z, currentNode, Goalx, Goalz, floorIndex, CanUseStair);
        TryAddNode(currentNode.x - 1, currentNode.z, currentNode, Goalx, Goalz, floorIndex, CanUseStair);
        TryAddNode(currentNode.x, currentNode.z + 1, currentNode, Goalx, Goalz, floorIndex, CanUseStair);
        TryAddNode(currentNode.x, currentNode.z - 1, currentNode, Goalx, Goalz, floorIndex, CanUseStair);
    }
    // ゴールに到達できなければ経路を返さない
    if (!FoundGoal)
    {
        return {};
    }
    std::vector<SearchNode> route;
    SearchNode traceNode = currentNode;
    while (true)
    {
        route.push_back(traceNode);
        if (traceNode.parentX == -1 && traceNode.parentZ == -1)
        {
            break;
        }
        bool foundparent = false;
        for (const auto& node : alreadyNode_)
        {
            if (traceNode.parentX == node.x && traceNode.parentZ == node.z)
            {
                traceNode = node;
                foundparent = true;
                break;
            }
        }
        if (!foundparent)
        {
            return {};
        }
    }
    std::reverse(route.begin(), route.end());
    std::vector<VECTOR3> path;
    for (int i = 0; i < route.size(); i++)
    {

        path.push_back(GetCellCenter(route[i].x, route[i].z, floor));
    }
    return path;
}

void Stage::TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ,
    int floorIndex,const bool& CanUseStair)
{
    if (!IsWalkable(x, z, floorIndex, CanUseStair))
    {
        return;
    }
    for (auto& node : alreadyNode_)
    {
        if (x == node.x && z == node.z)
        {
            return;
        }
    }
    int nextG = currentNode.g + 1;
    for (auto& node : openList_)
    {
        if (x == node.x && z == node.z)
        {
            if (node.g > nextG)
            {
                node.g = nextG;
                node.parentX = currentNode.x;
                node.parentZ = currentNode.z;
            }
            return;
        }
    }
    SearchNode newNode = {
        x, z, nextG, abs(goalX - x) + abs(goalZ - z), currentNode.x, currentNode.z };
    openList_.push_back(newNode);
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

    if (currentGoalFloorIndex_ < 0 )
    {
        return;
    }

    guideRoute_ = Navigation(currentGoal_, playerPos, floorIndex, true);
}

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

bool Stage::IsHitCollider(
   const VECTOR3& pos,
    VECTOR3& dir,
    float& height,
    int& floorIndex)
{
    if (floorIndex < 0 ||
        floorIndex >= static_cast<int>(floors_.size()))
    {
        return false;
    }

    // 指定位置へ移動できるか調べる
    auto canMove = [&](const VECTOR3& checkPos)
    {
         int x, z;
            PosToMap(checkPos, x, z, floorIndex);

            // マップ外への移動も止める
            if (!IsOnMap(x, z, floorIndex))
            {
                return false;
            }

            return floors_[floorIndex].map[z][x] != WALL;
    };
    auto CheckFloorIndex = [&](float& height, const StairData& stair,const bool& crossedUpperExit, const bool& crossedLowerExit)
    {
            int targetFloorIndex;

            if (crossedUpperExit)
            {
                targetFloorIndex = stair.upFloorIndex;
            }
            else if (crossedLowerExit)
            {
                targetFloorIndex = stair.lowFloorIndex;
            }
            else
            {
                return false;
            }
            if (targetFloorIndex < 0 ||
                targetFloorIndex >= static_cast<int>(floors_.size()))
            {
                return false;
            }
            floorIndex = targetFloorIndex;
            height = floors_[targetFloorIndex].height;
            return true;
    };
    // X方向だけ移動して判定
    VECTOR3 nextPos = pos;
    nextPos.x += dir.x;

    if (!canMove(nextPos))
    {
        dir.x = 0.0f;
    }

    // 通れる分のX移動を反映して、Z方向を判定
    nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;

    if (!canMove(nextPos))
    {
        dir.z = 0.0f;
    }

    // 壁すり後の移動先で、床を確認
    nextPos = pos;
    nextPos.x += dir.x;
    nextPos.z += dir.z;

    int x, z;
    PosToMap(nextPos, x, z, floorIndex);

    if (!IsOnMap(x, z, floorIndex))
    {
        return false;
    }

    if (floors_[floorIndex].map[z][x] == WALL)
    {
        return false;
    }
	//階段の上にいる場合は、床の高さを階段の高さにする
    for (const auto& stair : stairs)
    {
		VECTOR3 offset = VSub(nextPos, stair.startPos);
		float dot = VDot(offset, stair.upDir);
        float previousDot =
            VDot(VSub(pos, stair.startPos), stair.upDir);
        // 後半の階段の上端を越えた
        bool crossedUpperExit =
            stair.reachesUpper &&
            previousDot <= stair.length &&
            dot > stair.length;
      
        // 前半の階段の下端を越えた
        bool crossedLowerExit =
            !stair.reachesUpper &&
            previousDot >= 0.0f &&
            dot < 0.0f;
        VECTOR3 previousOffset = VSub(pos, stair.startPos);

        float previousSideX =
            previousOffset.x - stair.upDir.x * previousDot;

        float previousSideZ =
            previousOffset.z - stair.upDir.z * previousDot;

        bool wasInsideStair =
            previousDot >= 0.0f &&
            previousDot <= stair.length &&
            std::fabs(previousSideX) <= stair.width * 0.5f &&
            std::fabs(previousSideZ) <= stair.width * 0.5f;
        if (wasInsideStair&&CheckFloorIndex(height, stair,crossedUpperExit, crossedLowerExit)) {
            return true;
        }
		if (dot >= 0.0f && dot <= stair.length)//内積が0以上で、階段の長さ以下である場合
		{
			// 階段の進行方向に沿った位置が、階段の範囲内にある
			float sideOffsetX = offset.x - stair.upDir.x * dot;
			float sideOffsetZ = offset.z - stair.upDir.z * dot;
			if (std::fabs(sideOffsetX) <= stair.width * 0.5f &&
				std::fabs(sideOffsetZ) <= stair.width * 0.5f)
			{
				// 階段の幅の範囲内にある
				height = stair.startPos.y + (dot / stair.length) * stair.height;
                return true;
			}
		}
    }
	// 踊り場の上にいる場合は、床の高さを踊り場の高さにする
    for (const auto& landing : stairLandingPositions_)
    {
        const float halfSize = BOX_SIZE * 0.5f;

        if (std::fabs(nextPos.x - landing.x) <= halfSize &&
            std::fabs(nextPos.z - landing.z) <= halfSize)
        {
            height = landing.y;
            return true;
        }
    }
    height = floors_[floorIndex].height;
    return true;
}