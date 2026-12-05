#pragma once

#include "IconItem.h"

class CEnvironmentItem : public IconItem
{
public:
	CEnvironmentItem(ItemCode eCode);

	CEnvironmentItem(ItemCode _code, const int &_num);

	~CEnvironmentItem();
private:
	int m_nNumOfItem;
	LabelTTF	*mLabel;
public:
	/*
	@brief 멤버변수 NumOfItem을 +1하기 위함
	*/
	void addNum();

	/*
	@brief 멤버변수 NumOfItem을 -1하기 위함(0 미만 예외처리)
	*/
	void MinNum();

	/*
	@brief 멤버변수 NumOfItem에 접근하기 위함
	@return NumOfItem을 반환
	*/
	int getNum() const;

	void setLabelRed();

	void Update(const float &_dt) override;

	void addChild(Node*) override;

	void setZOrder(const float &) override;

	void setPosition(const Vec2 &) override;

	void removeFromParent() override;
};