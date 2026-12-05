#include "stdafx.h"

void CFreeObject::Init()
{

}

void CFreeObject::Destroy()
{

}

Fan::CRect CFreeObject::getRect() const
{
	if (!m_pSprite)
	{
		return Fan::CRect();
	}
	return Fan::CRect::makeRect(m_pSprite);
}

Fan::Circle CFreeObject::getCircle() const
{
	if (!m_pSprite)
	{
		return CUnit::getCircle();
	}
	return Fan::Circle::makeCircle(m_pSprite);
}

void CFreeObject::Update(const float &dt)
{
	CUnit::Update(dt);
}

void CFreeObject::addAnimation(GH::CGHAnimation *pAni)
{
	CUnit::addAnimation(pAni);
	m_pSprite = pAni->getSprite();
}

void CFreeObject::addSprite(GH::CGHSprite *pSprite)
{
	CUnit::addSprite(pSprite);
	m_pSprite = pSprite;
}