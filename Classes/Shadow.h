#pragma once

class Shadow : public Fan::CUnit
{
private:
	GH::CGHSprite *mSprite;

	CLinearFunction mSizeIntepolation;
	CLinearFunction	mRotateInterpolation;

	float	mMaxHeight;
	float	mMinHeight;
	float	mOriHeight;
public:
	Shadow(const float &_max, const float &_min);

	virtual ~Shadow();

	void addSprite(GH::CGHSprite*);

	void Update(const float&) override;

	void setAnchorPoint(const Vec2&) override;
};