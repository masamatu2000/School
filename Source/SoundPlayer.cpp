#include "SoundPlayer.h"

SoundPlayer::SoundPlayer()
{
	hSound[BGM   ] = LoadSoundMem("data/sound/bgm.wav");
	hSound[DAMAGE] = LoadSoundMem("data/sound/damage.wav");
	hSound[GOAL  ] = LoadSoundMem("data/sound/goal.wav");
	hSound[HIT   ] = LoadSoundMem("data/sound/hit.wav");
	hSound[JUMP  ] = LoadSoundMem("data/sound/jump.wav");
	hSound[SORRY ] = LoadSoundMem("data/sound/sorry.wav");
	hSound[START ] = LoadSoundMem("data/sound/start.wav");
	hSound[THROW ] = LoadSoundMem("data/sound/throw.wav");
}

SoundPlayer::~SoundPlayer()
{
	for (int i = 0; i < SoundID::MAX; i++) {
		DeleteSoundMem(hSound[i]);
	}
}

void SoundPlayer::Play(int id)
{
	PlaySoundMem(hSound[id], DX_PLAYTYPE_BACK);
}

void SoundPlayer::PlayBGM(int id)
{
	PlaySoundMem(hSound[id], DX_PLAYTYPE_BACK);
}

void SoundPlayer::StopBGM(int id)
{
	StopSoundMem(hSound[id]);
}
