#include "Guide.h"
#include"Stage.h"
Guide::Guide(const Stage& stage,const std::vector<FloorData>& floors,const int& currentGoalFloor)
    :floors_(floors),
     currentGoalFloorIndex_(currentGoalFloor),
     stage_(stage)
{
}

Guide::~Guide()
{
}

VECTOR3 Guide::GetPatorolPoint(const VECTOR3& pos, const int& floorIndex)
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

std::vector<VECTOR3> Guide::Navigation(const VECTOR3& Goal, const VECTOR3& pos, const int& floorIndex, const bool& CanUseStair, const bool& usePlayerGuide)
{
    openList_.clear();
    alreadyNode_.clear();
    const int goalFloorIndex =
        usePlayerGuide ? currentGoalFloorIndex_ : floorIndex;

    if (floorIndex < 0 ||
        floorIndex >= static_cast<int>(floors_.size()) ||
        goalFloorIndex < 0 ||
        goalFloorIndex >= static_cast<int>(floors_.size()))
    {
        return {};
    }

    const auto& floor = floors_[floorIndex];
    const auto& goalFloor = floors_[goalFloorIndex];

    if (floor.map.empty() || floor.map[0].empty() ||
        goalFloor.map.empty() || goalFloor.map[0].empty())
    {
        return {};
    }

    int startX, startZ, goalX, goalZ;
     stage_.PosToMap(pos, startX, startZ, floorIndex);

    if (floorIndex != goalFloorIndex)
    {
        // 現在の階にある階段入口を目的地にする
        if (!FindNearestStairTarget(pos, floorIndex, goalX, goalZ))
        {
            return {};
        }
    }
    else
    {
        stage_.PosToMap(Goal, goalX, goalZ, floorIndex);
    }

    // 実際に探索するのは、出発点も目的地も現在の階
    if (!stage_.IsWalkable(startX, startZ, floorIndex, CanUseStair) ||
        !stage_.IsWalkable(goalX, goalZ, floorIndex, CanUseStair))
    {
        return {};
    }

    const SearchNode startNode = { startX, startZ, 0, abs(goalX - startX) + abs(goalZ - startZ),
                                  -1,     -1 };
    openList_.push_back(startNode);
    while (!openList_.empty())
    {
        const int index = FindLowestCostNodeIndex();
        const SearchNode current = openList_[index];
        alreadyNode_.push_back(current);
        openList_.erase(openList_.begin() + index);
        if (current.x == goalX && current.z == goalZ)
        {
            return BuildPath(current, floorIndex);
        }

        TryAddNode(current.x + 1, current.z, current, goalX, goalZ, floorIndex, CanUseStair);
        TryAddNode(current.x - 1, current.z, current, goalX, goalZ, floorIndex, CanUseStair);
        TryAddNode(current.x, current.z + 1, current, goalX, goalZ, floorIndex, CanUseStair);
        TryAddNode(current.x, current.z - 1, current, goalX, goalZ, floorIndex, CanUseStair);
    }
    return {};
}

bool Guide::FindNearestStairTarget(const VECTOR3& pos, int floorIndex, int& goalX, int& goalZ)
{
    float nearestDistance = (std::numeric_limits<float>::max)();
    bool found = false;
    for (const auto& stair : stage_.GetStairs())
    {
        VECTOR3 entrance;
        if (!GetStairEntrance(stair, floorIndex, entrance))
        {
            continue;
        }
        const float dx = entrance.x - pos.x;
        const float dz = entrance.z - pos.z;
        const float distance = dx * dx + dz * dz;
        if (!(nearestDistance > distance))
        {
            continue;
        }
        nearestDistance = distance;
        stage_.PosToMap(entrance, goalX, goalZ, floorIndex);
        found = true;
    }
    return found;
}

bool Guide::GetStairEntrance(const StairData& stair, int floorIndex, VECTOR3& entrance)
{
    switch (stair.type)
    {
        case StairType::Direct:
            if (stair.lowFloorIndex == floorIndex && !stair.reachesUpper)
            {
                entrance = stair.startPos;
                return true;
            }
            if(stair.upFloorIndex == floorIndex && stair.reachesUpper)
            {
                entrance = stair.startPos;
                entrance.x += stair.upDir.x * stair.length;
                entrance.z += stair.upDir.z * stair.length;
                entrance.y += stair.height;
                return true;
            }
            break;
        case StairType::PassLanding:
            if (stair.lowFloorIndex == floorIndex && !stair.reachesUpper)
            {
                entrance = stair.startPos;
                return true;
            }
            if (stair.upFloorIndex == floorIndex && stair.reachesUpper)
            {
                entrance = stair.startPos;
                entrance.x += stair.upDir.x * stair.length;
                entrance.z += stair.upDir.z * stair.length;
                entrance.y += stair.height;
                return true;
			}
    }
    return false;
}


void Guide::TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ, int floorIndex, const bool& CanUseStair)
{
    if (!stage_.IsWalkable(x, z, floorIndex, CanUseStair))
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
        if (x != node.x || z != node.z)
        {
            continue;
        }
        if (node.g > nextG)
        {
            node.g = nextG;
            node.parentX = currentNode.x;
            node.parentZ = currentNode.z;
        }
        return;
    }
    SearchNode newNode = {
        x, z, nextG, abs(goalX - x) + abs(goalZ - z), currentNode.x, currentNode.z };
    openList_.push_back(newNode);
}

int Guide::FindLowestCostNodeIndex()
{
    int minimumIndex = 0;
    int minimumScore = (std::numeric_limits<int>::max)();
    for (int i = 0; i < static_cast<int>(openList_.size()); ++i)
    {
        const int score = openList_[i].g + openList_[i].h;
        if (score >= minimumScore)
        {
            continue;
        }
        minimumScore = score;
        minimumIndex = i;
    }
    return minimumIndex;
}

bool Guide::FindParentNode(const SearchNode& child, SearchNode& parent)
{
    for (const auto& node : alreadyNode_)
    {
        if (node.x != child.parentX || node.z != child.parentZ)
        {
            continue;
        }
        parent = node;
        return true;
    }
    return false;
}

std::vector<VECTOR3> Guide::BuildPath(const SearchNode& goalNode, int floorIndex)
{
    std::vector<SearchNode> route;
    SearchNode current = goalNode;
    while (true)
    {
        route.push_back(current);
        if (current.parentX == -1 && current.parentZ == -1)
        {
            break;
        }
        SearchNode parent;
        if (!FindParentNode(current, parent))
        {
            return {};
        }
        current = parent;
    }

    std::reverse(route.begin(), route.end());
    std::vector<VECTOR3> path;
    for (const auto& node : route)
    {
        path.push_back(stage_.GetCellCenter(node.x, node.z, floors_[floorIndex]));
    }
    return path;
}

