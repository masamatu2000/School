#include "Stage.h"
#include"csvReader.h"
#include<string>
#include"Player.h"
#include"Enemy.h"
#include <cmath>
#include<limits>
namespace {
	const std::string STAGE_FILE_PATH = "../Assets/Stage/Stage01.csv";
	float BOX_SIZE = 100.0f;
	float BOX_HEIGHT = 20.0f;
	const int WALKABLE = 1;
	const int PLAYER_SPAWNPOS_NUMBER = 2;
	const int ENEMY_SPAWNPOS_NUMBER = 3;
	const int PATROL_POINT_NUMBER = 4;

}
Stage::Stage()
{
	std::string filePath = "Assets/Stage/Stage01.csv";
	CsvReader* cs=new CsvReader(filePath);
	int maxlines = cs->GetLines();
	mapData_.clear();
	PatorolPoint_.clear();
	openList_.clear();
	goalPoint_.clear();
	std::vector<int> row;
	for(int y=0;y<maxlines;y++)
	{
		int maxcolumns = cs->GetColumns(y);
		std::vector<int> row;
		// 列数を確保
		//mapData_[y].resize(maxcolumns);
		for (int x = 0;x < maxcolumns;x++)
		{
			row.push_back(cs->GetInt(y, x));
			
		}
		mapData_.push_back(row);
	}
	for (int y = 0; y < mapData_.size(); y++)
	{
		for (int x = 0; x < mapData_[y].size();x++)
		{
			if (mapData_[y][x] == PATROL_POINT_NUMBER)
			{
				PatorolPoint_.push_back(PositionOptimizer(x, y));
			}
			switch (mapData_[y][x])
			{
			case static_cast<int>(GoalType::TeacherRoom):
			case static_cast<int>(GoalType::ScienceRoom):
			case static_cast<int>(GoalType::MusicRoom):
			case static_cast<int>(GoalType::Gym):
			{
				goalPoint_.push_back(PositionOptimizer(x, y));
				break;
			}
			default:
				break;
			}
		}

	}
	for (int y = 0;y < mapData_.size();y++)
	{
		for (int x = 0;x < mapData_[y].size();x++)
		{
			if (mapData_[y][x] == PLAYER_SPAWNPOS_NUMBER)
			{
				new Player(GetCellCenter(x, y));
			}
			else if (mapData_[y][x] == ENEMY_SPAWNPOS_NUMBER)
			{
				
				new Enemy(GetCellCenter(x, y));
			}
		}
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
	for(int y=0;y<mapData_.size();y++)
	{
		for(int x=0;x<mapData_[y].size();x++)
		{
			if(mapData_[y][x]==0)
			{
				VECTOR3 CubePosA=PositionOptimizer(x, y);
				VECTOR3 CubePosB = { CubePosA.x + BOX_SIZE,BOX_HEIGHT,CubePosA.z + BOX_SIZE };
				DrawCube3D(CubePosA,CubePosB,GetColor(255,255,255),GetColor(255,255,255),TRUE);
			}
			switch (mapData_[y][x])
			{
			case static_cast<int>(GoalType::TeacherRoom):
			case static_cast<int>(GoalType::ScienceRoom):
			case static_cast<int>(GoalType::MusicRoom):
			case static_cast<int>(GoalType::Gym):

				VECTOR3 center = PositionOptimizer(x, y);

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
/// <summary>
/// そのポジションは歩けるところか検索する関数
/// </summary>
/// <param name="pos"></param>
/// <returns></returns>
bool Stage::IsWalkable(int x,int z)
{
	
	if (!IsOnMap(x,z))
	{
		return false;
	}
	int tile = mapData_[z][x];

	return tile == WALKABLE
		|| tile == PLAYER_SPAWNPOS_NUMBER
		|| tile == ENEMY_SPAWNPOS_NUMBER
		|| tile == PATROL_POINT_NUMBER;
}

/// <summary>
/// 巡回するポジションを探索する関数
/// </summary>
/// <param name="pos">自分のポジション</param>
/// <returns></returns>
VECTOR3 Stage::GetPatorolPoint(const VECTOR3& pos)
{
	VECTOR3 FindPos = VZero;
	std::vector<float>distances;
	float nearestdis=FLT_MAX;
	VECTOR3 ReturnPos = VZero;
	
		////与えられた座標から8方向に探索を広げていく
		//if (Stage::IsOnMap(x,z-counter)&&mapData_[z - counter][x]==4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x, z - counter);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x, z + counter) && mapData_[z + counter][x] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x, z + counter);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x+counter, z) && mapData_[z][x+counter] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x+counter, z);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x - counter, z) && mapData_[z][x - counter] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x-counter, z);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x - counter, z-counter) && mapData_[z-counter][x - counter] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x-counter, z - counter);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x + counter, z - counter) && mapData_[z - counter][x + counter] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x+counter, z - counter);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x - counter, z + counter) && mapData_[z + counter][x - counter] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x-counter, z + counter);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		//if (Stage::IsOnMap(x + counter, z + counter) && mapData_[z + counter][x + counter] == 4)
		//{
		//	VECTOR3 ReturnPos = PositionOptimizer(x+counter, z + counter);
		//	Patorolpoint.push_back(ReturnPos);
		//	IsDiscovery = true;
		//}
		for (auto Points : PatorolPoint_)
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
bool Stage::IsOnMap(int x, int y)
{
	if ((y >= 0 && y < mapData_.size()) && (x >= 0 && x < mapData_[y].size())) return true;
	return false;
}
/// <summary>
/// マップから座標を計算する関数
/// </summary>
/// <param name="x">マップ配列の要素のｘ</param>
/// <param name="z">マップ配列の要素のｚ</param>
/// <returns></returns>
VECTOR3 Stage::PositionOptimizer(int x,int z)
{
	float mapWidth = mapData_[z].size() * BOX_SIZE;
	float startX = -mapWidth / 2.0f;
	float worldX = startX + x * BOX_SIZE;
	float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z);
	VECTOR3 ReturnPos= { worldX,0,worldz };
	return ReturnPos;
	
}
/// <summary>
/// A*探索をして案内する関数
/// </summary>
/// <param name="Goal"></param>
/// <param name="pos"></param>
/// <returns></returns>
std::vector<VECTOR3> Stage::Navigation(const VECTOR3& Goal, const VECTOR3& pos)
{
	openList_.clear();
	alreadyNode_.clear();
	if (mapData_.empty() || mapData_[0].empty())
	{
		return {};
	}
	int x = static_cast<int>(std::floor(
		mapData_[0].size() / 2.0f + pos.x / BOX_SIZE
	));

	int z = static_cast<int>(std::ceil(
		mapData_.size() - pos.z / BOX_SIZE
	));

	int Goalx = static_cast<int>(std::floor(
		mapData_[0].size() / 2.0f + Goal.x / BOX_SIZE
	));

	int Goalz= static_cast<int>(std::ceil(
		mapData_.size() - Goal.z / BOX_SIZE
	));
	bool startWalkable = IsWalkable(x, z);
	bool goalWalkable = IsWalkable(Goalx, Goalz);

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
		TryAddNode(currentNode.x + 1, currentNode.z, currentNode, Goalx, Goalz);
		TryAddNode(currentNode.x - 1, currentNode.z, currentNode, Goalx, Goalz);
		TryAddNode(currentNode.x, currentNode.z + 1, currentNode, Goalx, Goalz);
		TryAddNode(currentNode.x, currentNode.z - 1, currentNode, Goalx, Goalz);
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
		path.push_back(GetCellCenter(route[i].x, route[i].z));
	}
	return path;
}
bool Stage::IsGoal(const VECTOR3& pos)
{
	int x = 0, z = 0;
	PosToMap(pos, x, z);
	int GoalX = 0, GoalZ = 0;
	for (auto& goal : goalPoint_)
	{
		PosToMap(goal, GoalX, GoalZ);
		if (x == GoalX && z == GoalZ)
		{
			return true;
		}
	}
	return false;
}
/// <summary>
/// openListにNodeを追加することができるかチェックし、OKだったら追加する関数
/// </summary>
/// <param name="x"></param>
/// <param name="z"></param>
/// <param name="currentNode"></param>
/// <param name="goalX"></param>
/// <param name="goalZ"></param>
void Stage::TryAddNode(int x, int z, const SearchNode& currentNode, int goalX, int goalZ)
{
	if (!IsWalkable(x, z))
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
				return;
			}
		}
	}
	SearchNode newNode = { x,z,nextG,abs(goalX - x) + abs(goalZ - z),currentNode.x,currentNode.z };
	openList_.push_back(newNode);
}

VECTOR3 Stage::GetCellCenter(int x, int z)
{
	VECTOR3 center = PositionOptimizer(x, z);
	center.x += BOX_SIZE * 0.5;
	center.z += BOX_SIZE * 0.5;
	return center;
}

void Stage::PosToMap(const VECTOR3& pos, int& x, int& z)
{
	x = static_cast<int>(std::floor(
		mapData_[0].size() / 2.0f + pos.x / BOX_SIZE
	));

	z = static_cast<int>(std::ceil(
		mapData_.size() - pos.z / BOX_SIZE
	));
}

