#pragma once

class GameSoundDirector
{
private:
	static GameSoundDirector *mInstance;
private:
	GameSoundDirector();
private:
	CocosDenshion::SimpleAudioEngine *mAudio;
public:
	static GameSoundDirector *getInstance();

	void Init();

	void setSoundOnOff();

	void stopBackgroundMusic();

	void playMainBGM();

	void playEffectMusic(const std::string &_filePath, const bool &_overLoad);

	void playTileSound(CTile::TileType);

	void playInGameBGM(const bool &_day);
};