#include "stdafx.h"

CustomLayer::~CustomLayer()
{
	SInputDirector::getInstance()->setTouching(false);
}


void CustomLayer::onKeyPressed(EventKeyboard::KeyCode eCode)
{
	SInputDirector::getInstance()->pressKeyCode(eCode);
}

void CustomLayer::onKeyReleased(EventKeyboard::KeyCode eCode)
{
	SInputDirector::getInstance()->releaseKeyCode(eCode);
}

bool CustomLayer::onTouchBegan(Touch *pTouch, Event *unused_event)
{
	SInputDirector::getInstance()->setTouching(true);
	SInputDirector::getInstance()->setStartPos(pTouch->getLocation());
	SInputDirector::getInstance()->setTouchPos(pTouch->getLocation());
	return true;
}

void CustomLayer::onTouchCancelled(Touch *pTouch, Event *unused_event)
{
	SInputDirector::getInstance()->setTouching(false);
}

void CustomLayer::onTouchEnded(Touch *pTouch, Event *unused_event)
{
	SInputDirector::getInstance()->setTouching(false);
	SInputDirector::getInstance()->setTouchPos(pTouch->getLocation());
}

void CustomLayer::onTouchMoved(Touch *pTouch, Event *unused_event)
{
	SInputDirector::getInstance()->setTouchPos(pTouch->getLocation());
}