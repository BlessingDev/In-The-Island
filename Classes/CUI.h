#pragma once

#include "CGHSprite.h"
#include "CGameObject.h"

namespace Fan
{
	class CUI : public CUnit
	{
	protected:
		bool				m_bActive;	//!<활성화 여부(UI에겐 중요하지)
		CGameObject			*m_pRelated;//!<이 UI와 관계된 오브젝트
	public:
		CUI() 
			: CUnit(ObjectType::UI), m_pRelated(nullptr)
		{
			m_bActive = true;
			m_pRelated = nullptr;
		}
		void Init();

		/*
		@brief 멤버변수 Related에 접근하기 위함
		@param 집어넣을 오브젝트의 포인터를 전달
		*/
		void setRelated(CGameObject*);

		/*
		@brief 멤버변수 Related에 접근하기 위함
		@return Realted의 포인터를 반환
		*/
		CGameObject *getRelated() const;

		void setActive(bool);

		bool getActive() const;

		virtual Fan::CRect getRect() const = 0;
	};
}