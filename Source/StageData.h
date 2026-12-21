
#pragma once
#include "../Library/myDxLib.h"
#include <vector>
#include<string>
enum class StairType
{
    None,
    PassLanding,
    Direct,
};
//階段データ
struct StairData
{
    VECTOR3 startPos; // 階段の下端のワールド座標。
    VECTOR3 upDir;    // 上る方向を表す、水平の単位ベクトル。
    float length;     // 水平方向の長さ。
    float height;     // 下端から上端までの高さ。
    float width;
    int lowFloorIndex;
    int upFloorIndex;
    bool reachesUpper = false; // true: 踊り場から上階へつながる後半の階段。
	StairType type = StairType::None;
};
struct LandingData
{
    // 踊り場の座標
    VECTOR3 pos;
    // 所属する階のIndex
    int Index;
};
// 内部処理で使うマップの添字。
struct MapCell
{
    int x;
    int z;
};
//一階分のデータ
struct FloorData
{
    float height;
    std::vector<std::vector<int>> map; // map[z][x]でマス番号を参照する。
    std::vector<VECTOR3> patrolPoints; // 巡回ポイントのワールド座標。
    std::vector<VECTOR3> goalPoints;   // 目的地候補のワールド座標。
};
namespace STAGE_DATA
{
    const std::string STAGE_DIRECTORY = "Assets/Stage/";
    const  float BOX_SIZE = 400.0f;
    const float BOX_HEIGHT = 50.0f;
    const int WALL = 0;
    const int CAN_WALKABLE = 1;
    const int PLAYER_SPAWNPOS_NUMBER = 2;
    const int ENEMY_SPAWNPOS_NUMBER = 3;
    const int PATROL_POINT_NUMBER = 4;
    const int STAIR_START_NUMBER = 5;
    const int STAIR_LANDING_NUMBER = 6;
    const int STAIR_UP_NUMBER = 7;
    const int DOWN_STAIR_LANDING_NUMBER = 8;
	const int DOWN_STAIR_NUMBER = 9;
    const int STAIR_ENTER_NUMBER = 10;
    const std::vector<MapCell> directions = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };
} 


