#include "Character.h"
#include "Field.h"
#include "DataHolder.h"

Character::Character()
{
	hModel_= -1;
	pos_ = VZero;
	angleY_ = 0;
	dir_ = VZero;
	Active_ = false;
}

Character::Character(int x, int y) : Character()
{
	pos_ = VECTOR3(x, y, 0);
}

Character::~Character()
{
	if (hModel_ > 0) {
		DeleteGraph(hModel_);
	}
}

void Character::Draw()
{
	
}
