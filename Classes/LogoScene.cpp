#include "stdafx.h"

Scene *LogoScene::createScene()
{
	Scene *pScene = Scene::create();

	auto pLayer = LogoScene::create();

	pScene->addChild(pLayer);

	return pScene;
}

bool LogoScene::init()
{
	if (!CustomLayer::init())
	{
		return false;
	}

	Sprite *pSchool = Sprite::create("logo/school_logo.png");
	pSchool->setAnchorPoint(Vec2::ZERO);
	pSchool->setOpacity(0);
	this->addChild(pSchool);

	FiniteTimeAction *pFadeIn = FadeIn::create(1.0f);
	FiniteTimeAction *pDelay = DelayTime::create(1.5f);
	FiniteTimeAction *pFadeOut = FadeOut::create(1.0f);

	Action *pSeq = Sequence::create(pFadeIn, pDelay, pFadeOut, NULL);

	pSchool->runAction(pSeq);

	Sprite *pTeam = Sprite::create("logo/team_logo.png");
	pTeam->setAnchorPoint(Vec2::ZERO);
	pTeam->setOpacity(0);
	this->addChild(pTeam);

	FiniteTimeAction *pForDel = DelayTime::create(3.5f);
	pFadeIn = FadeIn::create(1.0f);
	pDelay = DelayTime::create(1.5f);
	pFadeOut = FadeOut::create(1.0f);

	pSeq = Sequence::create(pForDel, pFadeIn, pDelay, pFadeOut, NULL);
	pTeam->runAction(pSeq);

	scheduleOnce(schedule_selector(LogoScene::changeScene), 7.0f);

	return true;
}

void LogoScene::changeScene(float dt)
{
	auto pLayer = TestScene::createScene();
	Director::getInstance()->replaceScene(pLayer);
}