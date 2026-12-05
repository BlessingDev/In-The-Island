#include "stdafx.h"

CPlayer::CPlayer()
	: CPathFindingObject(ObjectType::Player, 5), _hunger(100.0f), _health(100.0f)
	, mRange(10.0f), mFighting(nullptr), mAttackTime(0.0f), mChkTime(0.0f)
{
	mNormalAni = new GH::CGHAnimation*[mMaxState];
	mPickaxeAni = new GH::CGHAnimation*[mMaxState];
	mAxeAni = new GH::CGHAnimation*[mMaxState];
	for (int i = 0; i < mMaxState; i++)
	{
		mNormalAni[i] = nullptr;
		mPickaxeAni[i] = nullptr;
		mAxeAni[i] = nullptr;
	}
}

CPlayer::~CPlayer()
{

}

void CPlayer::Init()
{
	CPathFindingObject::Init();
	mState = 1;
	mInven = new CInventory();
	InitAni();
	setAnchorPoint(Vec2(0.5f, 0.0f));
	//STileDirector::addObject(this);
	setVisible(false);
}

#pragma region privateFunc

bool CPlayer::mapCollision()
{
	Size size = getContentSize();
	Size mSize = SGameDirector::getInstance()->getMapSize();
	Vec2 pos = getPosition();
	bool bChk = false;

	float maxX = getPosition().x + size.width / 2;
	float minX = getPosition().x - size.width / 2;
	float maxY = getPosition().y + size.height;
	float minY = getPosition().y;

	if (maxX >= mSize.width)
	{
		bChk = true;
		//setPosition(Vec2(mSize.width - 1, getPosition().y));
	}
	if (minX <= 0)
	{
		bChk = true;
		//setPosition(Vec2(1, getPosition().y));
	}
	if (maxY >= mSize.height)
	{
		bChk = true;
		//setPosition(Vec2(getPosition().x, mSize.height - 1));
	}
	if (minY <= 0)
	{
		bChk = true;
		//setPosition(Vec2(getPosition().x, 1));
	}
	if (bChk)
	{
		deletePath();
	}

	return bChk;
}

void CPlayer::InitAni()
{
	if (!mNormalAni[0])
		for (int i = 1; i <= mMaxState; i++)
		{
			mNormalAni[i - 1] = CFactory::getInstance()->makePlayerAniByEquipAndState(CItem::ItemCode::kNone, i);
			mPickaxeAni[i - 1] = CFactory::getInstance()->makePlayerAniByEquipAndState(CItem::ItemCode::kPickAxe, i);
			mAxeAni[i - 1] = CFactory::getInstance()->makePlayerAniByEquipAndState(CItem::kAxe, i);

			mNormalAni[i - 1]->setVisible(false);
			mPickaxeAni[i - 1]->setVisible(false);
			mAxeAni[i - 1]->setVisible(false);

			addAnimation(mNormalAni[i - 1]);
			addAnimation(mPickaxeAni[i - 1]);
			addAnimation(mAxeAni[i - 1]);
		}
	else
	{
		for (int i = 0; i < mMaxState; i++)
		{
			deleteAnimation(mNormalAni[i]);
			deleteAnimation(mPickaxeAni[i]);
			deleteAnimation(mAxeAni[i]);
		}

		for (int i = 1; i <= mMaxState; i++)
		{
			mNormalAni[i - 1] = CFactory::getInstance()->makePlayerAniByEquipAndState(CItem::ItemCode::kNone, i);
			mPickaxeAni[i - 1] = CFactory::getInstance()->makePlayerAniByEquipAndState(CItem::ItemCode::kPickAxe, i);
			mAxeAni[i - 1] = CFactory::getInstance()->makePlayerAniByEquipAndState(CItem::kAxe, i);

			mNormalAni[i - 1]->setVisible(false);
			mPickaxeAni[i - 1]->setVisible(false);
			mAxeAni[i - 1]->setVisible(false);

			addAnimation(mNormalAni[i - 1]);
			addAnimation(mPickaxeAni[i - 1]);
			addAnimation(mAxeAni[i - 1]);

			addChild(getNode());
		}
	}
}

