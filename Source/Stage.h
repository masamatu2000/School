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

    bool IsWalkable(int x, int y) const;//歩けるかどうかを判定する関数
    VECTOR3 GetPatorolPoint(const VECTOR3& pos);
    bool IsOnMap(int x, int y);//マップ内かどうかを判定する関数
    VECTOR3 PositionOptimizer(int x,int z);
private:
    bool LoadMap(const std::string& filePath);//マップデータをファイルから読み込む関数
    void CreateMap();//マップデータを元にステージを生成する関数

    std::vector<std::vector<int>> mapData_;
    std::vector<VECTOR3>PatorolPoint_;
    bool isInitialized_ = false;
};