#pragma once

#include "CPathFindingObject.h"

class CPlayer : public CPathFindingObject
{
private:
	const int			mMaxState = 7;

	GH::CGHAnimation	**mNormalAni;	//!<현재 애니메이션
	GH::CGHAnimation	**mPickaxeAni;	//!<곡괭이 애니메이션
	GH::CGHAnimation	**mAxeAni;		//!<도끼 애니메이션
	Fan::CUnit			*mFighting;
	float				mAttackTime;
	float				_hunger;
	float				_health;
	float				mChkTime;
	float				mRange;
	CInventory			*mInven;
	CItem::ItemCode		mEquipedItem = CItem::ItemCode::kNone;
	bool				mIsAttack = false;
	int					mState;
private:
	bool mapCollision();

	GH::CGHAnimation *getCurAni() const;

	void setStateTo(const int&);
public:
	CPlayer();

	CPlayer(const float &_health, const float &_hunger, const CItem::ItemCode &_equip);
	
	~CPlayer();
public:
	/*
	@brief 이 클래스를 초기화하기 위함
	*/
	void Init();

	void InitAni();

	/*
	@brief 이 클래스를 업데이트하기 위함
	*/
	void Update(const float&);

	/*
	@brief 이 클래스의 BoundingBox를 얻기 위함
	@return CRect로 BoundingBox를 반환
	*/
	Fan::CRect getRect() const;
	
	Fan::Circle getCircle() const;

	void updateState(float dt);

	Vec2 updateShow(const float&);

	void addHealth(float __val);
	float getHealth() const;

	void addHunger(float __val);
	float getHunger() const;

	CInventory *getInventory() const;

	void setEquipedItem(CItem::ItemCode _code);

	CItem::ItemCode getEquipedItem() const;

	float getAttack() const;

	float getRange() const;

	bool isAttacking();

	/*
	@brief 공격함
	@return 중복시 false 아니면 true
	*/
	void attack(Fan::CUnit*);

	void disAttack();

	/*
	@brief 공격권한
	*/
	bool isAttackRight(Fan::CUnit*);

	void saveData() const;

	void readInventory();
};