GH::CGHAnimation *CPlayer::getCurAni() const
{
	switch (mEquipedItem)
	{
	case CItem::ItemCode::kNone:
		return mNormalAni[mState - 1];
	case CItem::ItemCode::kPickAxe:
		return mPickaxeAni[mState - 1];
	case CItem::ItemCode::kAxe:
		return mAxeAni[mState - 1];
	}
}

void CPlayer::setStateTo(const int &_state)
{
	switch (mEquipedItem)
	{
	case CItem::ItemCode::kNone:
		mNormalAni[_state - 1]->setVisible(true);
		mState = _state;
		break;
	case CItem::ItemCode::kPickAxe:
		mPickaxeAni[_state - 1]->setVisible(true);
		mState = _state;
		break;
	case CItem::ItemCode::kAxe:
		mAxeAni[_state - 1]->setVisible(true);
		mState = _state;
		break;
	}
}

#pragma endregion

void CPlayer::Update(const float &dt)
{
	CUnit::Update(dt);
	updateState(dt);
	mChkTime += dt;

	mInven->Update(dt);

	setZOrder(SGameDirector::getInstance()->getMapSize().height - getPosition().y);

	if (SInputDirector::getInstance()->isTouching() && !isStop())
	{
		if (mChkTime >= 0.5f)
		{
			Vec2 touchPos = SInputDirector::getInstance()->getTouchPos();
			if (SGameDirector::getInstance()->isPlayerMove())
			{
				setPath(touchPos);
				mChkTime = 0.0f;
			}
		}
	}

	if (mFighting)
	{
		mAttackTime += dt;
	}

	Vec2 nextPos = updateShow(dt);

	setPosition(nextPos);

	if (peekBefPos() != getPosition())
	{
		GameSoundDirector::getInstance()->playTileSound(SGameDirector::getInstance()->getTileTypeAt(getPosition()));
	}
	while (1)
	{
		if (mapCollision())
		{
			rollbackToBefPos();
		}
		else
		{
			break;
		}
	}
	UpdateBefPos();
}

Fan::CRect CPlayer::getRect() const
{
	return getCurAni()->getRect();
}

Fan::Circle CPlayer::getCircle() const
{
	return getCurAni()->getCircle();
}

void CPlayer::updateState(float dt)
{
	static float time = 0.0f;
	time += dt;
	if (time >= 0.25)
	{
		addHunger(-0.020833);
		if (_hunger == 0.0f)
		{
			addHealth(-0.083333);
		}
		else if (_hunger >= 95.0f)
		{
			addHealth(0.020833);
		}
		time = 0.0f;
	}
}

Vec2 CPlayer::updateShow(const float &_dt)
{
	Vec2 pos = getNextPos(_dt);

	Vec2 curPos = getPosition();

	GH::CGHAnimation *ani = nullptr;

	if (mFighting&&!mIsAttack)
	{
		Fan::Circle aCircle = getCircle();
		aCircle.setRadius(aCircle.getRadius());
		Fan::Circle fCircle = mFighting->getCircle();

		if (aCircle.intersectsCircle(fCircle))
		{
			mIsAttack = true;
		}
	}

	if (!mIsAttack)
	{
		if (pos == curPos)
		{
			setStateTo(1);

		}
		else if (pos.x < curPos.x)
		{
			setStateTo(2);

		}
		else if (pos.x > curPos.x)
		{
			setStateTo(3);

		}
		else if (pos.y > curPos.y)
		{
			setStateTo(4);

		}
		else if (pos.y < curPos.y)
		{
			setStateTo(5);

		}
	}
	else
	{
		curPos = mFighting->getPosition();


		if (pos.x>curPos.x)
		{
			setStateTo(6);

		}
		else
		{
			setStateTo(7);

		}
		if (getCurAni()->isFinished())
		{
			getCurAni()->setLoopCount(getCurAni()->getLoopCount() + 1);
			getCurAni()->setFrame(0);
		}
	}

	return pos;
}

