#include "stdafx.h"

NS_FAN_BEGIN
CTransform::CTransform()
: m_fZOrder(0.0f), m_vRotation(0.0f), m_bVisible(true), m_fOpacity(255.0f), m_vAnchorPoint(0.5f, 0.5f), m_vScale(1.0f, 1.0f)
{

}

#pragma region setter/getter
void CTransform::setPosition(const Vec2 &vPosition)
{
	m_vPosition = vPosition;
}

Vec2 CTransform::getPosition() const
{
	return m_vPosition;
}

void CTransform::setAnchorPoint(const Vec2 &cPos)
{
	m_vAnchorPoint = cPos;
}

Vec2 CTransform::getAnchorPoint() const
{
	return m_vAnchorPoint;
}

void CTransform::setZOrder(const float &fZ)
{
	m_fZOrder = fZ;
}

float CTransform::getZOrder() const
{
	return m_fZOrder;
}

void CTransform::setRotation(const float &vRotation)
{
	m_vRotation = vRotation;
}

float CTransform::getRotation() const
{
	return m_vRotation;
}

void CTransform::setVisible(const bool &bChk)
{
	m_bVisible = bChk;
}

bool CTransform::isVisible() const
{
	return m_bVisible;
}

void CTransform::setScale(const Vec2 &vScale)
{
	m_vScale = vScale;
}

void CTransform::setScale(const float &fScale)
{
	m_vScale = Vec2(fScale, fScale);
}

Vec2 CTransform::getScaleByVec2() const
{
	return m_vScale;
}

float CTransform::getScale() const
{
	if (m_vScale.x != m_vScale.y)
	{
		return -1.0f;
	}
	else
	{
		return m_vScale.x;
	}
}

void CTransform::setOpacity(const float &f)
{
	if (f < 0)
		m_fOpacity = 0;
	else if (f > 255)
		m_fOpacity = 255;
	else
		m_fOpacity = f;
}

float CTransform::getOpacity() const
{
	return m_fOpacity;
}
#pragma endregion

NS_FAN_END