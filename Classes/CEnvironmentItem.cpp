#include "stdafx.h"

CEnvironmentItem::CEnvironmentItem(ItemCode _code)
	: IconItem(_code), m_nNumOfItem(0)
{
	mLabel = new LabelTTF();
	mLabel->initWithString("1", "Ariel", 30);
}

CEnvironmentItem::CEnvironmentItem(ItemCode _code, const int &_num)
	: IconItem(_code), m_nNumOfItem(_num)
{
	mLabel = new LabelTTF();
	mLabel->initWithString("1", "Ariel", 30);
}

CEnvironmentItem::~CEnvironmentItem()
{
	mLabel->removeFromParent();
	delete mLabel;
}

void CEnvironmentItem::addNum()
{
	m_nNumOfItem++;
}

void CEnvironmentItem::MinNum()
{
	if (m_nNumOfItem > 0)
	{
		m_nNumOfItem--;
	}
}

int CEnvironmentItem::getNum() const
{
	return m_nNumOfItem;
}

void CEnvironmentItem::setLabelRed()
{
	mLabel->setColor(ccc3(255, 0, 0));
}

void CEnvironmentItem::Update(const float &_dt)
{
	IconItem::Update(_dt);

	char str[12];

	sprintf(str, "%d", m_nNumOfItem);
	mLabel->setString(str);
}

void CEnvironmentItem::addChild(Node *_node)
{
	IconItem::addChild(_node);
	_node->addChild(mLabel);
}

void CEnvironmentItem::setZOrder(const float &_z)
{
	IconItem::setZOrder(_z);
	mLabel->setZOrder(_z + 1);
}

void CEnvironmentItem::setPosition(const Vec2 &_pos)
{
	IconItem::setPosition(_pos);
	mLabel->setPosition(Vec2(_pos.x + 24, _pos.y - 24));
}

void CEnvironmentItem::removeFromParent()
{
	IconItem::removeFromParent();
	mLabel->removeFromParent();
}