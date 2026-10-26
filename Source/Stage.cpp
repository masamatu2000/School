#include "Stage.h"
#include"csvReader.h"
#include<string>
#include"Player.h"
#include"Enemy.h"
#include <cmath>
namespace {
	const std::string STAGE_FILE_PATH = "../Assets/Stage/Stage01.csv";
	float BOX_SIZE = 100.0f;
	float BOX_HEIGHT = 20.0f;
	const int PLAYER_SPAWNPOS_NUMBER = 2;
	const int ENEMY_SPAWNPOS_NUMBER = 3;
	const int PATROL_POINT_NUMBER = 4;
	const int WALKABLE = 1;
}
Stage::Stage()
{
	std::string filePath = "Assets/Stage/Stage01.csv";
	CsvReader* cs=new CsvReader(filePath);
	int maxlines = cs->GetLines();
	mapData_.clear();
	PatorolPoint_.clear();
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
	for (int y = 0;y < mapData_.size();y++)
	{
		for (int x = 0;x < mapData_[y].size();x++)
		{
			if (mapData_[y][x] == PLAYER_SPAWNPOS_NUMBER)
			{
				new Player(PositionOptimizer(x, y));
			}
			else if (mapData_[y][x] == ENEMY_SPAWNPOS_NUMBER)
			{
				
				new Enemy(PositionOptimizer(x, y));
			}
			else if (mapData_[y][x] == PATROL_POINT_NUMBER)
			{
				PatorolPoint_.push_back(PositionOptimizer(x,y));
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
	
	if (IsOnMap(x,z)&&mapData_[z][x]==WALKABLE)
	{
		return true;
	}
    return false;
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

std::vector<VECTOR3> Stage::Navigation(const VECTOR3& Goal, const VECTOR3& pos)
{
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
	int RightValue = -1;//A*探索の評価値
	int LeftValue = -1;
	int UpValue = -1;
	int DownValue = -1;
	if (IsWalkable(x + 1, z))
	{
		RightValue = abs(Goalx-(x+1))+abs(Goalz-z);
	}
	if (IsWalkable(x - 1, z))
	{
		LeftValue = abs(Goalx - (x - 1)) + abs(Goalz - z);
	}
	if (IsWalkable(x, z + 1))
	{
		UpValue = abs(Goalx - x ) + abs(Goalz - (z+1));
	}
	if (IsWalkable(x, z - 1))
	{
		DownValue = abs(Goalx - x) + abs(Goalz - (z-1));
	}

}

