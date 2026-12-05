#pragma once

#include "CUI.h"
#include "cocos2d.h"
USING_NS_CC;

namespace Fan
{
	class CUILabel : public CUI
	{
	private:
		GH::CGHSprite	*mStart;		//!<제일 처음의 스프라이트
		GH::CGHSprite	*mEnd;		//!<제일 끝의 스프라이트
		int				mLength;
		std::string		m_strFileName;	//!<이미지 파일들의 경로

		Vec2			mOriPos;

		std::string		mString;
		Size			mStringSize;

		void Init();

		void addSprite();

		void minSprite();

		void arrangeSprites();

		void setStringAt(const int &idx, const char &cha);
	public:
		CUILabel(const std::string &dir);

		virtual ~CUILabel();

		Fan::CRect getRect() const;

		void Update(const float&);

		/*
		@brief 이 UI의 정수를 재설정함
		@param 변경할 정수를 인자로 전달
		*/
		void setString(const std::string &str);

		void Destroy()
		{

		}

		/*
		@brief 객체의 전체 크기에 접근
		@return 객체의 크기를 Size로 반환
		*/
		Size  getContentSize() const;

		void setPosition(const Vec2&) override;
	};
}