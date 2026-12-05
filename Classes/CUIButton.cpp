#include "stdafx.h"

namespace Fan
{
#pragma region private
	void CUIButton::collitionCheck()
	{
		if (mTouched)
		{
			switch (SInputDirector::getInstance()->isTouching())
			{
			case true:
				if (m_bBefTouch)
				{
					executeFunc(m_cTouched);
				}
				else
				{
					executeFunc(m_cStarted);
				}
				break;
			case false:
				if (m_bBefTouch)
				{
					executeFunc(m_cEnded);
				}
			}
		}
	}

	void CUIButton::updateShow()
	{
		if (m_bClicked)
		{
			if (_boundingObject)
			{
				if (_touchedObject)
				{
					_boundingObject->setVisible(false);
					_touchedObject->setVisible(true);
				}
				else
				{
					mClickShow(_boundingObject);
				}
			}
			else
			{
				if (m_bEffect)
				{
					m_pClicked->setVisible(true);
					mClickShow(this);
				}
				else
				{
					mClickShow(this);
				}
			}
		}
		else
		{
			if (_boundingObject)
			{
				if (_touchedObject)
				{
					_touchedObject->setVisible(false);
				}
				else
				{
					mNormalShow(_boundingObject);
				}
			}
			else
			{
				if (m_bEffect)
				{
					m_pClicked->setVisible(false);
					mNormalShow(this);
				}
				else
				{
					mNormalShow(this);
				}
			}
		}
	}

	void CUIButton::executeFunc(std::function<void(CGameObject*)> func)
	{
		if (m_pRelated)
		{
			func(m_pRelated);
		}
		else
		{
			func(this);
		}
	}
#pragma endregion

	void CUIButton::Init()
	{
		if (!_boundingObject)
		{
			m_pSprite = new GH::CGHSprite;
			String *pStr = String::createWithFormat("%snormal.png", m_strFileName.c_str());
			m_pSprite->initWithFile(pStr->getCString());
			addSprite(m_pSprite);

			if (m_bEffect)
			{
				m_pClicked = new GH::CGHSprite;
				pStr = String::createWithFormat("%sclick.png", m_strFileName.c_str());
				m_pClicked->initWithFile(pStr->getCString());
				m_pClicked->setPosition(Vec2(m_pSprite->getContentSize().width / 2, m_pSprite->getContentSize().height / 2));
				m_pClicked->setVisible(false);
				m_pSprite->addChild(m_pClicked);
			}
		}
	}

	void CUIButton::Update(const float &dt)
	{
		CUI::Update(dt);
		if (getRect().containsPoint(SInputDirector::getInstance()->getTouchPos()))
		{
			mTouched = true;
			if (SInputDirector::getInstance()->isTouching())
				m_bClicked = true;
			else
				m_bClicked = false;
		}
		else
		{
			mTouched = false;
			m_bClicked = false;
		}

		updateShow();

		if (m_bActive)
		{
			collitionCheck();
		}
			
			/*if (_boundingObject)
			{
				_boundingObject->setPosition(getPosition());
				_boundingObject->Update(dt);
			}*/

		m_bBefTouch = SInputDirector::getInstance()->isTouching();
	}

	CRect CUIButton::getRect() const
	{
		if (_boundingObject)
		{
			return _boundingObject->getRect();
		}
		else
		{
			return CRect::makeRect(m_pSprite);
		}
	}

	Circle CUIButton::getCircle() const
	{
		return Circle::makeCircle(m_pSprite);
	}

	

	void CUIButton::Destroy()
	{

	}

	bool CUIButton::isTouched() const
	{
		if (m_bClicked && !SInputDirector::getInstance()->isTouching() && !m_bBefTouch)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	void CUIButton::setScale(const Vec2 &_scale)
	{
		CUI::setScale(_scale);

	}
}