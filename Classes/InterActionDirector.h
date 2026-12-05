#pragma once

#include "CPlayer.h"
#include "AttackAnimal.h"
#include "PlantCollector.h"
#include "ItemDirector.h"

class InterActionDirector
{
private:
	CPlayer	*mPlayer;
	std::vector<bool> mFought;
	bool mIsInteract;
	std::vector<Fan::CUnit*> mFighting; //플레이어의 교전 대상
	Fan::CUnit *mInteract; //플레이어의 상호작용 대상
	std::vector<CPlant*> mSPlant;
	PlantCollector *mPCollector;
	ItemDirector *mItemDirector;
public:
	InterActionDirector(CPlayer*, PlantCollector*, ItemDirector*);

	~InterActionDirector();

	void interactUnit(const bool &_attack, Fan::CUnit*);

	void attackPlayer(Fan::CUnit*);

	void disAttackPlayer(Fan::CUnit*);
	
	void Update(const float&);

	void killed(Fan::CUnit*);

	void objectPlant(Fan::CUnit*);

	void playerItem(CItem*);

	void playerPlant(CPlant*);
	
	void interactItem(CItem::ItemCode);
};