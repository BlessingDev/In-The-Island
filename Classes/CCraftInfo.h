#pragma once

#include "CItem.h"

class CCraftInfo
{
private:
	int				mSize;
	CItem::ItemCode mTarget;
	CItem::ItemCode	mItems[2];
	int				mNeeded[2];
public:
	CCraftInfo(CItem::ItemCode);

	void addNeededItem(CItem::ItemCode, int);
	
	int getSize() const;

	CItem::ItemCode getTarget() const;

	CItem::ItemCode getItemTypeOnIndex(const int&) const;

	int getNumOnIndex(const int&) const;
};