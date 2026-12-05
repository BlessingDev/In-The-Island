#pragma once

#include <deque>
#include <stack>
#include "CGameObject.h"
#include "STileDirector.h"
USING_NS_CC;

class CPathFindingMachine
{
private:
	std::deque<Vec2>				m_lCloseNode;	//!<선택된 경로
	std::stack<std::deque<Vec2>>	m_lOpenNode;	//!<선택 가능한 경로
	Vec2							m_cDetiny;		//!<저장된 목적지
	int								m_nDistance;	//!<한 번에 이동할 거리
	Fan::CUnit						*m_pObject;		//!<이 머신을 소유 중인 오브젝트
	STileDirector					*m_pTileDirector;//!<이 머신의 타일 관리자
private:
	void setTargetIntheTile(const Fan::CRect&, const cocos2d::Vec2&);

	bool isDetination(const Vec2&, const Vec2&);
public:
	CPathFindingMachine(int nDis, Fan::CUnit *pObject)
		: m_nDistance(nDis), m_pObject(pObject)
	{
		m_pTileDirector = new STileDirector();
		m_pTileDirector->setUnit(pObject);
	}
	
	CPathFindingMachine(const CPathFindingMachine &copy)
	{
		m_lCloseNode = copy.m_lCloseNode;
		m_lOpenNode = copy.m_lOpenNode;
		m_cDetiny = copy.m_cDetiny;
		m_nDistance = copy.m_nDistance;
	}

	/*
	@brief 이 클래스의 초기와하기 위함
	@param 목표로할 지점을 전달
	@param 레이어 보정이 필요한지?
	*/
	void Init(const Vec2&, const bool& = true);

	/*
	@brief 이 머신이 한번에 이동하는 거리를 설정하기 위함
	@param 설정할 값을 인자로 전달
	*/
	void setDistance(int);

	/*
	@brief 이 머신이 한번에 이동하는 거리를 알기 위함
	@param 값을 int로 반환
	*/
	int getDistance() const;

	/*
	@brief 길찾기 하기 위함
	*/
	bool findPath();

	/*
	@brief 현재 등록된 경로를 해제
	*/
	void deletePath();

	/*
	@breif 타일맵 상에서 충돌처리 및 길찾기 수행하기 위함
	@param 도착 지점을 인자로 전달
	*/
	bool findPathByTile();

	/*
	@brief 길을 갖고 오기 위함
	@return 현재 경로의 다음 좌표를 반환
	@return 경로가 없을 경우 오브젝트의 현재 위치 반환
	*/
	Vec2 getPath();

	/*
	@brief 목적지를 얻어오기 위함
	*/
	Vec2 getDestiny() const;

	/*
	@brief 두 좌표에 대하여 특정 점에 대한 거리를 비교하기 위함
	@param 비교할 좌표1
	@param 비교할 좌표2
	@return 좌표1이 가까울 경우 true 반환
	@return 좌표2가 가까울 경우 false 반환
	*/
	bool sortByDis(const Vec2&, const Vec2&);
};