#pragma once

#include "CUnit.h"
#include "CPathFindingMachine.h"

class CPathFindingObject : public Fan::CUnit
{
private:
	CPathFindingMachine *m_cMachine;
	float				m_fSpeed;
	bool				m_bTargeted;
	CLinearFunction		m_cLine;
	Vec2				m_cTargetPos;
public:
	CPathFindingObject(ObjectType eType, float fSpeed)
		: CUnit(eType), m_cMachine(nullptr), m_fSpeed(fSpeed), m_bTargeted(false)
	{
		Init();
	}

	~CPathFindingObject()
	{
		delete m_cMachine;
	}

	void Init();

	/*
	@brief 이 객체의 길찾기 머신의 경로를 초기화하기 위함
	*/
	void initPath(Vec2, const bool& = true);

	/*
	@brief 이 객체의 길찾기 머신에게 새로운 길찾기를 시키기 위함
	@param 경로의 목적지의 좌표를 인자로 전달
	*/
	void setPath(Vec2, const bool & = true);

	void deletePath();

	/*
	@brief 이 객체의 길찾기 머신이 가지고 있는 다음 경로를 반환
	@return 이 객체의 머신이 경로를 가지고 있을 시에 다음 경로를 반환
	@return 머신이 경로를 가지고 있지 않으면 객체의 현재 위치를 반환
	*/
	Vec2 getPath();

	Vec2 getDestiny() const;

	float getSpeed() const;

	Vec2 getNextPos(const float&);

	void setTargetPos(const Vec2&);
};