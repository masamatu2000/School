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
	VECTOR3 GetPosition() const { return pos_; }
	virtual void SetActive(bool IsActive) { Active_ = IsActive; }
protected:
	int hModel_;
	VECTOR3 pos_;
	float angleY_;
	VECTOR3 dir_;
	bool Active_;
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


























