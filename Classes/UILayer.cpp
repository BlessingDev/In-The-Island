#include "stdafx.h"

bool UILayer::init()
{
	if (!CustomLayer::init())
	{
		return false;
	}

	SGameDirector::getInstance()->InitUI(this);


	auto pListener = EventListenerTouchOneByOne::create();
	pListener->onTouchBegan = CC_CALLBACK_2(CustomLayer::onTouchBegan, this);
	pListener->onTouchCancelled = CC_CALLBACK_2(CustomLayer::onTouchCancelled, this);
	pListener->onTouchEnded = CC_CALLBACK_2(CustomLayer::onTouchEnded, this);
	pListener->onTouchMoved = CC_CALLBACK_2(CustomLayer::onTouchMoved, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(pListener, this);

	schedule(schedule_selector(UILayer::Update));

	return true;
}

void UILayer::Update(float dt)
{
	SUIDirector::getInstance()->Update(dt);
}