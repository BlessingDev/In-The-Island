#include "stdafx.h"

Shadow::Shadow(const float &_max, const float &_min)
	: mMaxHeight(_max), mMinHeight(_min), mSprite(nullptr), mOriHeight(0.0f), CUnit(ObjectType::None)
{
	if (SGameDirector::getInstance()->getTime().getTime() < 12)
	{
		mSizeIntepolation.setFunction(Vec2(6, _max), Vec2(12, _min));
		mRotateInterpolation.setFunction(Vec2(6, 0), Vec2(12, -90));
	}
	else
	{
		mSizeIntepolation.setFunction(Vec2(12, _min), Vec2(18, _max));
		mRotateInterpolation.setFunction(Vec2(12, -90), Vec2(18, -180));
	}
}

Shadow::~Shadow()
{
}

void Shadow::addSprite(GH::CGHSprite *_sprite)
{
	CUnit::addSprite(_sprite);
	mSprite = _sprite;
	mOriHeight = _sprite->getContentSize().width;
}

void Shadow::Update(const float &_dt)
{
	CUnit::Update(_dt);
	CTimer time = SGameDirector::getInstance()->getTime();

	if (time.getTime() < 12)
	{
		mSizeIntepolation.setFunction(Vec2(6, mMaxHeight), Vec2(12, mMinHeight));
		mRotateInterpolation.setFunction(Vec2(6, 0), Vec2(12, -90));
	}
	else
	{
		mSizeIntepolation.setFunction(Vec2(12, mMinHeight), Vec2(18, mMaxHeight));
		mRotateInterpolation.setFunction(Vec2(12, -90), Vec2(18, -180));
	}

	if (time.isDay())
	{
		mSprite->setVisible(true);

		float curSize = mSizeIntepolation.getYFromFunc(time.getTime());

		setScale(Vec2(curSize / mOriHeight, getScaleByVec2().y));

		mSprite->setRotation(mRotateInterpolation.getYFromFunc(time.getTime()));
	}
	else
	{
		mSprite->setVisible(false);
	}
}

void Shadow::setAnchorPoint(const Vec2 &_anchor)
{
	if (_anchor != Vec2(0.0f, 0.5f))
	{
		log("Shadow::setAnchorPoint _anchor not (0, 0.5)");
		return;
	}
	CUnit::setAnchorPoint(_anchor);
}