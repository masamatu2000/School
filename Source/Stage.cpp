#include "Stage.h"
#include"csvReader.h"
#include<string>
#include"Player.h"
namespace {
	const std::string STAGE_FILE_PATH = "../Assets/Stage/Stage01.csv";
	float BOX_SIZE = 100.0f;
	float BOX_HEIGHT = 50.0f;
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

bool Stage::LoadMap(const std::string& filePath)
{
    return false;
}

void Stage::CreateMap()
{
}
