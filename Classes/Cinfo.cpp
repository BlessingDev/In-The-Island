#include "stdafx.h"

Scene* Cinfo::createScene()
{
	//!< 씬을 Auto Release 가능하도록 Create 메소드로 만듬
	//!< 씬을 Retain 메소드와 Auto Release 메소드에 등록
	auto scene = Scene::create();

	//!< 씬에 Layer를 생성해서 등록시킴
	auto layer = Cinfo::create();

	//!< 현재 씬 리스트에 등록
	scene->addChild(layer);

	//!< 이 씬에 대한 정보를 반환
	return scene;
}

/**
@brief : 초기화 하는 구문
@param : 없음
*/
bool Cinfo::init()
{
	//!< 최상위 레이어에서 초기화를 시행하고 초기화가 정상적으로 되었는지 확인
	//!< 만약 false 를 하게 되면 정상적이지 않은걸로 판단하고 이하의 구문 실행 안함
	if (!Layer::init())
		return false;

	GameSoundDirector::getInstance()->playMainBGM();
	//!< 화면 사이즈 알아오는 구문
	Size visibleSize = Director::getInstance()->getVisibleSize();
	//!< 화면 중심 위치 알아오는 구문
	Vec2 origin = Director::getInstance()->getVisibleOrigin();

	//!< 이 씬에서 버튼을 사용
	auto closeItem3 = MenuItemImage::create("ui/main/game_start/normal.png",									//!< 기본 이미지 버튼 등록
		"ui/main/game_start/click.png",										//!< 누를시 이미지 버튼 등록
		CC_CALLBACK_1(Cinfo::doPushSceneTran, this));		//!< 콜백 함수 (버튼 누를 시 반응하는 함수) 등록

	auto closeItem4 = MenuItemImage::create("ui/main/credit/normal.png",
		"ui/main/credit/normal.png",
		CC_CALLBACK_1(Cinfo::popup, this));
	CFactory::setScaleTo(Size(90, 90), closeItem4);

	auto closeItem5 = MenuItemImage::create("ui/main/sound/normal.png",
		"ui/main/sound/normal.png", 
		CC_CALLBACK_1(Cinfo::setSound, this));
	CFactory::setScaleTo(Size(90, 90), closeItem5);

	auto closeItem6 = MenuItemImage::create("ui/main/exit/normal.png",
		"ui/main/exit/click.png",
		CC_CALLBACK_1(Cinfo::menuCloseCallback, this));
	CFactory::setScaleTo(Size(90, 90), closeItem6);

	GH::CGHSprite *sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/main/illust.png");
	sprite->autorelease();
	sprite->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	this->addChild(sprite, -1);

	//////!< 버튼 위치 등록
	closeItem3->setPosition(Vec2(D_DESIGN_WIDTH / 2, 240));
	closeItem4->setPosition(Vec2(D_DESIGN_WIDTH - 70, 390));
	closeItem6->setPosition(Vec2(D_DESIGN_WIDTH - 70, 170));
	closeItem5->setPosition(Vec2(D_DESIGN_WIDTH - 70, 280));

	////   //!< 메뉴에 메뉴 버튼을 등록하여 사용 가능하도록
	menu3 = Menu::create(closeItem3, NULL);
	menu4 = Menu::create(closeItem4, NULL);
	menu5 = Menu::create(closeItem5, NULL);
	menu6 = Menu::create(closeItem6, NULL);

	//////!< 메뉴의 위치 생성 (UI 라고 생각하면 됨)
	//////!< ZERO는 위치가 0,0 임 즉 버튼의 현재 위치에 + 하는거라 생각하면 됨 Zero 이므로 0 등록
	menu3->setPosition(Vec2::ZERO);
	menu4->setPosition(Vec2::ZERO);
	menu5->setPosition(Vec2::ZERO);
	menu6->setPosition(Vec2::ZERO);

	//////!< 만든 메뉴들을 이 씬에 등록
	this->addChild(menu3, 3);
	this->addChild(menu4, 4);
	this->addChild(menu5, 5);
	this->addChild(menu6, 6);

	MenuItemImage *story = MenuItemImage::create("ui/main/story/normal.png", "ui/main/story/click.png", [=](Ref *_sender)
	{
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);

		auto scene = PrologueScene::createScene(false);
		Director::getInstance()->replaceScene(scene);
	});
	//story->setZOrder();
	CFactory::setScaleTo(Size(90, 90), story);
	Menu *menu = Menu::create(story, NULL);
	menu->setPosition(Vec2(D_DESIGN_WIDTH - 70, 500));
	this->addChild(menu, 100);

	/*auto sprite = new GH::CGHSprite;
	sprite->initWithFile("rpdlaapdls.png");
	sprite->setScale(0.7f);
	//   //!< 이미지의 위치 생성
	sprite->setPosition(Vec2(400, 430));
	//   //!< 이미지를 이 씬에 등록
	this->addChild(sprite, 0);*/

	sound_off = new GH::CGHSprite;
	sound_off->initWithFile("ui/main/sound/click.png");
	sound_off->autorelease();
	sound_off->setPosition(closeItem5->getPosition());
	sound_off->setVisible(false);
	sound_off->setZOrder(5.0f);
	CFactory::setScaleTo(Size(90, 90), sound_off);
	this->addChild(sound_off);

	pop_bg = new GH::CGHSprite();
	pop_bg->initWithFile("ui/main/credit.png");
	pop_bg->setPosition(Point(Director::getInstance()->getWinSize().width / 2,
		Director::getInstance()->getWinSize().height / 2));//안에 오류뜨면 좌표넣고
	pop_bg->autorelease();
	this->addChild(pop_bg, 99);

	pop_bg->setVisible(false);

	auto listener = EventListenerTouchOneByOne::create();

	listener->onTouchBegan = CC_CALLBACK_2(CustomLayer::onTouchBegan, this);
	listener->onTouchCancelled = CC_CALLBACK_2(CustomLayer::onTouchCancelled, this);
	listener->onTouchEnded = CC_CALLBACK_2(CustomLayer::onTouchEnded, this);
	listener->onTouchMoved = CC_CALLBACK_2(CustomLayer::onTouchMoved, this);

	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

	schedule(schedule_selector(Cinfo::Update), 0.0f);

	return true;
}



