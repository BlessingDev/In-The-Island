#pragma once
#include "CTransform.h"
#include "UserEnum.h"

namespace Fan
{
	class CGameObject
	{
	protected:
		CTransform		m_cForm;
		ObjectType		m_eType;
	public:
		CGameObject(ObjectType eType);
		virtual ~CGameObject();


		virtual void setPosition(const Vec2&);
		virtual Vec2 getPosition() const;

		virtual void setAnchorPoint(const Vec2&);
		virtual Vec2 getAnchorPoint() const;

		virtual void setZOrder(const float&);
		virtual float getZOrder() const;

		virtual void setRotation(const float&);
		virtual float getRotation() const;

		virtual void setOpacity(const float&);
		virtual float getOpacity() const;

		virtual void setScale(const Vec2&);
		virtual void setScale(const float&);
		virtual float getScale() const;
		virtual Vec2 getScaleByVec2() const;

		virtual void setVisible(const bool&);
		virtual bool isVisible() const;

		virtual CRect getRect() const = 0;

		virtual ObjectType getType() const;
	};
}