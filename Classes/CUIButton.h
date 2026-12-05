#pragma once

#include "CUI.h"

namespace Fan
{
	class CUIButton : public CUI
	{
	private:
		GH::CGHSprite	*m_pSprite;
		Fan::CUnit		*_boundingObject;
		Fan::CUnit		*_touchedObject;
		bool			m_bClicked;	//!<클릭되었는가
		bool			mTouched;	//!<닿았는가
		bool			m_bBefTouch;
		bool			m_bEffect;
		Vec2			mOriScale;

		std::string							m_strFileName;
		std::function<void(CGameObject*)>	m_cTouched;
		std::function<void(CGameObject*)>	m_cStarted;
		std::function<void(CGameObject*)>	m_cEnded;
		std::function<void(CGameObject*)>	mNormalShow;
		std::function<void(CGameObject*)>	mClickShow;
		GH::CGHSprite*						m_pClicked;
	private:
		void collitionCheck();

		void updateShow();

		void executeFunc(std::function<void(CGameObject*)> func);
	public:
		/*
		@brief 이 클래스의 생성자
		@param 사용할 이미지의 폴더 경로 및 이름
		@param 터치되었을 때 사용할 함수 포인터
		@param 이미지가 2개로 되어있을 경우 true 아니면 false
		*/
		CUIButton(std::string str, bool _eff = false, std::function<void(CGameObject*)> _ended = [](CGameObject*_object){}, bool _initShow = false, std::function<void(CGameObject*)> _cShow = [](CGameObject *_object){ _object->setScale(1.2f); }, std::function<void(CGameObject*)> _nShow = [](CGameObject *_object){ _object->setScale(1.0f); }, std::function<void(CGameObject*)> _started = [](CGameObject*_object){}, std::function<void(CGameObject*)> _touched = [](CGameObject *_object){})
			: m_strFileName(str), m_bClicked(false), m_bEffect(_eff), m_cTouched(_touched), m_bBefTouch(false), m_cEnded(_ended), m_cStarted(_started), _boundingObject(nullptr), mNormalShow(_nShow), mClickShow(_cShow), mOriScale(Vec2(1.0f, 1.0f))
		{
			if (_eff)
			{
				if (_initShow)
				{
					mNormalShow = [](Fan::CGameObject*){};
					mClickShow = [](Fan::CGameObject*){};
				}
			}
		}
		/*
		@brief 이 클래스의 생성자
		@param 이 버튼을 감지시킬 오브젝트를 전달
		@param 이 버튼이 터치외었을 때 사용할 함수 포인터
		*/
		CUIButton(Fan::CUnit *cObject, Fan::CUnit *touched, std::function<void(CGameObject*)> cEnded = [](CGameObject *pObject){}, std::function<void(CGameObject*)> _cShow = [](CGameObject *_object){ _object->setScale(1.5f); }, std::function<void(CGameObject*)> _nShow = [](CGameObject *_object){ _object->setScale(1.0f); }, std::function<void(CGameObject*)> cStarted = [](CGameObject *pObject){}, std::function<void(CGameObject*)> cTouched = [](CGameObject *pObject){})
			:_boundingObject(cObject), m_cTouched(cTouched), _touchedObject(touched), mNormalShow(_nShow), mClickShow(_cShow),
			m_pSprite(nullptr), m_pClicked(nullptr), m_bBefTouch(false), m_cStarted(cStarted), m_cEnded(cEnded), mOriScale(Vec2(1.0f, 1.0f))
		{
			if (_touchedObject)
			{
				m_bEffect = true;
			}
			else
			{
				m_bEffect = false;
			}
		}

		void Init();

		void Update(const float&);

		CRect getRect() const;

		Circle getCircle() const;

		void setEffect(std::function<void(void)> __effect);

		void Destroy();

		bool isTouched() const;

		void setScale(const Vec2&) override;
	};
}