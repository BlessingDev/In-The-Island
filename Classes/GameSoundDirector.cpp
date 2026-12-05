#include "stdafx.h"

GameSoundDirector *GameSoundDirector::mInstance = nullptr;

GameSoundDirector::GameSoundDirector()
	:mAudio(CocosDenshion::SimpleAudioEngine::getInstance())
{

}

GameSoundDirector *GameSoundDirector::getInstance()
{
	if (!mInstance)
	{
		mInstance = new GameSoundDirector();
	}
	return mInstance;
}

void GameSoundDirector::Init()
{
	mAudio->preloadBackgroundMusic("sound/background/out_day.mp3");
	mAudio->preloadBackgroundMusic("sound/background/out_night.mp3");
	mAudio->preloadBackgroundMusic("sound/background/main.mp3");

	mAudio->preloadEffect("sound/tile/grass.mp3");
	//mAudio->preloadEffect("sound/tile/tile.mp3");
	mAudio->preloadEffect("sound/ui/touch.mp3");
	mAudio->preloadEffect("sound/ui/equip.mp3");
	mAudio->preloadEffect("sound/ui/item/item_drop.mp3");
	mAudio->preloadEffect("sound/ui/item/tree_cut.mp3");

	mAudio->setEffectsVolume(1.0f);
	mAudio->setBackgroundMusicVolume(1.0f);
}

void GameSoundDirector::stopBackgroundMusic()
{
	mAudio->stopBackgroundMusic();
}

void GameSoundDirector::setSoundOnOff()
{
	float val = 0.0f;
	if (mAudio->getBackgroundMusicVolume() == 0.0f)
		val = 1.0f;

	mAudio->stopBackgroundMusic();
	mAudio->stopAllEffects();

	mAudio->setBackgroundMusicVolume(val);
	mAudio->setEffectsVolume(val);

	mAudio->playBackgroundMusic(mAudio->getPlayingBakcgroundMusic());
}

void GameSoundDirector::playMainBGM()
{
	string str = mAudio->getPlayingBakcgroundMusic();

	if (str != "sound/background/main.mp3")
	{
		mAudio->playBackgroundMusic("sound/background/main.mp3", true);
	}
}

void GameSoundDirector::playTileSound(CTile::TileType _type)
{
	switch (_type)
	{
	case CTile::TileType::kGrass:
		if (!mAudio->isEffectPlaying("sound/tile/grass.mp3"))
			mAudio->playEffect("sound/tile/grass.mp3");
		break;
	}
}

void GameSoundDirector::playEffectMusic(const std::string &_filePath, const bool &_overLoad)
{
	if (_overLoad)
	{
		if (!mAudio->isEffectPlaying(_filePath.c_str()))
			mAudio->playEffect(_filePath.c_str());
	}
	else
	{
		mAudio->playEffect(_filePath.c_str());
	}
}

void GameSoundDirector::playInGameBGM(const bool &_day)
{
	std::string filePath;

	filePath = (_day) ? "sound/background/out_day.mp3" : "sound/background/out_night.wav";

	std::string comp = mAudio->getPlayingBakcgroundMusic();

	if (filePath != comp)
		mAudio->playBackgroundMusic(filePath.c_str(), true);
}