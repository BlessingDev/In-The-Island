#include "stdafx.h"

namespace Fan
{
	void CUIBar::Update(const float &dt)
	{
		CUI::Update(dt);
		if (_sprite)
		{
			if (_isVertex)
			{
				_sprite->setTextureRect(Rect(0, 0, mMaxLength - mMaxLength*((_curVal / _maxVal)), _sprite->getTextureRect().size.height));
			}
			else
			{
				_sprite->setTextureRect(Rect(0, mMaxLength - mMaxLength*(_curVal / _maxVal), _sprite->getTextureRect().size.width, _sprite->getTextureRect().size.height));
				_sprite->setPositionY(_sprite->getPositionY() - (mMaxLength - mMaxLength*(_curVal / _maxVal)));
			}
		}

	}

	Fan::CRect CUIBar::getRect() const
	{
		return Fan::CRect::makeRect(_sprite);
	}

	void CUIBar::setCurVal(float fVal)
	{
		_curVal = fVal;
	}
}