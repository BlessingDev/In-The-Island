#include "stdafx.h"

CInventory::CInventory()
	: m_eCode(CItem::ItemCode::kNone), mTouchedQuickonItem(nullptr)
{
	for (int i = 0; i < 3; i++)
	{
		m_vQuickOn[i] = nullptr;

		mQuickOnSprite[i] = nullptr;
	}
	for (int i = 0; i < MAX_ITEM_CODE; i++)
	{
		m_vItems.push_back(nullptr);
	}
}

CInventory::~CInventory()
{
	for (auto iter = m_vItems.begin(); iter != m_vItems.end(); iter++)
	{
		delete (*iter);
	}
	m_vItems.clear();
	for (int i = 0; i < 3; i++)
	{
		delete m_vQuickOn[i];
		mQuickOnSprite[i]->removeFromParent();
		delete mQuickOnSprite[i];
	}
}

void CInventory::Update(const float &_dt)
{
	for (auto iter = m_vItems.begin(); iter != m_vItems.end(); iter++)
	{
		CItem *item = (*iter);
		if (item)
		{
			item->Update(_dt);
			CEnvironmentItem *eItem = dynamic_cast<CEnvironmentItem*>(item);
			if (eItem)
			{
				if (eItem->getNum() == 0)
				{
					delete eItem;
					(*iter) = nullptr;
				}
			}
		}
	}
	for (auto iter = mQuickonItems.begin(); iter != mQuickonItems.end(); iter++)
	{
		CItem *item = (*iter);
		if (item)
			item->Update(_dt);
	}
	for (int i = 0; i < 3; i++)
	{
		if (m_vQuickOn[i])
			m_vQuickOn[i]->Update(_dt);
	}
}

void CInventory::initSelect()
{
	m_eCode = CItem::ItemCode::kNone;
}

void CInventory::initQuickOn(Layer *_layer)
{
	Vec2 pos = Vec2(D_DESIGN_WIDTH - 36, 500);
	for (int i = 0; i < 3; i++)
	{
		Fan::CUIButton *button = new Fan::CUIButton("ui/ingame/quickon/", false, CC_CALLBACK_1(CInventory::quickOnButtonTouched, this), true, [=](Fan::CGameObject* _object){}, [=](Fan::CGameObject* _object){});
		button->Init();
		button->setPosition(pos);
		button->addChild(_layer);
		//SUIDirector::getInstance()->addUIOnTopLayer(button);

		m_vQuickOn[i] = button;

		GH::CGHSprite *sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/ingame/quickon/click.png");
		sprite->setPosition(pos);
		sprite->setZOrder(-1);
		_layer->addChild(sprite);

		mQuickOnSprite[i] = sprite;

		pos.y -= 72;
	}
}

void CInventory::addItem(CItem::ItemCode eCode)
{
	if (eCode)
	{
		if (!m_vItems[(int)eCode - 1])
		{
			m_vItems[(int)eCode - 1] = CFactory::getInstance()->makeIconItemByType(eCode, this);
		}
		CEnvironmentItem *eItem = dynamic_cast<CEnvironmentItem*>(m_vItems[(int)eCode - 1]);
		if (eItem)
		{
			eItem->addNum();
		}
	}
}

void CInventory::addItem(CItem *_item)
{
	CItem::ItemCode code = _item->getItemCode();
	if (code)
	{
		if (m_vItems[(int)code - 1])
		{
			m_vItems[(int)code - 1] = _item;
		}
	}
}

void CInventory::addQuickon(CItem *_item, const int &_idx)
{
	CItem::ItemCode code = _item->getItemCode();
	if (code)
	{
		mQuickonItems[_idx] = _item;
	}
}

void CInventory::minItem(CItem::ItemCode eCode)
{
	if (!m_vItems[(int)eCode - 1])
	{
		return;
	}
	CEnvironmentItem *pItem = dynamic_cast<CEnvironmentItem*>(m_vItems[(int)eCode - 1]);
	if (pItem)
		pItem->MinNum();
	else
	{
		switch (m_vItems[(int)eCode - 1]->getItemCode())
		{
		case CItem::ItemCode::kFirePot:
			delete m_vItems[(int)eCode - 1];
			m_vItems[(int)eCode - 1] = nullptr;
			break;
		}
	}
}

void CInventory::showEquip(Fan::CUIPopup *pUI)
{
	CUIInventoryPopup *pIUI = (CUIInventoryPopup*)pUI;
	for (int i = CItem::ItemCode::kCrub; i <= CItem::ItemCode::kTrap; i++)
	{
		pIUI->addItem(m_vItems[i - 1]);
	}
}

