#include "stdafx.h"

namespace Fan
{
	CUILabel::CUILabel(const std::string &_str)
		: m_strFileName(_str), mStart(nullptr), mEnd(nullptr), mLength(0)
	{
	}

	CUILabel::~CUILabel()
	{
		GH::CGHSprite *sprite = mEnd;
		while (mEnd != mStart)
		{
			GH::CGHSprite *pSprite = dynamic_cast<GH::CGHSprite*>(sprite->getParent());
			sprite->removeFromParent();
			delete sprite;
			sprite = pSprite;
		}
		m_strFileName.clear();
	}

	void CUILabel::Init()
	{

	}

	Fan::CRect CUILabel::getRect() const
	{
		if (mStart)
		{
			CRect rect = Fan::CRect::makeRect(mStart);
			return rect*mLength;
		}
		else
		{
			return CRect();
		}
	}

	void CUILabel::addSprite()
	{
		if (!mStart)
		{
			mStart = new GH::CGHSprite;
			mEnd = mStart;
			CUnit::addSprite(mStart);
		}
		else
		{
			GH::CGHSprite *end = mEnd;
			mEnd = new GH::CGHSprite;
			end->addChild(mEnd);
		}
		mLength++;
	}

	void CUILabel::minSprite()
	{
		if (!mStart)
			return;
		else
		{
			if (mStart == mEnd)
			{
				deleteSprite(mStart);
				mStart = nullptr;
				mEnd = nullptr;
			}
			else
			{
				GH::CGHSprite *del = mEnd;
				mEnd = dynamic_cast<GH::CGHSprite*>(mEnd->getParent());
				del->removeFromParent();
				delete del;
			}
			mLength--;
		}
	}

	void CUILabel::arrangeSprites()
	{
		if (mLength > 0)
		{
			mStringSize.height = mStart->getContentSize().height;
			mStringSize.width = mStart->getContentSize().width;

			GH::CGHSprite *sprite = mEnd;
			while (mStart != sprite)
			{
				Node *pNode = sprite->getParent();

				if (!pNode)
				{
					log("CUILabel::arrangeSprites() / parent not exist!");
					return;
				}

				Size pSize = pNode->getContentSize();
				Size size = sprite->getContentSize();

				sprite->setPosition(Vec2(pSize.width + size.width / 2, size.height / 2));

				mStringSize.width += size.width;

				sprite = dynamic_cast<GH::CGHSprite*>(pNode);

				if (!sprite)
				{
					log("CUILabel::arrangeSprites() / parent not GH::CGHSprite*");
					return;
				}
			}
		}
	}

	void CUILabel::setStringAt(const int &_idx, const char &_cha)
	{
		if (_idx >= mLength)
		{
			log("CUILabel::setStringAt / _idx bigger than mLength");
			return;
		}

		GH::CGHSprite *sprite = mEnd;

		for (int i = 0; i < mLength - (_idx + 1); i++)
		{
			sprite = dynamic_cast<GH::CGHSprite*>(sprite->getParent());

			if (!sprite)
			{
				log("CUILabel::setStringAt() / parent not GH::CGHSprite*");
				return;
			}
		}

		String *fileName = String::createWithFormat("%s%c.png", m_strFileName.c_str(), _cha);

		if (!sprite->initWithFile(fileName->getCString()))
		{
			sprite->setTexture(fileName->getCString());
		}
	}

	void CUILabel::Update(const float &dt)
	{
		CUnit::Update(dt);
		arrangeSprites();

		float dif = 0.0f;

		if (mLength > 0)
		{
			dif = getContentSize().width / 2 - mStart->getContentSize().width / 2;
		}

		//CUI::setPosition(Vec2(mOriPos.x - dif, mOriPos.y));
	}

	void CUILabel::setString(const std::string &str)
	{
		if (mString != str)
		{
			while (mLength < str.size())
			{
				addSprite();
			}
			while (mLength > str.size())
			{
				minSprite();
			}
			int i = 0;
			for (auto iter = str.begin(); iter != str.end(); iter++, i++)
			{
				setStringAt(i, (*iter));
			}
		}
		mString = str;
	}

	Size CUILabel::getContentSize() const
	{
		return mStringSize;
	}

	void CUILabel::setPosition(const Vec2 &_pos)
	{
		CUI::setPosition(_pos);
		mOriPos = _pos;
	}
}