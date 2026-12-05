#pragma once

#include "CUnit.h"

class CPlant : public Fan::CUnit
{
public:
	enum PlantType
	{
		kBamboo,
		kBigTree,
		kTree,
		kSmallTree,
		kRaspBerry,
		kRock
	};
	enum PlantGrowth
	{
		Sprout,
		Adult
	};
private:
	PlantType	m_eType;
	PlantGrowth	m_eGrowth;
protected:
	const int			mMaxState = 2;

	GH::CGHAnimation	*mAni;
	mutable float		mBefHealth;
	float				mHealth;
	int					mState;
	CTimer				_plantedTime;
private:
public:
	CPlant(PlantType eType, PlantGrowth eGrowth, const CTimer &cTime, const float &_health);

	void Init();

	/*
	@brief 이 클래스의 업데이트 함수
	/성장 여부를 업데이트 함
	*/
	void Update(const float&);

	void UpdateShow();

	void addHealth(const float&);

	float getHealth() const;

	/*
	@brief 식물을 성장시킴
	*/
	virtual void Grow();

	/*
	@brief 멤버변수 Type에 접근하기 위함
	@return Type을 반환
	*/
	PlantType getPlantType() const;
	
	/*
	@brief 멤버변수 Growth에 접근하기 위함
	@return Growth를 반환
	*/
	PlantGrowth getGrowth() const;

	CTimer getPlantedTime() const;

	void setPlantedTime(const CTimer&);

	bool isAttacked() const;

	/*
	@brief 이 객체의 boundingBox를 얻기 위함
	@return CRect로 반환
	*/
	Fan::CRect getRect() const;

	Fan::Circle getCircle() const;
};