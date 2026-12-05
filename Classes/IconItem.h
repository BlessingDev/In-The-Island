/*
@작성자 : 박준호
@작성일 : 2014.12.20
@수정 목록 :
2015.1.19
- initButton에 CInventory*인자 추가
*/
#pragma once

#include "CItem.h"
#include "CUIButton.h"

class IconItem : public CItem
{
private:
	Fan::CUIButton	*_button;
public:
	IconItem(CItem::ItemCode eType);

	void initButton(const bool &isQuick, CInventory*);

	void Update(const float &dt) override;
};