#include "stdafx.h"

SGameDirector *SGameDirector::m_pInstance = nullptr;

SGameDirector *SGameDirector::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new SGameDirector;
	}
	return m_pInstance;
}

void SGameDirector::Init(Layer *__layer)
{
	mLayer = __layer;

	mCraftingDirector = new CraftingDirector();

	mAnimalSpawner = new AnimalSpawner(mLayer);
	mAnimalSpawner->setPlayer(mPlayer);

	InitFiles();

	Vec2 map = Vec2(mRTileDrawer->getMapSize().width / 30, mRTileDrawer->getMapSize().height / 30);
	STileDirector::Init(mLayer, Size(30, 30), map);

	mMapDirector = SMapDirector::getInstance();

	mPlayer = new CPlayer();
	mPlayer->Init();
	mPlayer->setPosition(Vec2(STileDirector::getMapSize().x/2, STileDirector::getMapSize().y/2));
	mPlayer->addChild(__layer);

	mMapDirector->setLayer(__layer);
	mMapDirector->setPlayer(mPlayer);

	mItemDirector = new ItemDirector();

	mPlantCollector = new PlantCollector();
	mPlantCollector->Init(mLayer);
	mPlantCollector->spawnPlants();


	mIntActDirector = new InterActionDirector(mPlayer, mPlantCollector, mItemDirector);

	mPlayer->getInventory()->initQuickOn(mUILayer);
	log("game Inited");
}

void SGameDirector::InitBySave(Layer *_layer)
{
	mLayer = _layer;
	mTime = SFileDirector::readTime();
	mPlayer = SFileDirector::readFile();
	mPlayer->Init();
	mPlayer->addChild(_layer);
	mMapDirector = SMapDirector::getInstance();
	mMapDirector->setLayer(_layer);
	mMapDirector->setPlayer(mPlayer);
	mAnimalSpawner = SFileDirector::readAnimalDFile(_layer);
	mPlantCollector = SFileDirector::readPlantDFile(_layer);
	mPlantCollector->Init(mLayer);
	mItemDirector = SFileDirector::readItemDFile(_layer);
	mCraftingDirector = new CraftingDirector();
	mIntActDirector = new InterActionDirector(mPlayer, mPlantCollector, mItemDirector);

	mPlayer->getInventory()->initQuickOn(mUILayer);
	InitFiles();

	Vec2 map = Vec2(mRTileDrawer->getMapSize().width / 30, mRTileDrawer->getMapSize().height / 30);
	STileDirector::Init(mLayer, Size(30, 30), map);
}

void SGameDirector::InitFiles()
{
	SFileDirector::readFile("data/Craft.dat");
	SFileDirector::readFile("data/map.dat");
}

