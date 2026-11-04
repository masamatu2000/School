#include "Stage.h"
#include"csvReader.h"
#include<string>
#include"Player.h"
#include"Enemy.h"
#include <cmath>
#include<limits>
#include<cassert>
#include <filesystem>
namespace {
	const std::string STAGE_FILE_PATH = "../Assets/Stage/Stage*.csv";
	const std::string STAGE_DIRECTORY = "Assets/Stage/";
	float BOX_SIZE = 100.0f;
	float BOX_HEIGHT = 20.0f;
	const int WALKABLE = 1;
	const int PLAYER_SPAWNPOS_NUMBER = 2;
	const int ENEMY_SPAWNPOS_NUMBER = 3;
	const int PATROL_POINT_NUMBER = 4;

}
Stage::Stage()
{
	currentGoalFloorIndex_ = -1;
	std::vector<std::filesystem::path> stageFiles;
	mapData_.clear();
	PatorolPoint_.clear();
	openList_.clear();
	goalPoint_.clear();
	CsvReader floorSettings(STAGE_DIRECTORY + "MapFloors.csv");
	std::string fullPath = std::filesystem::absolute(
		STAGE_DIRECTORY + "MapFloors.csv"
	).lexically_normal().string();

	bool exists = std::filesystem::exists(fullPath);
	int lines = floorSettings.GetLines(); // ここの値を確認
	for (int i = 1;i< floorSettings.GetLines();i++)
	{
		std::string mapfile = floorSettings.GetString(i, 0);
		CsvReader cs(STAGE_DIRECTORY+mapfile);
		FloorData tmp;
		tmp.height = floorSettings.GetFloat(i, 1);
		for (int z = 0; z < cs.GetLines(); z++)
		{
			std::vector<int> row;

			for (int x = 0; x < cs.GetColumns(z); x++)
			{
				row.push_back(cs.GetInt(z, x));
			}

			tmp.map.push_back(row);
		}
		for (int z = 0;z < tmp.map.size();z++)
		{
			for (int x = 0;x < tmp.map[z].size();x++)
			{
				
				if (tmp.map[z][x] == PATROL_POINT_NUMBER)
				{
					tmp.patrolPoints.push_back(GetCellCenter(x, z, tmp));
				}
				switch (tmp.map[z][x])
				{
				case static_cast<int>(GoalType::TeacherRoom):
				case static_cast<int>(GoalType::ScienceRoom):
				case static_cast<int>(GoalType::MusicRoom):
				case static_cast<int>(GoalType::Gym):
				{
					tmp.goalPoints.push_back(GetCellCenter(x, z, tmp));
					break;
				}
				default:
					break;
				}
			}
		}
		for (int z = 0;z < tmp.map.size();z++)
		{
			for (int x = 0;x < tmp.map[z].size();x++)
			{
				const int floorIndex = static_cast<int>(floors_.size());
				if (tmp.map[z][x] == PLAYER_SPAWNPOS_NUMBER)
				{
					new Player(GetCellCenter(x, z,tmp),floorIndex);
				}
				else if (tmp.map[z][x] == ENEMY_SPAWNPOS_NUMBER)
				{

					new Enemy(GetCellCenter(x, z,tmp),floorIndex);
				}
			}
		}
		floors_.push_back(tmp);
	}
	//for(int y=0;y<maxlines;y++)
	//{
	//	int maxcolumns = cs->GetColumns(y);
	//	std::vector<int> row;
	//	// 列数を確保
	//	//mapData_[y].resize(maxcolumns);
	//	for (int x = 0;x < maxcolumns;x++)
	//	{
	//		row.push_back(cs->GetInt(y, x));
	//		
	//	}
	//	mapData_.push_back(row);
	//}
	//for (int y = 0; y < mapData_.size(); y++)
	//{
	//	for (int x = 0; x < mapData_[y].size();x++)
	//	{
	//		if (mapData_[y][x] == PATROL_POINT_NUMBER)
	//		{
	//			PatorolPoint_.push_back(PositionOptimizer(x, y));
	//		}
	//		switch (mapData_[y][x])
	//		{
	//		case static_cast<int>(GoalType::TeacherRoom):
	//		case static_cast<int>(GoalType::ScienceRoom):
	//		case static_cast<int>(GoalType::MusicRoom):
	//		case static_cast<int>(GoalType::Gym):
	//		{
	//			goalPoint_.push_back(PositionOptimizer(x, y));
	//			break;
	//		}
	//		default:
	//			break;
	//		}
	//	}

	//}
	//for (int y = 0;y < mapData_.size();y++)
	//{
	//	for (int x = 0;x < mapData_[y].size();x++)
	//	{
	//		if (mapData_[y][x] == PLAYER_SPAWNPOS_NUMBER)
	//		{
	//			new Player(GetCellCenter(x, y));
	//		}
	//		else if (mapData_[y][x] == ENEMY_SPAWNPOS_NUMBER)
	//		{
	//			
	//			new Enemy(GetCellCenter(x, y));
	//		}
	//	}
	//}
	//assert(!goalPoint_.empty() && "Stage has no goal points");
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

void Stage::Update()
{
	
}

void Stage::Draw()
{
	for (const auto& floor : floors_)
	{
		for (int y = 0;y < floor.map.size();y++)
		{
			for (int x = 0;x < floor.map[y].size();x++)
			{
				if (floor.map[y][x] == 0)
				{
					VECTOR3 CubePosA = PositionOptimizer(x, y, floor);
					VECTOR3 CubePosB = { CubePosA.x + BOX_SIZE,CubePosA.y+BOX_HEIGHT,CubePosA.z + BOX_SIZE };
					DrawCube3D(CubePosA, CubePosB, GetColor(255, 255, 255), GetColor(255, 255, 255), TRUE);
				}
				switch (floor.map[y][x])
				{
				case static_cast<int>(GoalType::TeacherRoom):
				case static_cast<int>(GoalType::ScienceRoom):
				case static_cast<int>(GoalType::MusicRoom):
				case static_cast<int>(GoalType::Gym):

					VECTOR3 center = GetCellCenter(x, y, floor);

					// 床の表面より少し上にする
					// center.y が床の中心なら、床上面までの高さも足す
					center.y += 1.0f;

					const float size = BOX_SIZE * 0.3f;

					VECTOR3 tip = VGet(
						center.x, center.y, center.z + size
					);
					VECTOR3 left = VGet(
						center.x - size, center.y, center.z - size
					);
					VECTOR3 right = VGet(
						center.x + size, center.y, center.z - size
					);

					DrawTriangle3D(
						tip, left, right,
						GetColor(255, 220, 0),
						TRUE
					);
					break;
				}
			}

		}
	}
	DrawGuide();
}
/// <summary>
/// そのポジションは歩けるところか検索する関数
/// </summary>
/// <param name="pos"></param>
/// <returns></returns>
bool Stage::IsWalkable(int x,int z,int floorIndex)
{
	if (!IsOnMap(x,z,floorIndex))
	{
		return false;
	}
	const auto& floor = floors_[floorIndex];
	int tile = floor.map[z][x];

	return tile != 0;
}
/// <summary>
/// 巡回するポジションを探索する関数
/// </summary>
/// <param name="pos">自分のポジション</param>
/// <returns></returns>
VECTOR3 Stage::GetPatorolPoint(const VECTOR3& pos,int floorIndex)
{
	if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
	{
		return{};
	}
	const auto& floor = floors_[floorIndex];
	VECTOR3 FindPos = VZero;
	std::vector<float>distances;
	float nearestdis=FLT_MAX;
	VECTOR3 ReturnPos = VZero;
		for (auto Points : floor.patrolPoints)
		{
			//各パトロールポイントの距離を比較
			float distance = powf(Points.x-pos.x,2)+powf(Points.y-pos.y,2)+powf(Points.z-pos.z,2);
			if (nearestdis > distance)
			{
				nearestdis = distance;
				ReturnPos = Points;
			}
		}
		
	return ReturnPos;
}

/// <summary>
/// マップの配列内かをチェックする関数
/// </summary>
/// <param name="x">マップ配列の要素のx</param>
/// <param name="y">マップ配列の要素のz</param>
/// <returns></returns>
bool Stage::IsOnMap(int x, int y,int floorIndex)
{
	if (floorIndex < 0 || floorIndex >= static_cast<int>(floors_.size()))
	{
		return false;
	}
	const auto& floor = floors_[floorIndex];
	if ((y >= 0 && y < floor.map.size()) && (x >= 0 && x < floor.map[y].size())) return true;
	return false;
}
/// <summary>
/// マップから座標を計算する関数
/// </summary>
/// <param name="x">マップ配列の要素のｘ</param>
/// <param name="z">マップ配列の要素のｚ</param>
/// <returns></returns>
VECTOR3 Stage::PositionOptimizer(
	int x, int z, const FloorData& floor)
{
	float mapWidth = floor.map[z].size() * BOX_SIZE;
	float startX = -mapWidth / 2.0f;

	float worldX = startX + x * BOX_SIZE;
	float worldZ = BOX_SIZE * floor.map.size() - BOX_SIZE * z;

	return VGet(worldX, floor.height, worldZ);
}
/// <summary>
/// A*探索をして案内する関数
/// </summary>
/// <param name="Goal"></param>
/// <param name="pos"></param>
/// <returns></returns>
std::vector<VECTOR3> Stage::Navigation(const VECTOR3& Goal, const VECTOR3& pos,int floorIndex)
{
	openList_.clear();
	alreadyNode_.clear();
	if (floorIndex < 0 ||floorIndex >= static_cast<int>(floors_.size()))
	{
		return {};
	}
	const auto& floor = floors_[floorIndex];
	if (floor.map.empty() || floor.map[0].empty())
	{
		return {};
	}
	int x = static_cast<int>(std::floor(
		floor.map[0].size() / 2.0f + pos.x / BOX_SIZE
	));

	int z = static_cast<int>(std::ceil(
		floor.map.size() - pos.z / BOX_SIZE
	));

	int Goalx = static_cast<int>(std::floor(
		floor.map[0].size() / 2.0f + Goal.x / BOX_SIZE
	));

	int Goalz= static_cast<int>(std::ceil(
		floor.map.size() - Goal.z / BOX_SIZE
	));
	bool startWalkable = IsWalkable(x, z,floorIndex);
	bool goalWalkable = IsWalkable(Goalx, Goalz,floorIndex);

	if (!startWalkable || !goalWalkable)
	{
		return {}; 
	}
	SearchNode startNode = { x,z,0,abs(Goalx - x) + abs(Goalz - z),-1,-1 };
	openList_.push_back(startNode);
	SearchNode currentNode;
	bool FoundGoal = false;
	while (!openList_.empty())
	{
		int minimumIndex = 0;
		int minimum = (std::numeric_limits<int>::max)();

		//選ぶ
		for (int i=0;i<openList_.size();i++)
		{
			int score = openList_[i].g + openList_[i].h;
			if (minimum > score)
			{
				minimum = score;
				minimumIndex = i;
			}
		}
		//探索済みのノードを消す
		currentNode = openList_[minimumIndex];
		alreadyNode_.push_back(currentNode);
		openList_.erase(openList_.begin() + minimumIndex);
		//選んだノードがゴールならループを抜ける
		if (currentNode.x == Goalx && currentNode.z == Goalz)
		{
			FoundGoal = true;
			break;
		}
		//選んだノードの上下左右を調べて候補を追加
		TryAddNode(currentNode.x + 1, currentNode.z, currentNode, Goalx, Goalz,floorIndex);
		TryAddNode(currentNode.x - 1, currentNode.z, currentNode, Goalx, Goalz,floorIndex);
		TryAddNode(currentNode.x, currentNode.z + 1, currentNode, Goalx, Goalz,floorIndex);
		TryAddNode(currentNode.x, currentNode.z - 1, currentNode, Goalx, Goalz,floorIndex);
	}
	// 経路の復元より前に追加
	if (!FoundGoal)
	{
		return {};
	}
	std::vector<SearchNode>route;
	SearchNode traceNode = currentNode;
	while (true)
	{
		route.push_back(traceNode);
		if (traceNode.parentX == -1 && traceNode.parentZ == -1)
		{
			break;
		}
		bool foundparent = false;
		for(const auto&node:alreadyNode_)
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
	std::vector<VECTOR3>path;
	for (int i = 0;i < route.size();i++)
	{
		
		path.push_back(GetCellCenter(route[i].x, route[i].z,floor));
	}
	return path;
}
bool Stage::IsGoal(const VECTOR3& pos,const int& floorIndex)
{
	if (currentGoalFloorIndex_ < 0 ||
		floorIndex != currentGoalFloorIndex_)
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
/// <summary>
/// openListにNodeを追加することができるかチェックし、OKだったら追加する関数
/// </summary>
/// <param name="x"></param>
/// <param name="z"></param>
/// <param name="currentNode"></param>
/// <param name="goalX"></param>
/// <param name="goalZ"></param>
void Stage::TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ,int floorIndex)
{
	if (!IsWalkable(x, z,floorIndex))
	{
		return;
	}
	for (auto&node:alreadyNode_)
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
	SearchNode newNode = { x,z,nextG,abs(goalX - x) + abs(goalZ - z),currentNode.x,currentNode.z };
	openList_.push_back(newNode);
}


VECTOR3 Stage::GetCellCenter(
	int x, int z, const FloorData& floor)
{
	VECTOR3 center = PositionOptimizer(x, z, floor);
	center.x += BOX_SIZE * 0.5f;
	center.z += BOX_SIZE * 0.5f;
	return center;
}

void Stage::PosToMap(const VECTOR3& pos, int& x, int& z,const int& floorIndex)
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
	x = static_cast<int>(std::floor(
		floor.map[0].size() / 2.0f + pos.x / BOX_SIZE
	));

	z = static_cast<int>(std::ceil(
		floor.map.size() - pos.z / BOX_SIZE
	));
}
/// <summary>
/// プレイヤーの案内
/// </summary>
/// <param name="playerPos"></param>
/// <param name="goalPos"></param>
void Stage::UpdateGuide(const VECTOR3& playerPos, int floorIndex)
{
	guideRoute_.clear();

	if (currentGoalFloorIndex_ < 0 ||
		floorIndex != currentGoalFloorIndex_)
	{
		return;
	}

	guideRoute_ = Navigation(currentGoal_, playerPos, floorIndex);
}

void Stage::DrawGuide()
{
	const float halfSize = BOX_SIZE * 0.2f;
	for (const auto& point : guideRoute_)
	{
		// 実際の床上面のY座標に合わせる
		const float guideY = point.y+BOX_HEIGHT + 0.5f;
		VECTOR3 minPos = VGet(
			point.x - halfSize,
			guideY,
			point.z - halfSize
		);

		VECTOR3 maxPos = VGet(
			point.x + halfSize,
			guideY + 0.2f,
			point.z + halfSize
		);

		DrawCube3D(
			minPos,
			maxPos,
			GetColor(255, 220, 0),
			GetColor(255, 220, 0),
			TRUE
		);
	}
}