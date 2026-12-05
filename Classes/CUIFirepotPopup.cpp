#include "stdafx.h"

void CUIFirepotPopup::Init()
{

}

CUIFirepotPopup::CUIFirepotPopup()
	: CUIPopup(true), mSprite(nullptr), mInteract(nullptr), mSave(nullptr), mExit(nullptr)
{

}

CUIFirepotPopup::~CUIFirepotPopup()
{
	removePopup();
}

void CUIFirepotPopup::createPopup()
{
	CUIPopup::createPopup();

	mSprite = new GH::CGHSprite;
	mSprite->initWithFile("ui/popup/firepot_popup/background.png");
	mSprite->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	mSprite->setZOrder(1000.0f);
	addSprite(mSprite);

	mInteract = new Fan::CUIButton("ui/popup/firepot_popup/interact/", false, [=](Fan::CGameObject *_object)
	{

	});
	mInteract->Init();
	mInteract->setPosition(Vec2(120, 50));
	mInteract->setZOrder(5.0f);
	mInteract->addChild(mSprite);

	mSave = new Fan::CUIButton("ui/popup/firepot_popup/save/", false, [=](Fan::CGameObject *_object)
	{
		SGameDirector::getInstance()->saveData();
	});
	mSave->Init();
	mSave->setPosition(Vec2(240, 50));
	mSave->setZOrder(5.0f);
	mSave->addChild(mSprite);

	mExit = new Fan::CUIButton("ui/popup/inventory_popup/exit/", false, [=](Fan::CGameObject *_object)
	{
		SUIDirector::getInstance()->popLayerAndCleanup(true);
		SUIDirector::getInstance()->setActiveOnLayer(true, 2);
	});
	mExit->Init();
	mExit->setPosition(Vec2(mSprite->getContentSize().width, mSprite->getContentSize().height));
	mExit->setZOrder(5.0f);
	mExit->addChild(mSprite);
}

void CUIFirepotPopup::removePopup()
{
	delete mInteract;
	delete mSave;
	delete mExit;
}

void CUIFirepotPopup::Update(const float &dt)
{
	SGameDirector::getInstance()->deletePlayerPath();
	mInteract->Update(dt);
	mSave->Update(dt);
	mExit->Update(dt);
}

Fan::CRect CUIFirepotPopup::getRect() const
{
	return Fan::CRect::makeRect(mSprite);
}