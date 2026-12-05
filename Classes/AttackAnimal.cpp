#include "stdafx.h"

AttackAnimal::AttackAnimal(CNpc::NPCType _type, const float &_health, const float &_speed, const float &_range, const float &_attack)
	: Animal(_type, _speed, _health, _range), mMoving(false), mLimitTime(1.0f), mCurTime(0.0f), mState(nullptr), mAttack(_attack)
{
	setRandLimit();
	mSMachine.addState("normal", new IState(this, [](Fan::CUnit *_unit)
	{
		AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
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
		AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
		if (animal)
		{
			CTimer time = SGameDirector::getInstance()->getTime();
			if (time.isDay())
			{
				if (animal->isAttacked())
				{
					animal->initTime();
					animal->setState("angry");
				}
			}
			else
			{
				if (animal->detectPlayer())
				{
					animal->initTime();
					animal->setState("angry");
				}
			}
		}
	}));
	mSMachine.addState("angry", new IState(this, [=](Fan::CUnit *_unit)
	{
		AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
		if (animal)
		{
			SGameDirector::getInstance()->getInterActionDirector()->attackPlayer(animal);
			if (animal->isAttacked())
				animal->setCurTime(0.0f);

			if (animal->detectPlayer())
			{
				float dis = CLinearFunction::getDistanceByVec2(animal->getPlayer()->getPosition(), animal->getDestiny());

				if (dis >= 200)
				{
					animal->setPath(animal->getPlayer()->getPosition(), false);
				}
			}

			if (animal->getCurTime() >= 10.0f)
			{
				SGameDirector::getInstance()->getInterActionDirector()->disAttackPlayer(animal);
				animal->initTime();
				animal->setState("delay");
			}
		}
	}));
	mSMachine.addState("delay", new IState(this, [](Fan::CUnit* _unit)
	{
		AttackAnimal *animal = dynamic_cast<AttackAnimal*>(_unit);
		if (animal)
		{
			if (animal->getCurTime() >= 3.0f)
			{
				animal->initTime();
				animal->setState("normal");
			}
			if (animal->isAttacked())
			{
				animal->initTime();
				animal->setState("angry");
			}
		}
	}));
	setState("normal");
}

void AttackAnimal::initTime()
{
	setCurTime(0.0f);
	setRandLimit();
}

bool AttackAnimal::detectPlayer() const
{
	Fan::Circle circle = getCircle();
	circle.setRadius(circle.getRadius() + 50);

	Fan::Circle pCircle = mPlayer->getCircle();

	return circle.intersectsCircle(pCircle);
}

void AttackAnimal::attack(Fan::CUnit *_unit)
{
	mFighting = _unit;
	mIsAttack = true;
}

void AttackAnimal::disAttack()
{
	mIsAttack = false;
	mFighting = nullptr;
}

void AttackAnimal::Update(const float &_dt)
{
	mCurTime += _dt;
	Animal::Update(_dt);
	if (mState)
	{
		mState->setUnit(this);
		mState->doState();
	}
}

CPlayer *AttackAnimal::getPlayer() const
{
	return mPlayer;
}

void AttackAnimal::setRandLimit()
{
	random_device rnd;
	mLimitTime = rnd() % 10 + 15;
}

float AttackAnimal::getLimitTime() const
{
	return mLimitTime;
}

float AttackAnimal::getCurTime() const
{
	return mCurTime;
}

float AttackAnimal::getAttack() const
{
	return mAttack;
}

void AttackAnimal::setCurTime(const float &_val)
{
	mCurTime = _val;
}

void AttackAnimal::setState(const std::string &_str)
{
	log("AttackAnimal state turned to %s", _str.c_str());
	mState = mSMachine.getState(_str);
}