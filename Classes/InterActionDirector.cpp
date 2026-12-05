#include "stdafx.h"

InterActionDirector::InterActionDirector(CPlayer *_player, PlantCollector *_pCollector, ItemDirector *_iDirector)
	: mPlayer(_player), mPCollector(_pCollector), mItemDirector(_iDirector), mInteract(nullptr)
{

}

InterActionDirector::~InterActionDirector()
{
	mFought.clear();
	mFighting.clear();
	mSPlant.clear();
}

void InterActionDirector::interactUnit(const bool &_chk, Fan::CUnit *_unit)
{
	if (_chk)
	{
		if (mPlayer->isAttackRight(_unit))
		{
			for (auto iter = mFighting.begin(); iter != mFighting.end(); iter++)
			{
				if ((*iter) == _unit)
					return;
			}
			mFighting.push_back(_unit);
			mFought.push_back(false);
			mPlayer->attack(_unit);
			if (_chk)
			{
				AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
				if (animal)
					animal->attack(mPlayer);
			}
		}
	}
	else
	{
		mIsInteract = false;
		mInteract = _unit;
	}
}

void InterActionDirector::attackPlayer(Fan::CUnit *_unit)
{
	for (auto iter = mFighting.begin(); iter != mFighting.end(); iter++)
	{
		if ((*iter) == _unit)
			return;
	}
	mFighting.push_back(_unit);
	mFought.push_back(false);
	AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
	if (animal)
		animal->attack(mPlayer);
}

void InterActionDirector::disAttackPlayer(Fan::CUnit *_unit)
{
	auto fIter = mFought.begin();
	SGameDirector::getInstance()->stopShake();
	for (auto iter = mFighting.begin(); iter != mFighting.end(); iter++, fIter++)
	{
		if ((*iter) == _unit)
		{
			mFighting.erase(iter);
			mFought.erase(fIter);
			AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
			if (animal)
				animal->disAttack();
			break;
		}
	}
}

void InterActionDirector::Update(const float &_dt)
{
	auto fIter = mFought.begin();
	for (auto iter = mFighting.begin(); iter != mFighting.end(); iter++, fIter++)
	{
		Fan::CUnit *unit = (*iter);

		Fan::Circle pCircle = mPlayer->getCircle();
		Fan::Circle uCircle = unit->getCircle();

		if (pCircle.intersectsCircle(uCircle))
		{
			(*fIter) = true;
			Fan::CRect pRect = mPlayer->getRect();
			Fan::CRect fRect = unit->getRect();
			if (pRect.intersectsRect(fRect))
			{
				CPlant *plant = dynamic_cast<CPlant*>(unit);

				if (mPlayer->isAttacking())
				{
					float val = mPlayer->getAttack();
					mPlayer->deletePath();
					ObjectType type = unit->getType();
					CPlant *plant = nullptr;
					Animal *animal = nullptr;
					switch (type)
					{
					case ObjectType::Plant:
						plant = (CPlant*)unit;
						plant->addHealth(-val);
						break;
					case ObjectType::NPC:
						animal = (Animal*)unit;
						animal->addHealth(-val);
						break;
					}
				}

				AttackAnimal *animal = dynamic_cast<AttackAnimal*>(unit);
				if (animal)
				{
					animal->deletePath();
					if (animal->isAttacking())
					{
						float val = animal->getAttack();
						mPlayer->addHealth(-val);
						SGameDirector::getInstance()->shakeUI();
					}
				}
			}

		}
		else
		{
			if ((*fIter))
			{
				mPlayer->disAttack();
				AttackAnimal *animal = dynamic_cast<AttackAnimal*>(unit);
				if (animal)
					animal->disAttack();

				mFighting.erase(iter);
				mFought.erase(fIter);

				break;
			}
		}
	}
		
	if (mInteract)
	{
		if (mIsInteract)
		{
			mInteract = nullptr;
			return;
		}
		Fan::Circle pCircle = mPlayer->getCircle();
		Fan::Circle uCircle = mInteract->getCircle();
		if (pCircle.intersectsCircle(uCircle))
		{
			Fan::CRect pRect = mPlayer->getRect();
			Fan::CRect fRect = mInteract->getRect();
			if (pRect.intersectsRect(fRect))
			{
				mIsInteract = true;
			}
		}
	}
}

void InterActionDirector::killed(Fan::CUnit *_unit)
{
	auto fIter = mFought.begin();
	SGameDirector::getInstance()->stopShake();
	for (auto iter = mFighting.begin(); iter != mFighting.end(); iter++, fIter++)
	{
		if ((*iter) == _unit)
		{
			mFighting.erase(iter);
			mFought.erase(fIter);
			break;
		}
	}
	mPlayer->disAttack();
	for (auto iter = mSPlant.begin(); iter != mSPlant.end(); iter++)
	{
		CPlant *plant = (*iter);
		if (_unit == plant)
		{
			mSPlant.erase(iter);
			break;
		}
	}
}

