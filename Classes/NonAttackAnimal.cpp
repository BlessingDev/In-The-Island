#include "stdafx.h"

NonAttackAnimal::NonAttackAnimal(CNpc::NPCType _type, const float &_speed, const float &_health, const float &_range)
	: Animal(_type, _speed, _health, _range), mLimitTime(0.0f), mCurTime(0.0f), mState(nullptr)
{
	setRandLimit();
	mSMachine.addState("normal", new IState(this, [](Fan::CUnit *_unit)
	{
		NonAttackAnimal *animal = dynamic_cast<NonAttackAnimal*>(_unit);
		if (animal)
		{
			if (animal->mapSeen())
			{
				animal->initTime();
				animal->setState("detect");
			}
			else
			{
				if (animal->getCurTime() >= animal->getLimitTime())
				{
					Vec2 pos = animal->getCircle().getRandomPoint();
					animal->initTime();
					animal->setPosition(pos);
				}
			}
		}
	}));
	mSMachine.addState("detect", new IState(this, [](Fan::CUnit *_unit)
	{
		NonAttackAnimal *animal = dynamic_cast<NonAttackAnimal*>(_unit);
		if (animal)
		{
			if (animal->detectPlayer())
				if (animal->getNextPos(Director::getInstance()->getDeltaTime()) == animal->getPosition())
					animal->setPath(animal->getRandPosAwayPlayer(), false);
			else
			{
				animal->initTime();
				animal->setState("normal");
			}
		}
	}));
	setState("normal");
}

void NonAttackAnimal::Update(const float &_dt)
{
	mCurTime += _dt;
	Animal::Update(_dt);

	if (mState)
	{
		mState->setUnit(this);
		mState->doState();
	}
}

void NonAttackAnimal::initTime()
{
	setCurTime(0.0f);
	setRandLimit();
}

bool NonAttackAnimal::detectPlayer()
{
	if (mPlayer)
	{
		Fan::Circle circle = getCircle();
		if (SGameDirector::getInstance()->getTime().isDay())
			circle.setRadius(circle.getRadius() + 100);
		else
			circle.setRadius(circle.getRadius() + 50);
		Fan::Circle pCircle = mPlayer->getCircle();

		return circle.intersectsCircle(pCircle);
	}
	return false;
}

void NonAttackAnimal::setRandLimit()
{
	random_device rnd;
	mLimitTime = rnd() % 10 + 5;
}

void NonAttackAnimal::setCurTime(const float &_val)
{
	mCurTime = _val;
}

float NonAttackAnimal::getLimitTime() const
{
	return mLimitTime;
}

float NonAttackAnimal::getCurTime() const
{
	return mCurTime;
}

Vec2 NonAttackAnimal::getRandPosAwayPlayer() const
{
	Vec2 playerPos = mPlayer->getPosition();
	CLinearFunction line = CLinearFunction(playerPos, getPosition());
	bool bChk = (getPosition().x - playerPos.x) > 0;

	if (getPosition().x == playerPos.x)
	{
		bChk = getPosition().y - playerPos.y;
	}

	Vec2 pos = line.getVec2ByDis(getPosition(), 150, bChk);
	Size map = SGameDirector::getInstance()->getMapSize();
	Fan::Circle circle(100, pos);

	if (circle.getMinX() < 0)
	{
		float dif = -circle.getMinX();

		pos.x += dif;
		pos.y = (pos.y < map.height / 2) ? pos.y += dif : pos.y -= dif;
	}
	else if (circle.getMaxX() > map.width)
	{
		float dif = circle.getMaxX() - map.width;

		pos.x -= dif;
		pos.y = (pos.y < map.height / 2) ? pos.y += dif : pos.y -= dif;
	}
	if (circle.getMinY() < 0)
	{
		float dif = -circle.getMinY();

		pos.x = (pos.x < map.width / 2) ? pos.x += dif : pos.x -= dif;
		pos.y += dif;
	}
	else if (circle.getMaxY() > map.height)
	{
		float dif = circle.getMaxY() - map.height;

		pos.x = (pos.x < map.width / 2) ? pos.x += dif : pos.x -= dif;
		pos.y -= dif;
	}
	circle.setCenter(pos);

	Vec2 randPos;
	while (1)
	{
		randPos = circle.getRandomPoint();

		if (!SGameDirector::getInstance()->collitionMap(randPos))
		{
			break;
		}
	}
	return randPos;
}

void NonAttackAnimal::setState(const std::string &_str)
{
	mState = mSMachine.getState(_str);
}