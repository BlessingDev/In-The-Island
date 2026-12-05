#include "stdafx.h"

CCraftInfo::CCraftInfo(CItem::ItemCode _target)
	: mTarget(_target), mSize(0)
{
	for (int i = 0; i < 2; i++)
	{
		mItems[i] = CItem::ItemCode::kNone;
		mNeeded[i] = 0;
	}
}

void CCraftInfo::addNeededItem(CItem::ItemCode _code, int _num)
{
	if (mSize < 2)
	{
		mItems[mSize] = _code;
		mNeeded[mSize] = _num;
		mSize++;
	}
}

int CCraftInfo::getSize() const
{
	return mSize;
}

CItem::ItemCode CCraftInfo::getTarget() const
{
	return mTarget;
}

CItem::ItemCode CCraftInfo::getItemTypeOnIndex(const int &_idx) const
{
	if (_idx < mSize)
	{
		return mItems[_idx];
	}
}

int CCraftInfo::getNumOnIndex(const int &_idx) const
{
	if (_idx < mSize)
	{
		return mNeeded[_idx];
	}
}