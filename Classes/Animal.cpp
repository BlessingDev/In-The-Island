  #include "stdafx.h"

Animal::Animal(CNpc::NPCType _type, const float &_speed, const float &_health, const float &_range)
	: CNpc(_type, _speed), mHealth(_health), mState(1), mMaxHealth(_health), mRange(_range), mBefHealth(_health), mAttackTime(0.0f), mFighting(nullptr), mPlayer(nullptr)
{
	mAni = new GH::CGHAnimation*[mMaxState];
	for (int i = 0; i < mMaxState; i++)
	{
		mAni[i] = nullptr;
	}
}

void Animal::Init()
{
	for (int i = 0; i < mMaxState; i++)
	{
		if (mAni[i])
		{
			deleteAnimation(mAni[i]);
		}
	}
	for (int i = 1; i <= mMaxState; i++)
	{
		GH::CGHAnimation *ani = CFactory::getInstance()->makeNPCAniByTypeAndState(getNPCType(), i);
		mAni[i - 1] = ani;
		if (ani)
			addAnimation(ani);
	}
	setVisible(false);
}

GH::CGHAnimation* Animal::getCurAni() const
{
	return mAni[mState - 1];
}

void Animal::setStateTo(const int &_state)
{
	mAni[_state - 1]->setVisible(true);
	mState = _state;
}

bool Animal::mapCollision()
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
	}
	if (minX <= 0)
	{
		bChk = true;
	}
	if (maxY >= mSize.height)
	{
		bChk = true;
	}
	if (minY <= 0)
	{
		bChk = true;
	}
	if (bChk)
	{
		deletePath();
	}

	return bChk;
}

bool Animal::mapSeen()
{
	if (mPlayer)
	{
		Fan::Circle pCircle = mPlayer->getCircle();
		Fan::CRect aRect = getRect();

		pCircle.setRadius(D_DESIGN_WIDTH / 2);

		return pCircle.containsPoint(aRect.m_cOriPos);
	}
	return false;
}

Fan::Circle Animal::getCircle() const
{
	return getCurAni()->getCircle();
}

Fan::CRect Animal::getRect() const
{
	return getCurAni()->getRect();
}

void Animal::addHealth(const float &_val)
{
	mHealth += _val;
	if (mHealth > mMaxHealth)
	{
		mHealth = mMaxHealth;
	}
	if (mHealth < 0)
	{
		mHealth = 0.0f;
	}
}

float Animal::getHealth() const
{
	return mHealth;
}

float Animal::getRange() const
{
	return mRange;
}

void Animal::Update(const float &_dt)
{
	CUnit::Update(_dt);

	setZOrder(SGameDirector::getInstance()->getMapSize().height - getPosition().y);

	if (mFighting)
		mAttackTime += _dt;

	setPosition(updateShow(_dt));

	while (1)
	{
		if (mapCollision())
			rollbackToBefPos();
		else
			break;
	}
	CUnit::UpdateBefPos();
}

bool Animal::isAttacked() const
{
	bool chk = (mBefHealth >mHealth);
	if (chk)
	{
		mBefHealth = mHealth;
	}
	return chk;
}

Vec2 Animal::updateShow(const float &_dt)
{
	Vec2 pos = getNextPos(_dt);

	Vec2 curPos = getPosition();

	if (mFighting&&!mIsAttack)
	{
		Fan::CRect rect = getRect();
		Fan::CRect fRect = mFighting->getRect();

		if (rect.intersectsRect(fRect))
		{
			mIsAttack = true;
		}
	}

	GH::CGHAnimation *ani = nullptr;

	if (!mIsAttack)
	{
		
		if (pos == curPos)
		{
			if (mState == 4 || mState == 7)
			{
				setStateTo(1);
			}
			else if (mState == 3 || mState == 6)
			{
				setStateTo(2);
			}
			else
			{
				setStateTo(1);
			}
		}
		else if (pos.x < curPos.x)
		{
			setStateTo(3);
		}
		else if (pos.x > curPos.x)
		{
			setStateTo(4);
		}
		/*else if (pos.y > curPos.y)
		{
		if (mState != 5)
		{
		mState = 5;
		ani = CFactory::makeNPCAniByTypeAndState(getNPCType(), mState);
		changeAnimation(ani);
		}
		}
		else if (pos.y < curPos.y)
		{
		if (mState != 6)
		{
		mState = 6;
		ani = CFactory::makeNPCAniByTypeAndState(getNPCType(), mState);
		changeAnimation(ani);
		}
		}*/
	}
	else
	{
		curPos = mFighting->getPosition();

		if (pos.x>curPos.x)
		{
			setStateTo(7);
		}
		else
		{
			setStateTo(8);
		}
		if (getCurAni()->isFinished())
		{
			getCurAni()->setFrame(0);
			getCurAni()->setLoopCount(getCurAni()->getLoopCount() + 1);
		}
	}
	
	return pos;
}

bool Animal::isAttacking()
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

int Animal::getDeathState() const
{
	if (mState == 4 || mState == 7)
	{
		return -1;
	}
	else if (mState == 3 || mState == 6)
	{
		return -2;
	}
	else
	{
		return -1;
	}
}

void Animal::setPlayer(CPlayer *_player)
{
	mPlayer = _player;
}
