#pragma once

#include "Animal.h"

class AttackAnimal : public Animal
{
private:
	bool mMoving;
	bool mAttacking;
	float mCurTime;
	float mLimitTime;
	float mAttack;
	IState *mState;
public:
	/*
	@param 타입, hp, 속도, 범위, 공력력
	*/
	AttackAnimal(NPCType, const float&, const float&, const float&, const float&);

	void initTime();

	bool detectPlayer() const;

	void attack(Fan::CUnit*);

	void disAttack();

	void Update(const float&);

	CPlayer *getPlayer() const;

	void setRandLimit();

	float getLimitTime() const;

	float getCurTime() const;

	float getAttack() const;

	void setCurTime(const float&);

	void setState(const std::string&);
};