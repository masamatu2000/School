#pragma once
#include "../Library/GameObject.h"

class SoundPlayer : public GameObject {
public:
	enum SoundID {
		BGM = 0,
		DAMAGE,
		GOAL,
		HIT,
		JUMP,
		SORRY,
		START,
		THROW,
		MAX
	};
	SoundPlayer();
	~SoundPlayer();
	void Play(int id);
	void PlayBGM(int id);
	void StopBGM(int id);
private:
	int hSound[SoundID::MAX];
};