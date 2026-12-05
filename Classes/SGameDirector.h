#pragma once

class SGameDirector
{
private:
	static SGameDirector *m_pInstance;
private:
	SGameDirector()
		: mTime(24, 0, 6.9f), mStop(false), mLoadingTime(0.0f)
	{

	}
private:
	bool	mStop = false;

	bool	mIsPlayerMove = true;

	Layer	*mLayer = nullptr;

	Layer	*mUILayer = nullptr;

	CPlayer	*mPlayer = nullptr;

	GH::CGHSprite	*mLoading = nullptr;

	Fan::CUILabel	*mDayLabel = nullptr;

	float			mLoadingTime;

	CTimer	mTime;

	Fan::CUIButton	*mPause = nullptr;

	Fan::CUIBar		*mHpBar = nullptr;

	Fan::CUIBar		*mHungerBar = nullptr;

	Fan::CUIBar		*mDayOrNight = nullptr;

	CFreeObject		*mFLayer = nullptr;

	CFreeObject		*mNightShadow = nullptr;

	SMapDirector	*mMapDirector = nullptr;

	PlantCollector	*mPlantCollector = nullptr;

	CraftingDirector	*mCraftingDirector = nullptr;

	RectTileDrawer		*mRTileDrawer = nullptr;

	InterActionDirector	*mIntActDirector = nullptr;

	AnimalSpawner		*mAnimalSpawner = nullptr;

	ItemDirector		*mItemDirector = nullptr;
public:
	static SGameDirector *getInstance();

	void Init(Layer*);

	void InitBySave(Layer*);

	void preloadImages();

	void InitFiles();

	void InitUI(Layer*);

	CTimer getTime() const;

	Layer *getRunningLayer() const;

	Layer *getUILayer() const;

	void Update(float);

	void UpdateUI(float);

	void UpdateTimeUI();

	void shakeUI();

	void stopShake();

	bool mapSeen(Fan::CUnit*);

	void InventoryExit(Fan::CGameObject *_object);

	CraftingDirector *getCraftingDirector() const;

	InterActionDirector *getInterActionDirector() const;

	void addItem(CItem*);

	Vec2 getRandomPos() const;

	void setRTileDrawer(RectTileDrawer*);

	Size getMapSize() const;

	bool collitionMap(const Vec2&);

	CTile::TileType getTileTypeAt(const Vec2 &_pos);

	void deletePlayerPath();

	void saveData() const;

	void stop();

	void resume();

	void setPlayerMove(const bool&);

	bool isPlayerMove() const;

	void clear();
};