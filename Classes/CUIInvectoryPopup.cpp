#include "stdafx.h"

Fan::CRect CUIInventoryPopup::getRect() const
{
	return Fan::CRect::makeRect(m_pSprite);
}

void CUIInventoryPopup::createPopup()
{
	CUIPopup::createPopup();

	setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	m_pSprite = new GH::CGHSprite;
	m_pSprite->initWithFile("ui/popup/inventory_popup/background.png");
	addSprite(m_pSprite);

	m_pEquipSprite = new GH::CGHSprite;
	m_pEquipSprite->initWithFile("ui/popup/inventory_popup/equip/click.png");
	m_pEquipSprite->setPosition(Vec2(82, 400));
	m_pEquipSprite->setZOrder(1.0f);
	m_pSprite->addChild(m_pEquipSprite);

	m_pEquipItem = new Fan::CUIButton("ui/popup/inventory_popup/equip/", true, std::bind(&CUIInventoryPopup::equipTouched, this, std::placeholders::_1), true, [](Fan::CGameObject*){});
	m_pEquipItem->Init();
	m_pEquipItem->setPosition(Vec2(82, 400));
	m_pEquipItem->setZOrder(2.0f);
	m_pEquipItem->addChild(m_pSprite);

	m_pConsumeSprite = new GH::CGHSprite;
	m_pConsumeSprite->initWithFile("ui/popup/inventory_popup/consume/click.png");
	m_pConsumeSprite->setPosition(Vec2(158, 400));
	m_pConsumeSprite->setZOrder(1.0f);
	m_pSprite->addChild(m_pConsumeSprite);

	m_pConsumption = new Fan::CUIButton("ui/popup/inventory_popup/consume/", true, std::bind(&CUIInventoryPopup::consumeTouched, this, std::placeholders::_1), true, [](Fan::CGameObject*){});
	m_pConsumption->Init();
	m_pConsumption->setPosition(Vec2(158, 400));
	m_pConsumption->setZOrder(2.0f);
	m_pConsumption->addChild(m_pSprite);

	m_pEtcSprite = new GH::CGHSprite;
	m_pEtcSprite->initWithFile("ui/popup/inventory_popup/etc/click.png");
	m_pEtcSprite->setPosition(Vec2(234, 400));
	m_pEtcSprite->setZOrder(1.0f);
	m_pSprite->addChild(m_pEtcSprite);

	m_pEtc = new Fan::CUIButton("ui/popup/inventory_popup/etc/", true, std::bind(&CUIInventoryPopup::etcTouched, this, std::placeholders::_1), true, [](Fan::CGameObject*){});
	m_pEtc->Init();
	m_pEtc->setPosition(Vec2(234, 400));
	m_pEtc->setZOrder(2.0f);
	m_pEtc->addChild(m_pSprite);

	m_pCraftSprite = new GH::CGHSprite;
	m_pCraftSprite->initWithFile("ui/popup/inventory_popup/craft/click.png");
	m_pCraftSprite->setPosition(Vec2(310, 400));
	m_pSprite->addChild(m_pCraftSprite, 1.0f);

	m_pCraft = new Fan::CUIButton("ui/popup/inventory_popup/craft/", true, std::bind(&CUIInventoryPopup::craftTouched, this, std::placeholders::_1), true, [](Fan::CGameObject*){});
	m_pCraft->Init();
	m_pCraft->setPosition(Vec2(310, 400));
	m_pCraft->setZOrder(2.0f);
	m_pCraft->addChild(m_pSprite);

	mExit = new Fan::CUIButton("ui/popup/inventory_popup/exit/", false, CC_CALLBACK_1(SGameDirector::InventoryExit, SGameDirector::getInstance()), true, [](Fan::CGameObject*){});
	mExit->Init();
	mExit->setRelated(this);
	mExit->setPosition(Vec2(m_pSprite->getPositionX() + m_pSprite->getContentSize().width, m_pSprite->getPositionY() + m_pSprite->getContentSize().height));
	mExit->setZOrder(5);
	mExit->addChild(m_pSprite);

	mExplain = new GH::CGHSprite;
	mExplain->initWithFile("ui/popup/inventory_popup/items/None/explain.png");
	mExplain->setPosition(Vec2(600, 300)); 
	m_pSprite->addChild(mExplain);

	CInventory *inven = mPlayer->getInventory();

	mUse = new Fan::CUIButton("ui/popup/inventory_popup/use/", false, [=](Fan::CGameObject *_object)
	{
		CItem::ItemCode code = inven->getSelectedItem();
		inven->minItem(code);
		SGameDirector::getInstance()->getInterActionDirector()->interactItem(code);
	}, true, [](Fan::CGameObject*){});
	mUse->Init();
	mUse->setPosition(Vec2(600, 140));
	mUse->setZOrder(5.0f);
	mUse->addChild(m_pSprite);
	mUse->setVisible(false);


	mThrow = new Fan::CUIButton("ui/popup/inventory_popup/trash/", false, [=](Fan::CGameObject *_object)
	{
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
		CItem::ItemCode code = inven->getSelectedItem();
		inven->minItem(code);
	}, true, [](Fan::CGameObject*){});
	mThrow->Init();
	mThrow->setPosition(Vec2(600, 70));
	mThrow->setZOrder(5.0f);
	mThrow->addChild(m_pSprite);
	mThrow->setVisible(false);

	mNoneUse = new Fan::CUIButton("ui/popup/inventory_popup/use_none/", false);
	mNoneUse->Init();
	mNoneUse->setPosition(mUse->getPosition());
	mNoneUse->setZOrder(5.0f);
	mNoneUse->addChild(m_pSprite);

	mNoneThrow = new Fan::CUIButton("ui/popup/inventory_popup/trash_none/", false);
	mNoneThrow->Init();
	mNoneThrow->setPosition(mThrow->getPosition());
	mNoneThrow->setZOrder(5.0f);
	mNoneThrow->addChild(m_pSprite);

	mCraftBackground = new GH::CGHSprite;
	mCraftBackground->initWithFile("ui/popup/inventory_popup/craft_background.png");
	mCraftBackground->setPosition(Vec2(540, 230));
	mCraftBackground->setVisible(false);
	m_pSprite->addChild(mCraftBackground);

	mCraft = new Fan::CUIButton("ui/popup/inventory_popup/do_craft/", false, [=](Fan::CGameObject *_object)
	{
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
		CCraftInfo info = SGameDirector::getInstance()->getCraftingDirector()->getInfo(inven->getSelectedItem());
		inven->craft(info);
	}, true, [](Fan::CGameObject*){});
	mCraft->Init();
	mCraft->setPosition(Vec2(540, 110));
	mCraft->setZOrder(5.0f);
	mCraft->setActive(false);
	mCraft->setVisible(false);
	mCraft->addChild(m_pSprite);

	mCraftExplain = CFactory::getInstance()->makeItemExplainByType(CItem::ItemCode::kNone, true);
	mCraftExplain->setPosition(Vec2(180, 210));
	mCraftBackground->addChild(mCraftExplain);

	mCraftItem = new GH::CGHSprite;
	mCraftItem->initWithFile("ui/popup/inventory_popup/item.png");
	mCraftItem->setPosition(Vec2(180, 300));
	mCraftBackground->addChild(mCraftItem);

	Vec2 pos = Vec2(90, 120);
	for (int i = 0; i < 3; i++, pos.x += 85)
	{
		mNeededItem[i] = new GH::CGHSprite;
		mNeededItem[i]->initWithFile("ui/popup/inventory_popup/needed_item.png");
		mNeededItem[i]->setPosition(pos);
		mCraftBackground->addChild(mNeededItem[i]);
		mNeededItems[i] = nullptr;
	}


	for (int i = 0; i < m_cMaxTile.x; i++)
	{
		for (int j = 0; j < m_cMaxTile.y; j++)
		{
			GH::CGHSprite *sprite = new GH::CGHSprite;
			sprite->initWithFile("ui/popup/inventory_popup/item.png");
			Vec2 pos = Vec2(m_cItemSize.width*i, m_cItemSize.height*j) + m_cBasePos;
			pos.y = m_pSprite->getContentSize().height - pos.y;
			sprite->setPosition(pos);
			m_pSprite->addChild(sprite, 1);
		}
	}
}