void SGameDirector::InitUI(Layer *__layer)
{
	mUILayer = __layer;

	mFLayer = new CFreeObject(ObjectType::None);
	mFLayer->addControlNode(__layer);


	mLoading = new GH::CGHSprite;
	mLoading->initWithFile("ui/ingame/loading.png");
	mLoading->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	mLoading->setZOrder(10.0f);
	__layer->addChild(mLoading);

	GH::CGHSprite *sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/ingame/hp, hungry bar.png");
	sprite->autorelease();
	sprite->setPosition(Vec2(sprite->getContentSize().width / 2, D_DESIGN_HEIGHT - sprite->getContentSize().height / 2));
	__layer->addChild(sprite);

	mHpBar = new Fan::CUIBar(100.0f, "ui/ingame/hpbar/",false);
	mHpBar->Init();
	mHpBar->setPosition(Vec2(42, 40));
	mHpBar->setZOrder(5.0f);
	mHpBar->addChild(sprite);

	mHungerBar = new Fan::CUIBar(100.0f, "ui/ingame/hungrybar/", false);
	mHungerBar->Init();
	mHungerBar->setPosition(Vec2(130, 40));
	mHungerBar->setZOrder(5.0f);
	mHungerBar->addChild(sprite);

	if (mTime.isDay())
		mDayOrNight = new Fan::CUIBar(12.0f, "ui/ingame/time/day_", false);
	else
		mDayOrNight = new Fan::CUIBar(12.0f, "ui/ingame/time/night_", false);
	mDayOrNight->Init();
	mDayOrNight->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT - mDayOrNight->getContentSize().height / 2 - 20));
	mDayOrNight->addChild(__layer);

	/*sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/ingame/day.png");
	sprite->setPosition(Vec2(1080, D_DESIGN_HEIGHT - sprite->getContentSize().height / 2));
	__layer->addChild(sprite);

	mDayLabel = new Fan::CUILabel("custom_font/dayFont/");
	mDayLabel->setString("0");
	mDayLabel->setPosition(Vec2(1080, sprite->getPositionY()));
	mDayLabel->setZOrder(5.0f);
	mDayLabel->setScale(0.15f);
	mDayLabel->addChild(__layer);*/

	Layer *layer = __layer;

	CPlayer *player = mPlayer;

	InterActionDirector *intActDir = mIntActDirector;

	SUIDirector::getInstance()->addLayer();
	Fan::CUIButton *button = new Fan::CUIButton("ui/ingame/inventory/", true, [=](Fan::CGameObject *_object)
	{	
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);

		//SGameDirector::getInstance()->stop();
		Fan::CUI *ui = dynamic_cast<Fan::CUI*>(_object);
		SGameDirector::getInstance()->setPlayerMove(false);
		if (ui)
			ui->setActive(false);
		mPlayer->deletePath();
		SUIDirector::getInstance()->addLayer();
		CUIInventoryPopup *popup = new CUIInventoryPopup(mPlayer, intActDir, Vec2(4, 4), Size(78, 78), Vec2(82, 170));
		popup->createPopup();
		popup->addChild(layer);
		SUIDirector::getInstance()->addUIOnTopLayer(popup);
	}, true, [](Fan::CGameObject*){SGameDirector::getInstance()->setPlayerMove(false); });
	button->Init();
	button->setPosition(Vec2(D_DESIGN_WIDTH - button->getContentSize().width / 2, 292));
	button->addChild(__layer);
	SUIDirector::getInstance()->addUIOnTopLayer(button);

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/ingame/night_film.png");

	mNightShadow = new CFreeObject(ObjectType::UI);
	mNightShadow->addSprite(sprite);
	mNightShadow->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	mNightShadow->setZOrder(-1.0f);
	if (mTime.isDay())
		mNightShadow->setOpacity(0);
	mNightShadow->addChild(__layer);

	mPause = new Fan::CUIButton("ui/ingame/pause/", true, [=](Fan::CGameObject *_object)
	{
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);

		SGameDirector::getInstance()->deletePlayerPath();
		SGameDirector::getInstance()->stop();
		SUIDirector::getInstance()->setActiveOnLayer(false);
		SUIDirector::getInstance()->addLayer();
		Fan::CUIPopup *popup = new CUIPausePopup();
		popup->createPopup();
		popup->addChild(__layer);
		SUIDirector::getInstance()->addUIOnTopLayer(popup);
	}, true, [](Fan::CGameObject*){SGameDirector::getInstance()->setPlayerMove(false); });
	mPause->Init();
	mPause->setPosition(Vec2(D_DESIGN_WIDTH - mPause->getContentSize().width / 2 - 10, D_DESIGN_HEIGHT - mPause->getContentSize().height / 2 - 10));
	mPause->addChild(__layer);

	SUIDirector::getInstance()->addUIOnTopLayer(mPause);
	

	log("ui Inited");
}

CTimer SGameDirector::getTime() const
{
	return mTime;
}

Layer *SGameDirector::getRunningLayer() const
{
	return mLayer;
}

Layer *SGameDirector::getUILayer() const
{
	return mUILayer;
}

void SGameDirector::Update(float dt)
{
	//log("game update start");
	if (mLoading->isVisible())
	{
		mLoadingTime += dt;
		if (mLoadingTime >= 0.5f)
		{
			mLoading->setVisible(false);
		}
	}
	if (!mStop)
	{
		ActionDirector::getInstance()->Update(dt);
		//GameSoundDirector::getInstance()->playInGameBGM(mTime.isDay());
		UpdateUI(dt);
		STileDirector::Update(dt);
		mMapDirector->Update(dt);
		mPlantCollector->Update(dt);
		mPlayer->Update(dt);
		mTime.Update(dt);
		mAnimalSpawner->Update(dt);
		mAnimalSpawner->setPlayer(mPlayer);
		AfterTreatmentDirector::getInstance()->Update(dt);
		mItemDirector->Update(dt);
		mIntActDirector->Update(dt);
	}
	//log("game update end");
}

void SGameDirector::UpdateUI(float dt)
{
	mFLayer->Update(dt);
	mHpBar->Update(dt);
	mHungerBar->Update(dt);
	//mDayLabel->Update(dt);
	mDayOrNight->Update(dt);
	mNightShadow->Update(dt);
	//mPause->Update(dt);
	//mDayLabel->setString(to_string(mTime.getDay()));
	mHpBar->setCurVal(mPlayer->getHealth());
	mHungerBar->setCurVal(mPlayer->getHunger());
	UpdateTimeUI();
}

