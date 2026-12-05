#include "stdafx.h"

namespace Fan
{
	CGameObject::CGameObject(ObjectType _type)
		: m_eType(_type)
	{

	}
	CGameObject::~CGameObject()
	{

	}

	void CGameObject::setPosition(const Vec2 &vPosition)
	{
		m_cForm.setPosition(vPosition);
	}

	Vec2 CGameObject::getPosition() const
	{
		return m_cForm.getPosition();
	}

	void CGameObject::setAnchorPoint(const Vec2 &cPos)
	{
		m_cForm.setAnchorPoint(cPos);
	}

	Vec2 CGameObject::getAnchorPoint() const
	{
		return m_cForm.getAnchorPoint();
	}

	void CGameObject::setZOrder(const float &fZ)
	{
		m_cForm.setZOrder(fZ);
	}

	float CGameObject::getZOrder() const
	{
		return m_cForm.getZOrder();
	}

	void CGameObject::setRotation(const float &vRotation)
	{
		m_cForm.setRotation(vRotation);
	}

	float CGameObject::getRotation() const
	{
		return m_cForm.getRotation();
	}

	void CGameObject::setOpacity(const float &_opacity)
	{
		m_cForm.setOpacity(_opacity);
	}

	float CGameObject::getOpacity() const
	{
		return m_cForm.getOpacity();
	}

	void CGameObject::setScale(const Vec2 &vScale)
	{
		m_cForm.setScale(vScale);
	}

	void CGameObject::setScale(const float &fScale)
	{
		m_cForm.setScale(fScale);
	}

	float CGameObject::getScale() const
	{
		return m_cForm.getScale();
	}

	Vec2 CGameObject::getScaleByVec2() const
	{
		return m_cForm.getScaleByVec2();
	}

	void CGameObject::setVisible(const bool &bChk)
	{
		m_cForm.setVisible(bChk);
	}

	bool CGameObject::isVisible() const
	{
		return m_cForm.isVisible();
	}

	ObjectType CGameObject::getType() const
	{
		return m_eType;
	}
}