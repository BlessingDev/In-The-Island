#include "stdafx.h"

ItemDirector::~ItemDirector()
{
	for (auto iter = mItems.begin(); iter != mItems.end(); iter++)
	{
		delete (*iter);
	}
	for (auto iter = mReserve.begin(); iter != mReserve.end(); iter++)
	{
		delete (*iter);
	}
	mItems.clear();
	mReserve.clear();
}

void ItemDirector::addItem(CItem *_item)
{
	CItem::ItemCode code = _item->getItemCode();
	mItems.push_back(_item);
	switch (code)
	{
	case CItem::ItemCode::kFirePot:
		//STileDirector::addObject(_item);
		break;
	}
}

void ItemDirector::deleteItem(CItem *_item)
{
	mReserve.push_back(_item);
}

void ItemDirector::Update(const float &_dt)
{
	if (!mReserve.empty())
	{
		for (auto iter = mItems.begin(); iter != mItems.end(); iter++)
		{
			CItem *item = (*iter);
			bool chk = false;
			for (auto res = mReserve.begin(); res != mReserve.end(); res++)
			{
				CItem *resItem = (*res);
				if (item == resItem)
				{
					delete resItem;
					mReserve.erase(res);
					chk = true;
					break;
				}
			}
			if (chk)
			{
				mItems.erase(iter);
				break;
			}
		}
	}
	
	for (auto iter = mItems.begin(); iter != mItems.end(); iter++)
	{
		CItem *item = (*iter);
		CItem::ItemCode code = item->getItemCode();

		item->Update(_dt);
		if (SGameDirector::getInstance()->mapSeen(item))
			SGameDirector::getInstance()->getInterActionDirector()->playerItem(item);

		switch (code)
		{
		case CItem::ItemCode::kFirePot:
			if (SInputDirector::getInstance()->isTouching())
			{
				Vec2 touchPos = SInputDirector::getInstance()->getTouchPos();
				if (item->getRect().containsPoint(touchPos))
				{
					SGameDirector::getInstance()->getInterActionDirector()->interactUnit(false, item);
				}
			}
			break;
		}
	}
}

void ItemDirector::saveData() const
{
	SFileDirector::writeFile(mItems);
}