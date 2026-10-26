#pragma once
#include"Character.h"
#include<vector>
class Stage :public Character
{
public:
    Stage();
    ~Stage() override;

    void Update() override;
    void Draw() override;

    bool IsWalkable(int x,int z);//歩けるかどうかを判定する関数
    VECTOR3 GetPatorolPoint(const VECTOR3& pos);//巡回する場所を探索する関数
    bool IsOnMap(int x,int y);//マップ内かどうかを判定する関数
    VECTOR3 PositionOptimizer(int x,int z);//ポジションを最適化する関数
    std::vector<VECTOR3> Navigation(const VECTOR3 & Goal, const VECTOR3 & pos);//行きたい場所までの案内する関数
private:
    std::vector<std::vector<int>> mapData_;
    std::vector<VECTOR3>PatorolPoint_;
    bool isInitialized_ = false;
};