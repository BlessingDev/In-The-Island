#pragma once

#include "CUIPopup.h"
#include "CUIButton.h"
#include "CInventory.h"
#include "InterActionDirector.h"

class CUIInventoryPopup : public Fan::CUIPopup
{
private:
	GH::CGHSprite	*m_pSprite;		//!<배경 스프라이트
	Fan::CUIButton	*m_pEquipItem;	//!<장비 아이템 버튼
	GH::CGHSprite	*m_pEquipSprite;//!<장비 아이템 스프라이트
	Fan::CUIButton	*m_pConsumption;//!<소비 아이템 버튼
	GH::CGHSprite	*m_pConsumeSprite;	//!<소비 아이템 스프라이트
	Fan::CUIButton	*m_pEtc;		//!<기타 아이템 버튼
	GH::CGHSprite	*m_pEtcSprite;	//!<기타 아이템 스프라이트
	Fan::CUIButton	*m_pCraft;		//!<조합 아이템 버튼
	GH::CGHSprite	*m_pCraftSprite;//!<조합 아이템 스프라이트
	Fan::CUIButton	*mExit;
	GH::CGHSprite	*mExplain;		//!<설명 스프라이트
	Fan::CUIButton	*mUse;			//!<장착/사용하기 버튼
	Fan::CUIButton	*mThrow;			//!<버리기 버튼
	Fan::CUIButton	*mNoneUse;
	Fan::CUIButton	*mNoneThrow;
	CItem::ItemCode	mExplainCode = CItem::kNone;

	bool			mIsCraft = false;
	Fan::CUIButton	*mCraft = nullptr;
	GH::CGHSprite	*mCraftBackground = nullptr;
	GH::CGHSprite	*mCraftExplain = nullptr;
	GH::CGHSprite	*mCraftItem = nullptr;
	GH::CGHSprite	*mNeededItem[3];
	CItem			*mNeededItems[3];
	std::vector<CItem*> m_vItems;	//!<현재 갖고 있는 아이템들
	InterActionDirector*mIntActDirector;
	CPlayer				*mPlayer;
	Vec2				m_cTIlePos;	//!<현재의 위치
	Vec2				m_cMaxTile;	//!<인벤토리창 전체 크기
	Vec2				m_cBasePos;	//!<기초 위치
	Size				m_cItemSize;//!<아이템의 크기
public:
	CUIInventoryPopup(CPlayer *pInv, InterActionDirector *_iADir, Vec2 cMaxPos, Size cItemSize, Vec2 cBasePos)
		: CUIPopup(true), m_pSprite(nullptr), m_pEquipItem(nullptr), m_pConsumption(nullptr), mIntActDirector(_iADir),
		m_pEtc(nullptr), m_pCraft(nullptr), mPlayer(pInv), m_cMaxTile(cMaxPos), m_cItemSize(cItemSize), m_cBasePos(cBasePos)
	{

	}
	~CUIInventoryPopup()
	{
		removePopup();
	}

	Fan::CRect getRect() const;

	void initItems(const bool&);

	void Update(const float&);

	void UpdateCraft(const float&);

	void createPopup();

	void removePopup();

	void addItem(CItem*);

	/*
	@brief 장비아이템 버튼이 터치되었을 때의 반응을 위함
	@param 버튼을 인자로 전달
	*/
	void equipTouched(Fan::CGameObject*);

	/*
	@brief 소비아이템 버튼이 터치되었을 때의 반응을 위함
	@parma 버튼을 인자로 전달
	*/
	void consumeTouched(Fan::CGameObject*);

	void etcTouched(Fan::CGameObject*);

	void craftTouched(Fan::CGameObject*);
};