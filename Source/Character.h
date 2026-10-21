#pragma once
#include "../Library/GameObject.h"

struct Collider {
	VECTOR3 center;
	float radius;
};

class Character : public GameObject {
public:
	Character();
	Character(int x, int y);
	virtual ~Character();
	virtual void Draw() override;
	virtual void OnCollision(Character* other) {}
	virtual void PlayStart() {}
protected:
	int hModel_;
	VECTOR3 position;
	bool IsDashed_;
};


//class Base {
//public:
//	Base();
//	virtual ~Base();
//	virtual void Draw();
//};
//
//class Sub : public Base {
//public:
//	Sub();
//	~Sub();
//	void Draw() override;
//};
//
//int main()
//{
//Sub* s = new Sub();
//s->Draw();
//delete s;
//
//Base* b = new Sub();
//b->Draw();
//delete b;
//}


























