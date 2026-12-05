#include "stdafx.h"

NS_FAN_BEGIN

Circle::Circle()
	: m_fRadius(0.0f)
{

}

Circle::Circle(const float &_rad, const Vec2 &_cen)
	: m_fRadius(_rad), m_cCenter(_cen)
{

}

void Circle::setRadius(const float &f)
{
	m_fRadius = f;
}

float Circle::getRadius() const
{
	return m_fRadius;
}

void Circle::setCenter(const Vec2 &cPos)
{
	m_cCenter = cPos;
}

Vec2 Circle::getCenter() const
{
	return m_cCenter;
}

bool Circle::intersectsCircle(const Circle &cCircle)
{
	Vec2 thisPos = getCenter();
	Vec2 thatPos = cCircle.getCenter();

	int fHeight = thisPos.y - thatPos.y;
	int fWidth = thisPos.x - thatPos.x;
	int fSlope = getRadius() + cCircle.getRadius();

	int a = fHeight*fHeight;
	int b = fWidth*fWidth;
	int c = fSlope*fSlope;

	if (a + b <= c)
	{
		return true;
	}
	else
	{
		return false;
	}
}

Fan::CRect Circle::intersectsError(const Circle &_circle)
{
	CRect error;
	if (this->intersectsCircle(_circle))
	{
		error.m_cSize.width = this->getMaxX() - _circle.getMinX();
		error.m_cSize.height = this->getMinX() - _circle.getMaxX();
		error.m_cOriPos.x = this->getMaxY() - _circle.getMinY();
		error.m_cOriPos.y = this->getMinY() - _circle.getMaxY();
	}
	return error;
}

bool Circle::containsPoint(Vec2 cPos) const
{
	Vec2 thisPos = this->m_cCenter;

	int fHeight = thisPos.y - cPos.y;
	int fWidth = thisPos.x - cPos.x;
	int fSlope = getRadius();

	if ((fHeight*fHeight) + (fWidth*fWidth) <= (fSlope*fSlope))
	{
		return true;
	}
	else
	{
		return false;
	}
}

Vec2 Circle::getRandomPoint() const
{
	Vec2 pos;
	
	random_device rnd;

	while (1)
	{
		pos.x = rnd() % (int)m_fRadius * 2 + getMinX();
		pos.y = rnd() % (int)m_fRadius * 2 + getMinY();



		if (containsPoint(pos))
		{
			return pos;
		}
	}
}

float Circle::getMaxX() const
{
	return m_cCenter.x + m_fRadius;
}

float Circle::getMinX() const
{
	return m_cCenter.x - m_fRadius;
}

float Circle::getMaxY() const
{
	return m_cCenter.y + m_fRadius;
}

float Circle::getMinY() const
{
	return m_cCenter.y - m_fRadius;
}

Circle Circle::makeCircle(Node *pNode)
{
	Node *pParent = pNode;

	CRect rect = CRect::makeRect(pNode);

	float rad = rect.getDiagonal() / 2;

	return Circle(rad, rect.m_cOriPos);
}

NS_FAN_END