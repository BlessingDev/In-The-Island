#include "stdafx.h"

CCraftedItem::CCraftedItem(ItemCode _type, const float &_durability)
	: IconItem(_type), m_fDurability(_durability), m_fMaxDura(_durability)
{
	GH::CGHSprite *spirte = new GH::CGHSprite;
	spirte->initWithFile("ui/ingame/dur_bar/bar.png");
	mDurBar = new Fan::CUIBar(spirte, m_fDurability, false);
	mDurBar->Init();
}

CCraftedItem::~CCraftedItem()
{
	delete mDurBar;
}

void CCraftedItem::setDurability(float fDurability)
{
	m_fDurability = fDurability;
}

float CCraftedItem::getDurability() const
{
	return m_fDurability;
}

void CCraftedItem::Update(const float &_dt)
{
	IconItem::Update(_dt);

	mDurBar->setCurVal(m_fDurability);
	mDurBar->Update(_dt);
}

void CCraftedItem::setPosition(const Vec2 &_pos)
{
	IconItem::setPosition(_pos);
	mDurBar->setPosition(Vec2(_pos.x, _pos.y - 36));
}

void CCraftedItem::addChild(Node *_node)
{
	IconItem::addChild(_node);
	mDurBar->addChild(_node);
}

void CCraftedItem::removeFromParent()
{
	IconItem::removeFromParent();
	mDurBar->removeFromParent();
}