void CInventory::showConsume(Fan::CUIPopup *pUI)
{
	CUIInventoryPopup *pIUI = (CUIInventoryPopup*)pUI;
	for (int i = CItem::ItemCode::kFig; i <= CItem::ItemCode::kRoastenFish; i++)
	{
		pIUI->addItem(m_vItems[i - 1]);
	}
}

void CInventory::showEtc(Fan::CUIPopup *pUI)
{
	CUIInventoryPopup *pIUI = (CUIInventoryPopup*)pUI;
	for (int i = CItem::ItemCode::kBambooTrunk; i <= CItem::ItemCode::kStraw; i++)
	{
		pIUI->addItem(m_vItems[i - 1]);
	}
}

void CInventory::showCraft(Fan::CUIPopup *_popup)
{
	CUIInventoryPopup *pIUI = (CUIInventoryPopup*)_popup;
	for (int i = CItem::ItemCode::kCrub; i <= CItem::ItemCode::kTrap; i++)
	{
		pIUI->addItem(CFactory::getInstance()->makeIconItemByType((CItem::ItemCode)i, this));
	}
}

bool CInventory::isExist(CItem::ItemCode eCode)
{
	if (eCode<CItem::ItemCode::kNone || eCode>MAX_ITEM_CODE)
		return false;
	return m_vItems[(int)eCode - 1];
}

bool CInventory::isExist(CItem::ItemCode _code, const int &_num)
{
	if (!isExist(_code))
		return false;
	else
	{
		CEnvironmentItem *eItem = dynamic_cast<CEnvironmentItem*>(m_vItems[_code - 1]);
		if (eItem)
		{
			if (eItem->getNum() >= _num)
				return true;
		}
	}
	return false;
}

void CInventory::itemTouched(Fan::CGameObject *__object)
{
	CItem *item = (CItem*)__object;
	m_eCode = item->getItemCode();
}

void CInventory::quickOnTouched(Fan::CGameObject *_object)
{
	CItem *tItem = dynamic_cast<CItem*>(_object);
	if (tItem)
	{
		mTouchedQuickonItem = tItem;
		if (m_eCode)
		{
			CItem *item = CFactory::getInstance()->makeIconItemByType(m_eCode, this);
			item->setPosition(_object->getPosition());
			item->addChild(tItem->getNode());
			mQuickonItems.push_back(item);
			for (auto iter = mQuickonItems.begin(); iter != mQuickonItems.end(); iter++)
			{
				if ((*iter) == tItem)
				{
					mQuickonItems.erase(iter);
					break;
				}
			}
			delete tItem;
		}
		else
		{
			SGameDirector::getInstance()->getInterActionDirector()->interactItem(tItem->getItemCode());
		}
	}
}

void CInventory::quickOnButtonTouched(Fan::CGameObject *_object)
{
	SGameDirector::getInstance()->deletePlayerPath();
	_object->setZOrder(-1.0f);

	Fan::CUnit *unit = dynamic_cast<Fan::CUnit*>(_object);

	if (!mTouchedQuickonItem)
	{
		if (m_eCode)
		{
			CItem *item = CFactory::getInstance()->makeIconItemByType(m_eCode, this, true);
			item->setPosition(_object->getPosition());
			if (unit)
			{
				item->addChild(unit->getNode());
				mQuickonItems.push_back(item);
			}
			else
			{
				delete item;
			}
		}
	}

	for (int i = 0; i < 3; i++)
	{
		if (_object->getPosition() == mQuickOnSprite[i]->getPosition())
			mQuickOnSprite[i]->setZOrder(1.0f);
		else
			mQuickOnSprite[i]->setZOrder(-1.0f);
		if (_object != m_vQuickOn[i])
			m_vQuickOn[i]->setZOrder(1.0f);
	}
}

CItem::ItemCode CInventory::getSelectedItem() const
{
	return m_eCode;
}

bool CInventory::craft(const CCraftInfo &_info)
{
	/*for (int i = 0; i < _info.getSize(); i++)
	{
		CItem::ItemCode code = _info.getItemTypeOnIndex(i);
		if (isExist(code))
		{
			int num = _info.getNumOnIndex(i);
			CEnvironmentItem *eItem = dynamic_cast<CEnvironmentItem*>(m_vItems[(int)code - 1]);
			if (eItem->getNum() < num)
				return false;
		}
		else
			return false;
	}
	for (int i = 0; i < _info.getSize(); i++)
	{
		CItem::ItemCode code = _info.getItemTypeOnIndex(i);
		int num = _info.getNumOnIndex(i);
		for (int j = 0; j < num; j++)
			minItem(code);
	}*/
	addItem(_info.getTarget());
	return true;
}

void CInventory::saveData() const
{
	SFileDirector::writeInventory(m_vItems, mQuickonItems);
}