void Cinfo::doPushSceneTran(Object* pSender)
{
	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
	Scene* pScene = nullptr;
	if (UserDefault::getInstance()->getBoolForKey("save", false))
		pScene = TestScene::createScene();
	else
		pScene = PrologueScene::createScene();
	Director::getInstance()->replaceScene(pScene);
}

void Cinfo::popup(Ref *sender)
{
	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);

	pop_bg->setVisible(true);

	menu3->setEnabled(false);
	menu4->setEnabled(false);
	menu5->setEnabled(false);
	menu6->setEnabled(false);
}

void Cinfo::popvisible(Ref *sender)
{
	pop_bg->setVisible(false);

	menu3->setEnabled(true);
	menu4->setEnabled(true);
	menu5->setEnabled(true);
	menu6->setEnabled(true);
}

void Cinfo::setSound(Ref *_sender)
{
	sound_off->setVisible(!sound_off->isVisible());
	GameSoundDirector::getInstance()->setSoundOnOff();
}

void Cinfo::Update(float dt)
{
	if (pop_bg->isVisible())
	{
		if (SInputDirector::getInstance()->isTouching())
		{
			GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);

			popvisible(nullptr);
		}
	}
}

/**
@brief : 메뉴 누르면 만들어지는 버튼 함수 생성
*/
void Cinfo::menuCloseCallback(Ref* pSender)
{
	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);

	//!< 만약 플랫폼이 윈도우 관련 일경우 (pc 제외)
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WP8) || (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT)
	//!< 메시지 박스 출력 하고 반환
	MessageBox("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
	return;
#endif

	//!< 시퀸스 종료
	Director::getInstance()->end();

	//!< ios 일 경우
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	//!< 종료
	exit(0);
#endif
}