void SGameDirector::UpdateTimeUI()
{
	bool day = mTime.isDay();
	static bool befDay = day;
	if (befDay)
	{
		if (!day)
		{
			Node *layer = mDayOrNight->getNode();
			delete mDayOrNight;
			mDayOrNight = new Fan::CUIBar(12.0f, "ui/ingame/time/night_", false);
			mDayOrNight->Init();
			mDayOrNight->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT - mDayOrNight->getContentSize().height / 2 - 20));
			mDayOrNight->addChild(layer);

			deletePlayerPath();
			mLoadingTime = 0.0f;
			mLoading->setVisible(true);
			mAnimalSpawner->initAni();

			Fan::Action *act = new Fan::OpacityAction(mNightShadow, 1.0f, 255);
			ActionDirector::getInstance()->addAction(act);
		}
		else
		{
			mDayOrNight->setCurVal(18.0f - mTime.getTime());
		}
	}
	else
	{
		if (day)
		{
			Node *layer = mDayOrNight->getNode();
			delete mDayOrNight;
			mDayOrNight = new Fan::CUIBar(12.0f, "ui/ingame/time/day_", false);
			mDayOrNight->Init();
			mDayOrNight->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT - mDayOrNight->getContentSize().height / 2 - 20));
			mDayOrNight->addChild(layer);

			deletePlayerPath();
			mLoadingTime = 0.0f;
			mLoading->setVisible(true);
			mAnimalSpawner->initAni();

			Fan::Action *act = new Fan::OpacityAction(mNightShadow, 1.0f, 0);
			ActionDirector::getInstance()->addAction(act);
		}
		else
		{
			float time = mTime.getTime();
			if (time < 18.0f)
			{
				time += 24;
			}
			mDayOrNight->setCurVal(30.0f - time);
		}
	}

	befDay = day;
}

void SGameDirector::shakeUI()
{
	ActionDirector::getInstance()->deleted(mFLayer);
	mFLayer->setPosition(Vec2::ZERO);

	Fan::Action *action = new Fan::ShakeAction(mFLayer, 0.2f, 2, 5);
	ActionDirector::getInstance()->addAction(action);
}

void SGameDirector::stopShake()
{
	mFLayer->setPosition(Vec2::ZERO);
	ActionDirector::getInstance()->deleted(mFLayer);
}

bool SGameDirector::mapSeen(Fan::CUnit *_unit)
{
	Fan::CRect rect = _unit->getRect();

	Vec2 oriPos = rect.m_cOriPos;

	if (oriPos.x >= 0 && oriPos.y >= 0 &&
		oriPos.x <= D_DESIGN_WIDTH&&oriPos.y <= D_DESIGN_HEIGHT)
	{
		return true;
	}
	return false;
}

void  SGameDirector::InventoryExit(Fan::CGameObject *_object)
{
	mPlayer->deletePath();
	mPlayer->setStop(false);
	SGameDirector::getInstance()->setPlayerMove(true);
	SUIDirector::getInstance()->popLayerAndCleanup(true);
}

CraftingDirector *SGameDirector::getCraftingDirector() const
{
	return mCraftingDirector;
}

InterActionDirector *SGameDirector::getInterActionDirector() const
{
	return mIntActDirector;
}

void SGameDirector::addItem(CItem *_item)
{
	mItemDirector->addItem(_item);
}

Vec2 SGameDirector::getRandomPos() const
{
	return mRTileDrawer->getRandomPos();
}

void SGameDirector::setRTileDrawer(RectTileDrawer *_drawer)
{
	mRTileDrawer = _drawer;
}

Size SGameDirector::getMapSize() const
{
	return mRTileDrawer->getMapSize();
}

bool SGameDirector::collitionMap(const Vec2 &_pos)
{
	Size map = getMapSize();
	if (_pos.x > map.width ||
		_pos.x < 0 || _pos.y < 0 ||
		_pos.y > map.height)
	{
		return true;
	}
	return false;
}

CTile::TileType SGameDirector::getTileTypeAt(const Vec2 &_pos)
{
	return mRTileDrawer->getTileTypeAt(_pos);
}

void SGameDirector::deletePlayerPath()
{
	mPlayer->deletePath();
}

void SGameDirector::saveData() const
{
	UserDefault::getInstance()->setBoolForKey("save", true);

	SFileDirector::writeFile(this);
	mPlayer->saveData();
	mItemDirector->saveData();
	mPlantCollector->saveData();
	mAnimalSpawner->saveData();
}

void SGameDirector::stop()
{
	mStop = true;

}

void SGameDirector::resume()
{
	mStop = false;
}

void SGameDirector::setPlayerMove(const bool &_playerMove)
{
	mIsPlayerMove = _playerMove;
}

bool SGameDirector::isPlayerMove() const
{
	return mIsPlayerMove;
}

void SGameDirector::clear()
{
	delete mMapDirector;
	delete mPlantCollector;
	delete mCraftingDirector;
	delete mRTileDrawer;
	delete mAnimalSpawner;
	delete mItemDirector;

	delete mPlayer;
	mLoading->removeFromParent();
	delete mLoading;
	mLoadingTime = 0.0f;
	delete mDayLabel;
	delete mPause;
	delete mHpBar;
	delete mHungerBar;
	delete mDayOrNight;
	delete mFLayer;
	delete mNightShadow;

	Director::getInstance()->getScheduler()->unscheduleAll();
	SUIDirector::getInstance()->removeAll();
}