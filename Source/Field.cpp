#include "Field.h"
#include <assert.h>
#include "Player.h"
#include "Tortoise.h"
#include "Bird.h"
#include "csvReader.h"
#include "DataHolder.h"

Field::Field()
{
	hImage = LoadGraph("data/image/bgchar.png");
	assert(hImage > 0);

	//CSV‚©‚ç“Ç‚ñ‚Åmap‚ğì‚é
	DataHolder* dh = FindGameObject<DataHolder>();
	char filename[20];
	sprintf_s<20>(filename, "data/stage%02d.csv", dh->stageNumber);
	CsvReader* csv = new CsvReader(filename);
	int lines = csv->GetLines(); // CSV‚Ìs”
	map.resize(lines);
	for (int y = 0; y < lines; y++) { // ‚Ps‚¸‚Â“Ç‚Ş
		int cols = csv->GetColumns(y);
		map[y].resize(cols);
		for (int x = 0; x < cols; x++) {
			map[y][x] = csv->GetInt(y, x);
		}
	}
	delete csv;

	for (int y = 0; y < map.size(); y++) {
		for (int x = 0; x < map[y].size(); x++) {
			if (map[y][x] == 9) {
				new Player(x * 64, y * 64);
			}
			if (map[y][x] == 10) {
				new Bird(x * 64, y * 64);
			}
			if (map[y][x] == 11) {
				new Tortoise(x * 64, y * 64);
			}
		}
	}
	scroll = 0;
}

Field::~Field()
{
	map.clear();
}

void Field::Update()
{
}

int Field::scroll = 0;

void Field::Draw()
{
	for (int y = 0; y < map.size(); y++) {
		for (int x = 0; x < map[y].size(); x++) {
			if (map[y][x] == 1) {
				DrawRectGraph(x * 64 - scroll, y * 64, 0, 64, 64, 64, hImage, TRUE);
			}
			else if (map[y][x] == 2) {
				DrawRectGraph(x * 64 - scroll, (y-2) * 64, 0, 320, 64*4, 64*3, hImage, TRUE);
			}
		}
	}
}

int Field::HitWallRight(int x, int y)
{
	if (IsInWall(x, y)) {
		int dx = x % 64;
		return dx+1;
	}
	return 0;
}

int Field::HitWallLeft(int x, int y)
{
	if (IsInWall(x, y)) {
		int dx = x % 64;
		return 64-dx;
	}
	return 0;
}

int Field::HitWallDown(int x, int y)
{
	if (IsInWall(x, y)) {
		int dy = y % 64;
		return dy+1;
	}
	return 0;
}

int Field::HitWallUp(int x, int y)
{
	if (IsInWall(x, y)) {
		int dy = y % 64;
		return 64 - dy;
	}
	return 0;
}

bool Field::IsInWall(int x, int y)
{
	if (y < 0 || y >= map.size() * 64) {
		return false;
	}
	int mapy = y / 64;
	if (x < 0 || x >= map[mapy].size() * 64) {
		return false;
	}
	int mapx = x / 64;
	if (map[mapy][mapx] == 1) {
		return true;
	}
	return false;
}

bool Field::IsGoal(int x, int y)
{
	if (y < 0 || y >= map.size() * 64) {
		return false;
	}
	int mapy = y / 64;
	if (x < 0 || x >= map[mapy].size() * 64) {
		return false;
	}
	int mapx = x / 64;
	if (map[mapy][mapx] == 2) {
		return true;
	}
	return false;
}

bool Field::OutField(int x, int y)
{
	if (y > map.size() * 64) {
		return true;
	}
	int mapy = y / 64;
	if (x >= map[mapy].size() * 64) {
		return true;
	}

	return false;
}