void CUIInventoryPopup::removePopup()
{
	mPlayer->getInventory()->initSelect();
	SUIDirector::getInstance()->setActiveOnLayer(true, 2);
}

void CUIInventoryPopup::addItem(CItem *pItem)
{
	if (pItem)
	{
		if (m_cTIlePos.x >= m_cMaxTile.x)
		{
			m_cTIlePos.x = 0;
			m_cTIlePos.y++;
		}

		Vec2 cPos = Vec2(m_cItemSize.width*m_cTIlePos.x, m_cItemSize.height*m_cTIlePos.y) + m_cBasePos;
		cPos.y = m_pSprite->getContentSize().height - cPos.y;

		pItem->setPosition(cPos);
		pItem->addChild(m_pSprite);
		m_vItems.push_back(pItem);

		m_cTIlePos.x++;
	}
}

void CUIInventoryPopup::initItems(const bool &_cleanup)
{
	m_cTIlePos = Vec2::ZERO;

	for (int i = 0; i < m_vItems.size(); i++)
	{
		m_vItems[i]->removeFromParent();
		if (_cleanup)
			delete m_vItems[i];
	}
	m_vItems.clear();
}

void CUIInventoryPopup::Update(const float &dt)
{
	CUnit::Update(dt);
	mUse->Update(dt);
	mThrow->Update(dt);
	mNoneUse->Update(dt);
	mNoneThrow->Update(dt);
	m_pEquipItem->Update(dt);
	m_pConsumption->Update(dt);
	m_pEtc->Update(dt);
	m_pCraft->Update(dt);
	mExit->Update(dt);
	mCraft->Update(dt);
	CItem::ItemCode code = mPlayer->getInventory()->getSelectedItem();
	if (code != mExplainCode)
	{
		mExplainCode = code;
		if (!mIsCraft)
		{
			mExplain->removeFromParentAndCleanup(true);
			delete mExplain;

			mExplain = CFactory::getInstance()->makeItemExplainByType(code, false);
			mExplain->setPosition(Vec2(600, 300));
			m_pSprite->addChild(mExplain);

			CInventory *inven = mPlayer->getInventory();

			mUse->setVisible(true);
			mThrow->setVisible(true);

			mNoneUse->setVisible(false);
			mNoneThrow->setVisible(false);
		}
		else
		{
			mCraftExplain->removeFromParentAndCleanup(true);
			delete mCraftExplain;

			mCraftExplain = CFactory::getInstance()->makeItemExplainByType(code, true);
			mCraftExplain->setPosition(Vec2(180, 210));
			mCraftBackground->addChild(mCraftExplain);

			for (int i = 0; i < 3; i++)
			{
				if (mNeededItems[i])
				{
					delete mNeededItems[i];
					mNeededItems[i] = nullptr;
				}
			}

			CCraftInfo info = SGameDirector::getInstance()->getCraftingDirector()->getInfo(code);
			Vec2 pos = Vec2(90, 120);
			for (int i = 0; i < 2; i++)
			{
				code = info.getItemTypeOnIndex(i);
				int num = info.getNumOnIndex(i);
				if (code)
				{
					CEnvironmentItem *item = (CEnvironmentItem*)CFactory::getInstance()->makeIconItemByType(code, mPlayer->getInventory());
					if (item)
					{
						for (int i = 0; i < num; i++)
							item->addNum();
						item->setPosition(pos);
						item->addChild(mCraftBackground);
						if (!mPlayer->getInventory()->isExist(code, num))
							item->setLabelRed();
						pos.x += 85;

						mNeededItems[i] = item;
					}
				}
			}
		}
	}
	for (int i = 0; i < 3; i++)
	{
		if (mNeededItems[i])
			mNeededItems[i]->Update(dt);
	}
	for (auto iter = m_vItems.begin(); iter != m_vItems.end(); iter++)
	{
		if (mIsCraft)
			(*iter)->Update(dt);
		else
		{
			CItem::ItemCode code = (*iter)->getItemCode();
			if (!mPlayer->getInventory()->isExist(code))
			{
				m_vItems.erase(iter);
				break;
			}
		}
	}
}

