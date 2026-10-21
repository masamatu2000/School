#include "Character.h"
#include "Field.h"
#include "DataHolder.h"

Character::Character()
{
	hModel_= -1;
	position = VZero;
	IsDashed_ = false;
}

Character::Character(int x, int y) : Character()
{
	position = VECTOR3(x, y, 0);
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
