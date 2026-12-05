#include "stdafx.h"

CPlant::CPlant(PlantType _type, PlantGrowth _growth, const CTimer &_time, const float &_health)
	: m_eType(_type), CUnit(ObjectType::Plant), _plantedTime(_time), mHealth(_health), mBefHealth(_health), mState(1), m_eGrowth(_growth)
{
}

void CPlant::Init()
{
	mAni = CFactory::getInstance()->makePlantAniByTypeAndState(m_eType, m_eGrowth, mState);
	addAnimation(mAni);
}

void CPlant::Update(const float &dt)
{
	UpdateShow();
	CUnit::Update(dt);
	setZOrder(SGameDirector::getInstance()->getMapSize().height - getPosition().y);
	if (!m_eGrowth)
	{
		CTimer gameTime = SGameDirector::getInstance()->getTime();
		float fPlanted = 24 * _plantedTime.getDay() + _plantedTime.getTime();
		float fTime = 24 * gameTime.getDay() + gameTime.getTime();
		if (fTime - fPlanted >= 12)
		{
			Grow();
		}
	}
}

void CPlant::UpdateShow()
{
	bool bAniChk = true;
	if (mState == 2)
	{
		bAniChk = false;
		if (mAni->isFinished())
		{
			bAniChk = true;
		}
	}
	if (bAniChk)
	{
		if (mState != 1)
		{
			changeAnimation(&mAni, CFactory::getInstance()->makePlantAniByTypeAndState(m_eType, m_eGrowth, 1));
		}
		
	}
	if (isAttacked())
	{
		if (mState != 2)
		{
			changeAnimation(&mAni, CFactory::getInstance()->makePlantAniByTypeAndState(m_eType, m_eGrowth, 2));
		}
		
	}
}

void CPlant::addHealth(const float &_val)
{
	mHealth += _val;
	if (mHealth <= 0.0f)
	{
		mHealth = 0.0f;
	}
}

float CPlant::getHealth() const
{
	return mHealth;
}

void CPlant::Grow()
{
	if (m_eGrowth)
	{
		return;
	}
	m_eGrowth = Adult;
}

CPlant::PlantType CPlant::getPlantType() const
{
	return m_eType;
}

CPlant::PlantGrowth CPlant::getGrowth() const
{
	return m_eGrowth;
}

CTimer CPlant::getPlantedTime() const
{
	return	_plantedTime;
}

void CPlant::setPlantedTime(const CTimer &_time)
{
	_plantedTime = _time;
}

bool CPlant::isAttacked() const
{
	if (mBefHealth != mHealth)
	{
		mBefHealth = mHealth;
		return true;
	}
	return false;
}

Fan::CRect CPlant::getRect() const
{
	return mAni->getRect();
}

Fan::Circle CPlant::getCircle() const
{
	return mAni->getCircle();
}