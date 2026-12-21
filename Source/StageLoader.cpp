#include "StageLoader.h"
#include "csvReader.h"

using namespace STAGE_DATA;
void StageLoader::LoadFloors(std::vector<FloorData>& floor)
{
    CsvReader settings(STAGE_DIRECTORY + "MapFloors.csv");
    // 先頭行は見出しなので、1行目から読み込む。
    for (int row = 1; row < settings.GetLines(); ++row)
    {
        FloorData fl;
        fl.height = settings.GetFloat(row, 1);
        ReadFloorMap(STAGE_DIRECTORY + settings.GetString(row, 0), fl);
        floor.push_back(fl);
    }
}

void StageLoader::ReadFloorMap(const std::string& path, FloorData& floor)
{
    CsvReader csv(path);
    for (int z = 0; z < csv.GetLines(); ++z)
    {
        std::vector<int> row;
        for (int x = 0; x < csv.GetColumns(z); ++x)
        {
            row.push_back(csv.GetInt(z, x));
        }
        floor.map.push_back(row);
    }
}
