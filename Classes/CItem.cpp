#include "stdafx.h"

CItem::CItem(ItemCode _code)
	: CFreeObject(ObjectType::Item), mCode(_code)
{

}

void CItem::Update(const float &dt)
{
	CUnit::Update(dt);
}

CItem::ItemCode CItem::getItemCode() const
{
	return mCode;
}