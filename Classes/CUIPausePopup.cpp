#include "stdafx.h"

CUIPausePopup::CUIPausePopup()
	: CUIPopup(true), mSprite(nullptr), mContinue(nullptr), mSound(nullptr), mExit(nullptr)
{

}

CUIPausePopup::~CUIPausePopup()
{
	removePopup();
}

Fan::CRect CUIPausePopup::getRect() const
{
	return Fan::CRect::makeRect(mSprite);
}

void CUIPausePopup::Init()
{

}

void CUIPausePopup::createPopup()
{
	CUIPopup::createPopup();

	mContinue = new Fan::CUIButton("ui/popup/pause_popup/continue/", true, [=](Fan::CGameObject *_object)
	{
		SGameDirector::getInstance()->resume();
		SUIDirector::getInstance()->popLayerAndCleanup(true);
		SUIDirector::getInstance()->setActiveOnLayer(true, 2);
	}, true, [](Fan::CGameObject*){}, [](Fan::CGameObject*){});
	mContinue->Init();
	mContinue->setPosition(Vec2(200, D_DESIGN_HEIGHT / 2));
	mContinue->setZOrder(10.0f);
	CFactory::setScaleTo(Size(300, 300), mContinue);
	mContinue->addChild(m_pLayer);
	
	mExit = new Fan::CUIButton("ui/popup/pause_popup/exit/", true, [=](Fan::CGameObject *_object)
	{
		SUIDirector::getInstance()->popLayerAndCleanup(true);
		auto scene = Cinfo::createScene();
		Director::getInstance()->replaceScene(scene);
		SGameDirector::getInstance()->clear();
	}, true, [](Fan::CGameObject*){}, [](Fan::CGameObject*){});
	mExit->Init();
	mExit->setPosition(Vec2(600, D_DESIGN_HEIGHT / 2));
	mExit->setZOrder(10.0f);
	CFactory::setScaleTo(Size(300, 300), mExit);
	mExit->addChild(m_pLayer);

	mSprite = new GH::CGHSprite;
	mSprite->initWithFile("ui/popup/pause_popup/sound/click.png");
	mSprite->setZOrder(15.0f);
	mSprite->setVisible(false);
	CFactory::setScaleTo(Size(300, 300), mSprite);
	m_pLayer->addChild(mSprite);

	GH::CGHSprite *sprite = mSprite;

	mSound = new Fan::CUIButton("ui/popup/pause_popup/sound/", false, [=](Fan::CGameObject *_object)
	{
		sprite->setVisible(!mSprite->isVisible());
		GameSoundDirector::getInstance()->setSoundOnOff();
	}, true, [](Fan::CGameObject*){}, [](Fan::CGameObject*){});
	mSound->Init();
	mSound->setPosition(Vec2(1000, D_DESIGN_HEIGHT / 2));
	CFactory::setScaleTo(Size(300, 300), mSound);
	mSound->setZOrder(10.0f);
	mSound->addChild(m_pLayer);
	mSprite->setPosition(mSound->getPosition());
}

void CUIPausePopup::removePopup()
{
	//mSprite->removeFromParentAndCleanup(true);
	//delete mSprite;

	delete mContinue;
	delete mSound;
	delete mExit;
}

void CUIPausePopup::Update(const float &dt)
{
	mContinue->Update(dt);
	mExit->Update(dt);
	mSound->Update(dt);
}