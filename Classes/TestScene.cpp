#include "stdafx.h"

Scene *TestScene::createScene()
{
	Scene *pScene = Scene::create();

	auto UI = UILayer::create();

	auto pLayer = TestScene::create();

	pScene->addChild(UI, 5);

	pScene->addChild(pLayer);

	return pScene;
}

bool TestScene::init()
{	
	if (!CustomLayer::init())
	{
		return false;
	}
	GameSoundDirector::getInstance()->stopBackgroundMusic();
	/*if (!UserDefault::getInstance()->getBoolForKey("save", false))
		SGameDirector::getInstance()->Init(this);
	else
		SGameDirector::getInstance()->InitBySave(this);*/
	SGameDirector::getInstance()->Init(this);

	schedule(schedule_selector(TestScene::Update));

	return true;
}

void TestScene::Update(float dt)
{
	//log("testscene update");
	SGameDirector::getInstance()->Update(dt);
}