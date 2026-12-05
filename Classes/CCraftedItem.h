#pragma once

#include "IconItem.h"

class CCraftedItem : public IconItem
{
public:
	CCraftedItem(ItemCode eType, const float &fDurability = 100);

	CCraftedItem(const CCraftedItem &_copy);

	~CCraftedItem();
private:
	float			m_fDurability;	//!<이 아이템의 현재 내구도
	float			m_fMaxDura;		//!<이 아이템의 최대 내구도
	Fan::CUIBar*	mDurBar;
public:
	/*
	@brief 멤버변수 Durability에 접근하기 위함
	@param Durability에 대입할 값을 인자로 전달
	*/
	void setDurability(float);

	/*
	@brief 멤버변수 Durability에 접근하기 위함
	@return Durability의 값을 반환
	*/
	float getDurability() const;

	void Update(const float&) override;

	void setPosition(const Vec2&) override;

	void addChild(Node*) override;

	void removeFromParent() override;
};