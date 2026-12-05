/*
@작성자 : 박준호
@작성일 : 2014.12.20
@수정 목록 :

*/
#include "stdafx.h"

IconItem::IconItem(CItem::ItemCode code)
	: _button(nullptr), CItem(code)
{

}

void IconItem::initButton(const bool &__isQuick, CInventory *_inventory)
{
	if (__isQuick)
	{
		_button = new Fan::CUIButton(this, nullptr, CC_CALLBACK_1(CInventory::quickOnTouched, _inventory), [=](Fan::CGameObject* _object){}, [=](Fan::CGameObject* _object){});
	}
	else
	{
		_button = new Fan::CUIButton(this, nullptr, CC_CALLBACK_1(CInventory::itemTouched, _inventory), [=](Fan::CGameObject* _object){}, [=](Fan::CGameObject* _object){});
	}
	_button->setRelated(this);
}

void IconItem::Update(const float &dt)
{
	CFreeObject::Update(dt);
	if (_button)
		_button->Update(dt);
}