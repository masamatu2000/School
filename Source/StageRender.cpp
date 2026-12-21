#include"StageRender.h"
#include <cmath>

using namespace STAGE_DATA;
StageRender::StageRender(const Stage& stage):stage_(stage)
{
    classroomModel_ = MV1LoadModel("Assets/Model/ClassRoom.mv1");
    MV1SetScale(classroomModel_, VGet(400.0f, 180.0f, 400.0f));
    // マテリアルの数を取得
    int materialNum = MV1GetMaterialNum(classroomModel_);

    // 全マテリアルの環境光反射率を変更
    for (int i = 0; i < materialNum; i++)
    {
        MV1SetMaterialAmbColor(
            classroomModel_,
            i,
            GetColorF(1.0f, 1.0f, 1.0f, 1.0f)
        );
    }
    floortile_ = LoadGraph("Assets/Model/floortile.png");
}

StageRender::~StageRender()
{
    if (classroomModel_ !=-1)
    {
        MV1DeleteModel(classroomModel_);
    }
    if (floortile_ != -1)
    {
        DeleteGraph(floortile_);
    }
}

void StageRender::Render()
{
    SetUseLighting(TRUE);

    MATERIALPARAM material{};
    material.Diffuse = GetColorF(1.0f, 1.0f, 1.0f, 1.0f);
    material.Ambient = GetColorF(0.6f, 0.6f, 0.6f, 1.0f);
    material.Specular = GetColorF(0.0f, 0.0f, 0.0f, 1.0f);
    material.Emissive = GetColorF(0.0f, 0.0f, 0.0f, 0.0f);
    material.Power = 20.0f;

    SetMaterialParam(material);
    SetMaterialUseVertDifColor(TRUE);
    const auto& floors = stage_.GetFloors();
    for (int i = 0; i < static_cast<int>(floors.size()); i++)
    {
        DrawFloor(floors[i], i);
    }

    DrawStairs();
    DrawStairLanding();
    DrawGuide();
}

void StageRender::DrawFloor(const FloorData& floor, int floorIndex)
{
    for (int z = 0; z < static_cast<int>(floor.map.size()); ++z)
    {
        for (int x = 0; x < static_cast<int>(floor.map[z].size()); ++x)
        {
            DrawCell(floor, x, z, floorIndex);
        }
    }
}

void StageRender::DrawCell(const FloorData& floor, int x, int z, int floorIndex)
{
    const int tile = floor.map[z][x];
    switch (tile)
    {
    case WALL:
    case STAIR_LANDING_NUMBER:
    case CAN_WALKABLE:
    case PLAYER_SPAWNPOS_NUMBER:
    case ENEMY_SPAWNPOS_NUMBER:
    case PATROL_POINT_NUMBER:
    case STAIR_ENTER_NUMBER:
    case STAIR_UP_NUMBER:
        DrawCellBlock(floor, x, z, tile, floorIndex);
        break;
    case static_cast<int>(GoalType::TeacherRoom):
    case static_cast<int>(GoalType::ScienceRoom):
    case static_cast<int>(GoalType::MusicRoom):
    case static_cast<int>(GoalType::Gym):
        DrawGoalMarker(stage_.GetCellCenter(x, z, floor));
        break;
    }
}

void StageRender::DrawCellBlock(const FloorData& floor, int x, int z, const int& Cell, int floorIndex)
{
    constexpr float CEILING_THICKNESS = 140.0f;
    constexpr float MODEL_ORIGIN_HEIGHT = 90.0f;
    constexpr float MODEL_TOP_OFFSET = 75.0f;

    const auto& floors = stage_.GetFloors();

    VECTOR3 minPos = stage_.PositionOptimizer(x, z, floor);
    const VECTOR3 center = stage_.GetCellCenter(x, z, floor);
    const unsigned int ceilingColor = GetColor(150, 150, 150);
    const unsigned int blockColor = GetColor(255, 255, 255);

    const int nextFloorIndex = floorIndex + 1;
    const bool hasUpperFloor =
        nextFloorIndex < static_cast<int>(floors.size());

    switch (Cell)
    {
    case CAN_WALKABLE:
    case PLAYER_SPAWNPOS_NUMBER:
    case ENEMY_SPAWNPOS_NUMBER:
    case PATROL_POINT_NUMBER:

    {
        DrawFloorTile(center, floor.height);

        if (hasUpperFloor)
        {
            const float ceilingBottomY = floor.height + 160.0f;

            const VECTOR3 ceilingMin = VGet(
                minPos.x, ceilingBottomY, minPos.z);
            const VECTOR3 ceilingMax = VGet(
                minPos.x + BOX_SIZE, ceilingBottomY + CEILING_THICKNESS,
                minPos.z + BOX_SIZE);

            DrawCube3D(
                ceilingMin,
                ceilingMax,
                ceilingColor,
                GetColor(0, 0, 0),
                TRUE
            );
        }
        return;
    }

    case STAIR_ENTER_NUMBER:
    case STAIR_UP_NUMBER:
        DrawFloorTile(center, floor.height);
        return;

    case STAIR_LANDING_NUMBER:
        minPos.y += BOX_HEIGHT * 0.5f;
        break;

    case WALL:
    {
        if (classroomModel_ == -1)
        {
            break;
        }

        SetUseLighting(TRUE);

        VECTOR3 wallPos = center;
        wallPos.y = floor.height + MODEL_ORIGIN_HEIGHT;
        MV1SetPosition(classroomModel_, wallPos);
        MV1DrawModel(classroomModel_);

        if (hasUpperFloor)
        {
            const float modelTopY = wallPos.y + MODEL_TOP_OFFSET;
            const float topY = floors[nextFloorIndex].height;

            if (modelTopY < topY)
            {
                const VECTOR3 upperWallMin = VGet(minPos.x, modelTopY, minPos.z);
                const VECTOR3 upperWallMax =
                    VGet(minPos.x + BOX_SIZE, topY, minPos.z + BOX_SIZE);

                DrawCube3D(upperWallMin, upperWallMax, ceilingColor, ceilingColor, TRUE);
            }
        }

        SetUseLighting(TRUE);
        return;
    }
    }
    const VECTOR3 maxPos = VGet(
        minPos.x + BOX_SIZE,
        minPos.y + BOX_HEIGHT,
        minPos.z + BOX_SIZE
    );
    DrawCube3D(minPos, maxPos, blockColor, blockColor, TRUE);
}

