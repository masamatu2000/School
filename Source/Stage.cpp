#include "Stage.h"
#include"csvReader.h"
#include<string>
#include"Player.h"
#include"Enemy.h"
namespace {
	const std::string STAGE_FILE_PATH = "../Assets/Stage/Stage01.csv";
	float BOX_SIZE = 100.0f;
	float BOX_HEIGHT = 20.0f;
}
Stage::Stage()
{
	std::string filePath = "Assets/Stage/Stage01.csv";
	CsvReader* cs=new CsvReader(filePath);
	int maxlines = cs->GetLines();
	mapData_.clear();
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
			if (mapData_[y][x] == 2)
			{
				float mapWidth = mapData_[y].size() * BOX_SIZE;
				float startX = -mapWidth / 2.0f;

				float worldX = startX + x * BOX_SIZE;
				float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * y;
				VECTOR3 spawnPos = VECTOR3{ worldX ,0,worldz };
				new Player(spawnPos);
			}
			else if (mapData_[y][x] == 3)
			{
				float mapWidth = mapData_[y].size() * BOX_SIZE;
				float startX = -mapWidth / 2.0f;

				float worldX = startX + x * BOX_SIZE;
				float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * y;
				VECTOR3 spawnPos = VECTOR3{ worldX ,0,worldz };
				new Enemy(spawnPos);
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
				float mapWidth = mapData_[y].size() * BOX_SIZE;
				float startX = -mapWidth / 2.0f;
				float worldX = startX + x * BOX_SIZE;
				float worldz = BOX_SIZE * mapData_.size() -BOX_SIZE*y ;
				VECTOR3 CubePosA = {worldX,0,worldz};
				VECTOR3 CubePosB = { worldX + BOX_SIZE,BOX_HEIGHT,worldz + BOX_SIZE };
				DrawCube3D(CubePosA,CubePosB,GetColor(255,255,255),GetColor(255,255,255),TRUE);
			}
		}
	}
	
}

bool Stage::IsWalkable(int x, int y) const
{
    return false;
}

VECTOR3 Stage::GetPatorolPoint(const VECTOR3& pos)
{
	std::vector<VECTOR3> Patorolpoint;
	Patorolpoint.clear();
	int x = pos.x / BOX_SIZE;
	int z = pos.z / BOX_SIZE;
	int counter = 1;
	bool IsDiscovery = false;
	VECTOR3 ReturnPos = VZero;
	while (1)
	{
		//与えられた座標から8方向に探索を広げていく
		if (Stage::IsOnMap(x,z-counter)&&mapData_[z - counter][x]==4)
		{
			float mapWidth = mapData_[z-counter].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + x * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z-counter);
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x, z + counter) && mapData_[z + counter][x] == 4)
		{
			float mapWidth = mapData_[z + counter].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + x * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z + counter);
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x+counter, z) && mapData_[z][x+counter] == 4)
		{
			float mapWidth = mapData_[z].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + (x+counter) * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * z;
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x - counter, z) && mapData_[z][x - counter] == 4)
		{
			float mapWidth = mapData_[z].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + (x - counter) * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * z;
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x - counter, z-counter) && mapData_[z-counter][x - counter] == 4)
		{
			float mapWidth = mapData_[z-counter].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + (x - counter) * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z-counter);
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x + counter, z - counter) && mapData_[z - counter][x + counter] == 4)
		{
			float mapWidth = mapData_[z - counter].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + (x + counter) * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z - counter);
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x - counter, z + counter) && mapData_[z + counter][x - counter] == 4)
		{
			float mapWidth = mapData_[z + counter].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + (x -counter) * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z + counter);
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (Stage::IsOnMap(x + counter, z + counter) && mapData_[z + counter][x + counter] == 4)
		{
			float mapWidth = mapData_[z + counter].size() * BOX_SIZE;
			float startX = -mapWidth / 2.0f;
			float worldX = startX + (x + counter) * BOX_SIZE;
			float worldz = BOX_SIZE * mapData_.size() - BOX_SIZE * (z + counter);
			VECTOR3 ReturnPos = { worldX,0,worldz };
			Patorolpoint.push_back(ReturnPos);
			IsDiscovery = true;
		}
		if (IsDiscovery)
		{
			break;
		}
	}
	return VECTOR3();
}
/// <summary>
/// 
/// </summary>
/// <param name="x">マップ配列の要素のx</param>
/// <param name="y">マップ配列の要素のz</param>
/// <returns></returns>
bool Stage::IsOnMap(int x, int y)
{
	if ((y >= 0 && y < mapData_.size()) && (x >= 0 && x < mapData_[y].size())) return true;
	return false;
}

VECTOR3 Stage::PositionOptimizer(VECTOR3& pos, bool& Discovery)
{

	return VECTOR3();
}

bool Stage::LoadMap(const std::string& filePath)
{
    return false;
}

void Stage::CreateMap()
{
}