void CUIInventoryPopup::equipTouched(Fan::CGameObject *pUI)
{
	if (mIsCraft)
	{
		mIsCraft = false;
		mExplain->setVisible(true);
		mUse->setVisible(true);
		mThrow->setVisible(true);

		mUse->setActive(true);
		mThrow->setVisible(true);

		mCraftBackground->setVisible(false);
		mCraft->setVisible(false);

		mCraft->setActive(false);
		for (int i = 0; i < 3; i++)
		{
			if (mNeededItems[i])
			{
				delete mNeededItems[i];
				mNeededItems[i] = nullptr;
			}
		}
		initItems(true);
	}
	else
		initItems(false);

	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
	mUse->setVisible(false);
	mThrow->setVisible(false);

	mNoneUse->setVisible(true);
	mNoneThrow->setVisible(true);

	mExplainCode = CItem::ItemCode::kNone;

	mPlayer->getInventory()->showEquip(this);
	mPlayer->getInventory()->initSelect();

	m_pEquipItem->setZOrder(-1);

	m_pConsumption->setZOrder(2);
	m_pEtc->setZOrder(2);
	m_pCraft->setZOrder(2);
}

void CUIInventoryPopup::consumeTouched(Fan::CGameObject *pUI)
{
	if (mIsCraft)
	{
		mIsCraft = false;
		mExplain->setVisible(true);
		mUse->setVisible(true);
		mThrow->setVisible(true);

		mUse->setActive(true);
		mThrow->setVisible(true);

		mCraftBackground->setVisible(false);
		mCraft->setVisible(false);

		mCraft->setActive(false);
		for (int i = 0; i < 3; i++)
		{
			if (mNeededItems[i])
			{
				delete mNeededItems[i];
				mNeededItems[i] = nullptr;
			}
		}
		initItems(true);
	}
	else
		initItems(false);

	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
	mUse->setVisible(false);
	mThrow->setVisible(false);

	mNoneUse->setVisible(true);
	mNoneThrow->setVisible(true);

	mExplainCode = CItem::ItemCode::kNone;

	mPlayer->getInventory()->showConsume(this);
	mPlayer->getInventory()->initSelect();


	m_pEquipItem->setZOrder(2);

	m_pConsumption->setZOrder(-1);

	m_pEtc->setZOrder(2);
	m_pCraft->setZOrder(2);
}