void CPlayer::attack(Fan::CUnit *_unit)
{
	mFighting = _unit;
	//mIsAttack = true;
}

void CPlayer::saveData() const
{
	SFileDirector::writeFile(this);
	mInven->saveData();
}

void CPlayer::disAttack()
{
	mIsAttack = false;
	mFighting = nullptr;
	mAttackTime = 0.0f;
}

void CPlayer::addHealth(float __val)
{
	_health += __val;
	if (_health < 0)
	{
		_health = 0.0f;
	}
	else if (_health > 100.0f)
	{
		_health = 100.0f;
	}
}

float CPlayer::getHealth() const
{
	return _health;
}

void CPlayer::addHunger(float __val)
{
	_hunger += __val;
	if (_hunger < 0)
	{
		_hunger = 0.0f;
	}
	else if (_hunger > 100.0f)
	{
		_hunger = 100.0f;
	}
}

float CPlayer::getHunger() const
{
	return _hunger;
}

CInventory *CPlayer::getInventory() const
{
	return mInven;
}

void CPlayer::setEquipedItem(CItem::ItemCode _code)
{
	mEquipedItem = _code;
}

CItem::ItemCode CPlayer::getEquipedItem() const
{
	return mEquipedItem;
}

float CPlayer::getAttack() const
{
	switch (mEquipedItem)
	{
	case CItem::ItemCode::kNone:
		return 5.0f;
	case CItem::ItemCode::kCrub:
		return 15.0f;
	case CItem::ItemCode::kAxe:
		return 20.0f;
	case CItem::ItemCode::kPickAxe:
		return 20.0f;
	case CItem::ItemCode::kBambooSpear:
		return 20.0f;
	case CItem::ItemCode::kCanineSpear:
		return 25.0f;
	}
}

float CPlayer::getRange() const
{
	if (mEquipedItem < CItem::ItemCode::kBambooSpear)
		return 10.0f;
	else
		return 15.0f;
}

bool CPlayer::isAttacking()
{
	if (mFighting)
		if (mAttackTime >= 1.0f)
		{
			mAttackTime = 0.0f;
			return true;
		}
		else
			return false;
	else
		return false;
}

bool CPlayer::isAttackRight(Fan::CUnit *_unit)
{
	CPlant *plant = nullptr;
	Animal *animal = nullptr;
	switch (mEquipedItem)
	{
	case CItem::ItemCode::kNone:
		plant = dynamic_cast<CPlant*>(_unit);
		if (plant)
		{
			if (!plant->getGrowth())
				return true;
			CPlant::PlantType type = plant->getPlantType();
			switch (type)
			{
			case CPlant::PlantType::kSmallTree:
			case CPlant::PlantType::kRaspBerry:
			//case CPlant::PlantType::kFig:
				return true;
			}
		}
		break;
	case CItem::ItemCode::kCrub:
	case CItem::ItemCode::kBambooSpear:
	case CItem::ItemCode::kCanineSpear:
		animal = dynamic_cast<Animal*>(_unit);
		if (animal)
		{
			return true;
		}
		break;
	case CItem::ItemCode::kAxe:
		plant = dynamic_cast<CPlant*>(_unit);
		if (plant)
		{
			CPlant::PlantType type = plant->getPlantType();
			if (type != CPlant::PlantType::kRock)
				return true;
		}

		animal = dynamic_cast<Animal*>(_unit);
		if (animal)
		{
			return true;
		}
		break;
	case CItem::ItemCode::kPickAxe:
		plant = dynamic_cast<CPlant*>(_unit);
		if (plant)
		{
			CPlant::PlantType type = plant->getPlantType();
			switch (type)
			{
			case CPlant::PlantType::kRock:
				return true;
			}
		}

		animal = dynamic_cast<Animal*>(_unit);
		if (animal)
		{
			return true;
		}
		break;
	}
	return false;
}

void CPlayer::readInventory()
{
	delete mInven;
	mInven = SFileDirector::readInven(dynamic_cast<Layer*>(getNode()));
}