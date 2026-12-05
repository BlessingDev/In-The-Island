#pragma once
#include "stdafx.h"

NS_FAN_BEGIN
class CTransform
{
protected:
	cocos2d::Vec2	m_vPosition;
	cocos2d::Vec2	m_vAnchorPoint;
	float			m_fZOrder;
	float			m_vRotation;
	cocos2d::Vec2	m_vScale;
	bool			m_bVisible;

	float			m_fOpacity;
public:
	CTransform();

	void setPosition(const cocos2d::Vec2&);
	cocos2d::Vec2 getPosition() const;

	void setAnchorPoint(const cocos2d::Vec2&);
	cocos2d::Vec2 getAnchorPoint() const;

	void setZOrder(const float&);
	float getZOrder() const;

	void setRotation(const float&);
	float getRotation() const;

	void setVisible(const bool&);
	bool isVisible() const;

	void setScale(const cocos2d::Vec2&);
	void setScale(const float&);
	cocos2d::Vec2 getScaleByVec2() const;
	float getScale() const;

	void setOpacity(const float&);
	float getOpacity() const;
};
NS_FAN_END