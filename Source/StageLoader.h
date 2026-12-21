#pragma once
#include<vector>
#include"../Library/myDxLib.h"
#include"StageData.h"
#include<string>
class StageLoader
{
public: 
	void LoadFloors(std::vector<FloorData>& floor);
private:
	void ReadFloorMap(const std::string& path, FloorData& floor);
};