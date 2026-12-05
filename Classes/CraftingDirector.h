#pragma once

#include "CCraftInfo.h"

class CraftingDirector
{
private:
	std::vector<CCraftInfo> mCInfos;
public:
	CraftingDirector();

	~CraftingDirector();

	void addInfo(const CCraftInfo&);

	CCraftInfo getInfo(CItem::ItemCode);

	void clear();
};