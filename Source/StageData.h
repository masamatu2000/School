
#pragma once
#include "../Library/myDxLib.h"
#include <vector>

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
};
//一階分のデータ
struct FloorData
{
    float height;
    std::vector<std::vector<int>> map; // map[z][x]でマス番号を参照する。
    std::vector<VECTOR3> patrolPoints; // 巡回ポイントのワールド座標。
    std::vector<VECTOR3> goalPoints;   // 目的地候補のワールド座標。
};

