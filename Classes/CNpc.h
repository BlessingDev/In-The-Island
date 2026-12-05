#pragma once

#include "CUnit.h"

class CNpc : public CPathFindingObject
{
public:
	enum NPCType
	{
		kWolf = 1,
		kPig,
		kBear,
		kChicken,
		kRabbit,
		kDeer,
		kSheep,
		kGoat
	};
protected:
	NPCType		mType;		//!<어떤 npc인가
public:
	CNpc(NPCType eType, float _speed) 
		: CPathFindingObject(ObjectType::NPC, _speed), mType(eType)
	{

	}

	NPCType getNPCType() const;
};