void CUIInventoryPopup::etcTouched(Fan::CGameObject *pUI)
{
	if (mIsCraft)
	{
		mIsCraft = false;
		mExplain->setVisible(true);
		mUse->setVisible(true);
		mThrow->setVisible(true);

		mUse->setActive(true);
		mThrow->setVisible(true);

		mCraftBackground->setVisible(false);
		mCraft->setVisible(false);

		mCraft->setActive(false);
		for (int i = 0; i < 3; i++)
		{
			if (mNeededItems[i])
			{
				delete mNeededItems[i];
				mNeededItems[i] = nullptr;
			}
		}
		initItems(true);
	}
	else
		initItems(false);

	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
	mUse->setVisible(false);
	mThrow->setVisible(false);

	mNoneUse->setVisible(true);
	mNoneThrow->setVisible(true);

	mExplainCode = CItem::ItemCode::kNone;

	mPlayer->getInventory()->showEtc(this);
	mPlayer->getInventory()->initSelect();

	m_pEquipItem->setZOrder(2);
	m_pConsumption->setZOrder(2);

	m_pEtc->setZOrder(-1);

	m_pCraft->setZOrder(2);
}

void CUIInventoryPopup::craftTouched(Fan::CGameObject *pUI)
{
	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/touch.mp3", true);
	mIsCraft = true;
	initItems(false);
	mPlayer->getInventory()->showCraft(this);
	mPlayer->getInventory()->initSelect();

	mExplain->setVisible(false);
	mUse->setVisible(false);
	mThrow->setVisible(false);
	mNoneUse->setVisible(false);
	mNoneThrow->setVisible(false);

	mUse->setActive(false);
	mThrow->setActive(false);

	mCraftBackground->setVisible(true);
	mCraft->setVisible(true);

	mCraft->setActive(true);

	m_pEquipItem->setZOrder(2);
	m_pConsumption->setZOrder(2);
	m_pEtc->setZOrder(2);

	m_pCraft->setZOrder(-1);
}