/*
@수정 목록
2014.12.20
-멤버변수명 변경
-Unit을 받아와 그대로 bar로 쓸 수도 있게 추가
*/
#pragma once

#include "CUI.h"

namespace Fan
{
	class CUIBar : public CUI
	{
	private:
		float	_maxVal;
		float	_curVal;
		bool	_isVertex; //X 축으로 움직이는가
		float	mMaxLength;
		GH::CGHSprite *_sprite;
	public:
		CUIBar(float fMax, std::string dir, bool bVertex = true)
			: _maxVal(fMax), _curVal(0.0f), _isVertex(bVertex)
		{
			String *str = String::create(dir + "bg.png");
			GH::CGHSprite *pSprite = new GH::CGHSprite;
			pSprite->initWithFile(str->getCString());
			addSprite(pSprite);

			str = String::create(dir + "bar.png");
			_sprite = new GH::CGHSprite;
			_sprite->initWithFile(str->getCString());
			addSprite(_sprite);

			if (_isVertex)
			{
				mMaxLength = _sprite->getContentSize().width;
			}
			else
			{
				mMaxLength = _sprite->getContentSize().height;
			}
		}
		CUIBar(GH::CGHSprite *__unit, float __max, bool __bVertex = true)
			: _sprite(__unit), _maxVal(__max), _curVal(0.0f), _isVertex(__bVertex)
		{
			addSprite(_sprite);

			if (_isVertex)
			{
				mMaxLength = _sprite->getContentSize().width;
			}
			else
			{
				mMaxLength = _sprite->getContentSize().height;
			}
		}
		
		void Update(const float&);

		Fan::CRect getRect() const;

		void setCurVal(float);
	};
}