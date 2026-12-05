#pragma once

#include "CNpc.h"
#include "CPlayer.h"

class Animal : public CNpc
{
private:
	int			mState;
	float		mRange;
	float		mHealth;
	float		mAttackTime;
	mutable float	mBefHealth;
	const float	mMaxHealth;
protected:
	const int			mMaxState = 8;

	GH::CGHAnimation**	mAni;
	Fan::CUnit*			mFighting;
	float		*AttackTime;
	bool		mIsAttack = false;
	CPlayer		*mPlayer;
	FiniteStateMachine	mSMachine;
protected:

	GH::CGHAnimation *getCurAni() const;

	void setStateTo(const int&);
public:
	Animal(CNpc::NPCType, const float&, const float&, const float&);

	void Init();

	bool mapCollision();

	Fan::Circle getCircle() const;

	Fan::CRect getRect() const;

	bool mapSeen();

	void addHealth(const float&);

	virtual void Update(const float&);

	float getHealth() const;

	float getRange() const;

	bool isAttacked() const;

	bool isAttacking();

	int getDeathState() const;

	void setPlayer(CPlayer*);

	Vec2 updateShow(const float&);
};