void InterActionDirector::playerItem(CItem *_item)
{
	CItem::ItemCode code = _item->getItemCode();

	switch (code)
	{
	case CItem::ItemCode::kFirePot:
		if (_item==mInteract)
			if (mIsInteract)
			{
				SUIDirector::getInstance()->setActiveOnLayer(false);
				SUIDirector::getInstance()->addLayer();
				CUIFirepotPopup *popup = new CUIFirepotPopup();
				popup->createPopup();
				popup->addChild(SGameDirector::getInstance()->getUILayer());
				popup->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
				SUIDirector::getInstance()->addUIOnTopLayer(popup);
			}
		break;
	default:

		Fan::Circle iCircle = _item->getCircle();

		Fan::CRect rect = mPlayer->getRect();

		if (iCircle.containsPoint(rect.m_cOriPos))
		{
			mItemDirector->deleteItem(_item);
			mPlayer->getInventory()->addItem(_item->getItemCode());
		}
		break;
	}
}

void InterActionDirector::interactItem(CItem::ItemCode _code)
{
	CItem *item = nullptr;
	switch (_code)
	{
	case CItem::ItemCode::kNone:

		break;
	case CItem::ItemCode::kCrub:
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/equip.mp3", true);
		mPlayer->setEquipedItem(CItem::ItemCode::kCrub);
		mPlayer->InitAni();
		break;
	case CItem::ItemCode::kAxe:
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/equip.mp3", true);
		mPlayer->setEquipedItem(CItem::ItemCode::kAxe);
		mPlayer->InitAni();
		break;
	case CItem::ItemCode::kPickAxe:
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/equip.mp3", true);
		mPlayer->setEquipedItem(CItem::ItemCode::kPickAxe);
		mPlayer->InitAni();
		break;
	case CItem::ItemCode::kFig:
	case CItem::ItemCode::kRaspBerry:
		mPlayer->addHunger(10.0f);
		break;
	case CItem::ItemCode::kMeat:
	case CItem::ItemCode::kRoastenFish:
		mPlayer->addHunger(25.0f);
		break;
	case CItem::ItemCode::kRoastenMeat:
		mPlayer->addHunger(30.0f);
		break;
	case CItem::ItemCode::kBearsGall:
		mPlayer->addHealth(30.0f);
		mPlayer->addHunger(30.0f);
		break;
	case CItem::ItemCode::kApple:
		mPlayer->addHunger(7.0f);
		break;
	case CItem::ItemCode::kPersimmon:
		mPlayer->addHunger(5.0f);
		break;
	case CItem::ItemCode::kFish:
		mPlayer->addHunger(15.0f);
		break;
	case CItem::ItemCode::kFirePot:
		item = CFactory::getInstance()->makeObjectItemByType(_code);
		item->setPosition(Vec2(mPlayer->getPosition().x, mPlayer->getPosition().y + item->getContentSize().height / 2 + 10));
		item->addChild(SGameDirector::getInstance()->getRunningLayer());
		SGameDirector::getInstance()->addItem(item);
		break;
	case CItem::ItemCode::kTrap:
		item = CFactory::getInstance()->makeObjectItemByType(_code);
		item->setPosition(Vec2(mPlayer->getPosition().x, mPlayer->getPosition().y + item->getContentSize().height / 2 + 10));
		item->addChild(SGameDirector::getInstance()->getRunningLayer());
		SGameDirector::getInstance()->addItem(item);
		break;
	}
}

void InterActionDirector::playerPlant(CPlant *_plant)
{
	Fan::Circle circle = mPlayer->getCircle();
	Fan::Circle pCircle = _plant->getCircle();

	if (circle.intersectsCircle(pCircle))
	{
		Fan::CRect rect = mPlayer->getRect();
		Fan::CRect pRect = _plant->getRect();

		if (rect.intersectsRect(pRect))
		{
			if ((int)mPlayer->getZOrder() < (int)_plant->getZOrder())
			{
				for (auto iter = mSPlant.begin(); iter != mSPlant.end(); iter++)
				{
					if ((*iter) == _plant)
						return;
				}
				Fan::Action *act = new Fan::OpacityAction(_plant, 0.5f, 100.0f);
				ActionDirector::getInstance()->addAction(act);
				mSPlant.push_back(_plant);
			}
			else
			{
				for (auto iter = mSPlant.begin(); iter != mSPlant.end(); iter++)
				{
					if ((*iter) == _plant)
					{
						Fan::Action *act = new Fan::OpacityAction(_plant, 0.5f, 255.0f);
						ActionDirector::getInstance()->addAction(act);
						mSPlant.erase(iter);
						break;
					}
				}
			}
		}
		else
		{
			for (auto iter = mSPlant.begin(); iter != mSPlant.end(); iter++)
			{
				if ((*iter) == _plant)
				{
					Fan::Action *act = new Fan::OpacityAction(_plant, 0.5f, 255.0f);
					ActionDirector::getInstance()->addAction(act);
					mSPlant.erase(iter);
					break;
				}
			}
		}
	}
}