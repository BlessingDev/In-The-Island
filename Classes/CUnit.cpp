#include "stdafx.h"

NS_FAN_BEGIN
void CUnit::addSprite(GH::CGHSprite *_sprite)
{
	mSpriteComponents.push_back(_sprite);
}

void CUnit::addAnimation(GH::CGHAnimation *_ani)
{
	mAnimationComponents.push_back(_ani);
}

void CUnit::UpdateBefPos()
{
	mBefPos.push_back(getPosition());
	if (mBefPos.size() > 30)
	{
		mBefPos.pop_front();
	}
}

void CUnit::rollbackToBefPos()
{
	if (!mBefPos.empty())
	{
		Vec2 pos = mBefPos.back();
		setPosition(pos);
		mBefPos.pop_back();
	}
}

Vec2 CUnit::peekBefPos()
{
	Vec2 pos;
	if (!mBefPos.empty())
		pos = mBefPos.back();
	return pos;
}

void CUnit::InitWithSprite(GH::CGHSprite* __sprite)
{
	addSprite(__sprite);
	setPosition(__sprite->getPosition());
	setVisible(__sprite->isVisible());
	setScale(Vec2(__sprite->getScaleX(), __sprite->getScaleY()));
	setZOrder(__sprite->getZOrder());
	setAnchorPoint(__sprite->getAnchorPoint());
	setRotation(__sprite->getRotation());
}

void CUnit::initWithAni(GH::CGHAnimation* __ani)
{
	addAnimation(__ani);
	setPosition(__ani->getPosition());
	setVisible(__ani->getVisible());
	setScale(__ani->getScale());
	setZOrder(__ani->getLayer());
	setAnchorPoint(__ani->getAnchorPosition());
	setRotation(__ani->getRotation());
}

void CUnit::setParent(CUnit *pUnit)
{
	m_pUParent = pUnit;
}

void CUnit::addControlNode(Node *_node)
{
	mControlNode = _node;
}

void CUnit::Update(const float &dt)
{
	UpdateTransForm(dt);
}

void CUnit::UpdateTransForm(const float &dt)
{
	for (auto iter = mAnimationComponents.begin(); iter != mAnimationComponents.end(); iter++)
	{
		GH::CGHAnimation *ani = (*iter);
		ani->AnimationUpdate(dt);
		if (ani->getPosition() != Vec2(getPosition().x, getPosition().y))
		{
			ani->setPosition(Vec2(getPosition().x, getPosition().y));
		}
		if (ani->getScale() != getScaleByVec2())
		{
			ani->setScale(getScaleByVec2());
		}
		if (ani->getVisible() != isVisible())
		{
			ani->setVisible(isVisible());
		}
		if (ani->getZOrder() != getZOrder())
		{
			ani->setZOrder(getZOrder());
		}
		if (ani->getAnchorPosition() != getAnchorPoint())
		{
			ani->setAnchorPositon(getAnchorPoint());
		}
		if (ani->getOpacity() != getOpacity())
		{
			ani->setOpacity(getOpacity());
		}
	}
	for (auto iter = mSpriteComponents.begin(); iter != mSpriteComponents.end(); iter++)
	{
		GH::CGHSprite *sprite = (*iter);
		if (sprite->getPosition() != Vec2(getPosition().x, getPosition().y))
		{
			sprite->setPosition(Vec2(getPosition().x, getPosition().y));
		}
		if (Vec2(sprite->getScaleX(), sprite->getScaleY()) != getScaleByVec2())
		{
			sprite->setScaleX(getScaleByVec2().x);
			sprite->setScaleY(getScaleByVec2().y);
		}
		if (sprite->getRotation() != getRotation())
		{
			//m_pSpriteComponents[i]->setRotation(getRotation());
		}
		if (sprite->isVisible() != isVisible())
		{
			sprite->setVisible(isVisible());
		}
		if (sprite->getZOrder() != getZOrder())
		{
			sprite->setZOrder(getZOrder());
		}
		if (sprite->getAnchorPoint() != getAnchorPoint())
		{
			sprite->setAnchorPoint(getAnchorPoint());
		}
		if (sprite->getOpacity() != getOpacity())
		{
			sprite->setOpacity(getOpacity());
		}
	}
	if (mControlNode)
	{
		if (mControlNode->getPosition() != getPosition())
		{
			mControlNode->setPosition(getPosition());
		}
	}
}

Circle CUnit::getCircle() const
{
	return Circle(1.0f, Vec2::ZERO);
}

Size CUnit::getContentSize() const
{
	return getRect().m_cSize;
}

bool CUnit::deleteAnimation(GH::CGHAnimation *pAni)
{
	for (auto iter = mAnimationComponents.begin(); iter != mAnimationComponents.end(); iter++)
	{
		if (pAni == (*iter))
		{
			mAnimationComponents.erase(iter);
			delete pAni;
			return true;
		}
	}
	return false;
}

bool CUnit::deleteSprite(GH::CGHSprite *pSprite)
{
	for (auto iter = mSpriteComponents.begin(); iter != mSpriteComponents.end(); iter++)
	{
		if (pSprite == (*iter))
		{
			mSpriteComponents.erase(iter);
			pSprite->removeFromParent();
			delete pSprite;
			return true;
		}
	}
	return false;
}

void CUnit::addChild(Node *pNode)
{
	mNode = pNode;
	for (auto iter = mAnimationComponents.begin(); iter != mAnimationComponents.end(); ++iter)
	{
		(*iter)->addChild(pNode);
	}
	for (auto iter = mSpriteComponents.begin(); iter != mSpriteComponents.end(); ++iter)
	{
		pNode->addChild((*iter));
	}
}

void CUnit::addChild(CUnit *pUnit)
{
	mChildrenComponents.push_back(pUnit);
	pUnit->setParent(this);
}

void CUnit::removeFromParent()
{
	m_pUParent = nullptr;
	for (auto iter = mSpriteComponents.begin(); iter != mSpriteComponents.end(); iter++)
	{
		(*iter)->removeFromParent();
	}
	for (auto iter = mAnimationComponents.begin(); iter != mAnimationComponents.end(); iter++)
	{
		(*iter)->removeFromParent();
	}
}

CUnit *CUnit::getParent() const
{
	return m_pUParent;
}

Node *CUnit::getNode() const
{
	return mNode;
}

void CUnit::changeAnimation(GH::CGHAnimation **_dest, GH::CGHAnimation *_ani)
{
	bool chk = deleteAnimation(*_dest);

	if (chk)
	{
		*_dest = _ani;
		addAnimation(_ani);
		_ani->addChild(mNode);
	}
}

void CUnit::setStop(bool _stop)
{
	m_bStop = _stop;
}

bool CUnit::isStop() const
{
	return m_bStop;
}

NS_FAN_END