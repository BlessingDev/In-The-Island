#pragma once

#include "Animal.h"

class NonAttackAnimal : public Animal
{
private:
	float	mLimitTime;
	float	mCurTime;
	IState *mState;
public:
	/*
	@brief 타입, 속도, 체력, 범위(탐지)
	*/
	NonAttackAnimal(CNpc::NPCType, const float&, const float&, const float&);

	void Update(const float&);

	void initTime();

	void setPlayer(CPlayer*);

	bool detectPlayer();

	void setRandLimit();

	void setCurTime(const float&);
	
	float getLimitTime() const;

	float getCurTime() const;

	Vec2 getRandPosAwayPlayer() const;

	void setState(const std::string&);
};