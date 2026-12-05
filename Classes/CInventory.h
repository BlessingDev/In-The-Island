#pragma once

#include "CUIButton.h"
#include "CItem.h"
#include "CUIPopup.h"

#define MAX_QUICKON_ITEM 3
#define MAX_ITEM_CODE 30

class CInventory
{
private:
	CItem::ItemCode			m_eCode;	//!<선택된 아이템
	std::vector<CItem*>		m_vItems;	//!<인벤토리에 들어있는 아이템들
	Fan::CUIButton*			m_vQuickOn[3];	//!<퀵온된 아이템배경
	GH::CGHSprite*			mQuickOnSprite[3];
	std::vector<CItem*>		mQuickonItems;	//!<퀵온된 아이템들
	CItem*					mTouchedQuickonItem;
private:
	void addQuickon(Fan::CUIButton *_button);
public:
	CInventory();

	~CInventory();
	
	void Update(const float&);

	void initSelect();

	void initQuickOn(Layer*);

	/*
	@brief 아이템의 개수를 추가하기 위함 (없으면 생성)
	@param 추가할 아이템의 코드를 인자로 전달
	*/
	void addItem(CItem::ItemCode);

	void addItem(CItem*);

	void addQuickon(CItem*, const int &_idx);

	/*
	@brief 아이템의 개수를 차감하기 위함 (없으면 에러 반환)
	@param 차감할 아이템의 코드을 인자로 전달
	*/
	void minItem(CItem::ItemCode);

	/*
	@brief InventoryPopup에 소유 중인 장비 아이템을 등록하기 위함
	@param Popup을 인자로 전달
	*/
	void showEquip(Fan::CUIPopup*);
	
	void showConsume(Fan::CUIPopup*);

	void showEtc(Fan::CUIPopup*);

	void showCraft(Fan::CUIPopup*);

	/*
	@brief 특정한 Item이 인벤토리에 존재하는지 알기 위함
	@param 아이템의 코드를 인자로 전달
	@return 존재하면 true 아니며 false를 반환
	*/
	bool isExist(CItem::ItemCode);

	bool isExist(CItem::ItemCode, const int&);

	/*
	@brief 선택된 퀵온 아이템을 알기 위함
	@return 멤버변수 Quickon을 반환
	*/
	CItem::ItemCode getSelectedQuickon() const;

	/*
	@brief 선택된 아이템을 반환
	*/
	CItem::ItemCode getSelectedItem() const;

	bool craft(const CCraftInfo&);

	/*
	@brief 인벤토리 상의 아이템이 검색되었을 때의 반응을 위함
	@param 이 버튼의 아이템을 인자로 전달
	*/
	void itemTouched(Fan::CGameObject*);

	/*
	@brief 퀵온 상의 아이템이 선택되었을 때의 반응을 위함
	@param 이 버튼의 아이템을 인자로 전달
	*/
	void quickOnTouched(Fan::CGameObject*);

	void quickOnButtonTouched(Fan::CGameObject*);

	void saveData() const;
};