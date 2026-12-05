#include "stdafx.h"

CraftingDirector::CraftingDirector()
{

}

CraftingDirector::~CraftingDirector()
{
	mCInfos.clear();
}

void CraftingDirector::addInfo(const CCraftInfo &_info)
{
	mCInfos.push_back(_info);
}

CCraftInfo CraftingDirector::getInfo(CItem::ItemCode _code)
{
	for (auto iter = mCInfos.begin(); iter != mCInfos.end(); iter++)
	{
		CCraftInfo info = (*iter);
		if (info.getTarget() == _code)
			return info;
	}
	return CCraftInfo(_code);
}