void StageRender::DrawGoalMarker(VECTOR3 center)
{
    center.y += 1.0f;
    const float size = BOX_SIZE * 0.3f;
    const VECTOR3 tip = VGet(center.x, center.y, center.z + size);
    const VECTOR3 left = VGet(center.x - size, center.y, center.z - size);
    const VECTOR3 right = VGet(center.x + size, center.y, center.z - size);
    DrawTriangle3D(tip, left, right, GetColor(255, 220, 0), TRUE);
}

void StageRender::DrawGuide()
{
    const float halfSize = BOX_SIZE * 0.2f;
    const auto& guideRoute = stage_.GetGuideRoute();
    for (const auto& point : guideRoute)
    {
        // 案内表示を床上面より少し上に配置する
        const float guideY = point.y + BOX_HEIGHT;
        VECTOR3 minPos = VGet(point.x - halfSize, guideY, point.z - halfSize);

        VECTOR3 maxPos = VGet(point.x + halfSize, guideY + 0.2f, point.z + halfSize);
        SetUseSpecular(FALSE);
        DrawCube3D(minPos, maxPos, GetColor(255, 220, 0), GetColor(255, 220, 0), TRUE);
        SetUseSpecular(TRUE);
    }
}

void StageRender::DrawStairs()
{
    const int STEP_COUNT = 10;
    const auto& stairs = stage_.GetStairs();
    for (const auto& stair : stairs)
    {
        const VECTOR3 stairPos = stair.startPos;
        const VECTOR3 stairDir = stair.upDir;

        const float stepLength = stair.length / STEP_COUNT;
        const float stepHeight = stair.height / STEP_COUNT;

        // 階段の進行方向に対して横向きのベクトル
        const VECTOR3 sideDir = VGet(-stairDir.z, 0.0f, stairDir.x);

        for (int i = 0; i < STEP_COUNT; i++)
        {
            // 1段分の水平方向の中心位置
            const float distance = (i + 0.5f) * stepLength;

            const VECTOR3 center = VAdd(stairPos, VScale(stairDir, distance));

            // X・Zそれぞれの方向の半サイズ
            // ±X・±Z方向の階段に対応
            const float halfX = std::fabs(stairDir.x) * stepLength * 0.5f +
                std::fabs(sideDir.x) * stair.width * 0.5f;

            const float halfZ = std::fabs(stairDir.z) * stepLength * 0.5f +
                std::fabs(sideDir.z) * stair.width * 0.5f;

            // 奥の段ほど上面が高くなる
            const float topY = stairPos.y + (i + 1) * stepHeight;

            // 箱の底は階段の開始高さにそろえる
            const VECTOR3 minPos = VGet(center.x - halfX, stairPos.y, center.z - halfZ);

            const VECTOR3 maxPos = VGet(center.x + halfX, topY, center.z + halfZ);

            // 段の境界が見やすいように枠線を付ける
            DrawCube3D(minPos, maxPos,
                GetColor(180, 180, 190),
                GetColor(0, 0, 0),
                TRUE);
        }
    }
}

void StageRender::DrawStairLanding()
{
    const float halfSize = BOX_SIZE * 0.5f;
    const auto& stairLanding = stage_.GetLandings();
    for (const auto& landing : stairLanding)
    {
        VECTOR3 minPos = VGet(landing.pos.x - halfSize, landing.pos.y - BOX_HEIGHT, landing.pos.z - halfSize);

        VECTOR3 maxPos = VGet(landing.pos.x + halfSize, landing.pos.y, landing.pos.z + halfSize);

        DrawCube3D(minPos, maxPos,
            GetColor(180, 180, 190),
            GetColor(0, 0, 0),
            TRUE);
    }
}

void StageRender::DrawFloorTile(const VECTOR3& center, float floorY)
{
    const float half = BOX_SIZE * 0.5f;
    const float left = center.x - half;
    const float right = center.x + half;
    const float back = center.z + half;
    const float front = center.z - half;

    auto makeVertex = [floorY](float x, float z, float u, float v)
        {
            VERTEX3D vertex{};
            vertex.pos = VGet(x, floorY, z);
            vertex.norm = VGet(0.0f, 1.0f, 0.0f);
            vertex.dif = GetColorU8(255, 255, 255, 255);
            vertex.u = u;
            vertex.v = v;
            return vertex;
        };

    const auto leftBack = makeVertex(left, back, 0.0f, 0.0f);
    const auto rightBack = makeVertex(right, back, 1.0f, 0.0f);
    const auto leftFront = makeVertex(left, front, 0.0f, 1.0f);
    const auto rightFront = makeVertex(right, front, 1.0f, 1.0f);

    VERTEX3D vertices[6] = {
        leftBack,  rightBack, leftFront,
        leftFront, rightBack, rightFront
    };

    DrawPolygon3D(vertices, 2, floortile_, FALSE);
}
