#pragma once

#include "cocos2d.h"
#include "CMath.h"

USING_NS_CC;

class CLinearFunction
{
private:
	float			m_fA;	//!<ax+by+c=0의 a
	float			m_fB;	//!<ax+by+c=0의 b
	float			m_fC;	//!<ax+by+c=0의 c
public:
	CLinearFunction();

	/*
	@brief 이 클래스의 생성자
	/이 직선이 지날 두 직선으로 직선의 방정식 생성
	@param 두 점을 인자로 전달
	*/
	CLinearFunction(const cocos2d::Vec2 &cPos1, const cocos2d::Vec2 &cPos2);


	/*
	@brief 이 클래스의 생성자
	/이 직선이 지날 한 점과 기울기로 직선의 방정식 생성
	@param 이 직선이 지날 점과 기울기를 인자로 전달
	*/
	CLinearFunction(const cocos2d::Vec2 &cPos, const float &fSlope);

public:
	/*bool
	@brief 방정식을 재설정하기 위함
	/이 직선이 지날 두 직선으로 직선의 방정식 생성
	@param 두 점을 인자로 전달
	*/
	void setFunction(const cocos2d::Vec2&, const cocos2d::Vec2&);

	/*
	@brief 방정식을 재설정하기 위함
	/이 직선이 지날 한 점과 기울기로 직선의 방정식 생성
	@param 이 직선이 지날 점과 기울기를 인자로 전달
	*/
	void setFunction(const cocos2d::Vec2&, const float&);

	/*
	@brief 이 직선이 다른 직선과 만나는지 알기 위함
	@param 검사할 상대 직선을 인자로 전달
	@return 1이면 교차 0이면 평행 -1이면 일치
	*/
	int intersectsLine(const CLinearFunction&);

	/*
	@brief 다른 직선과의 교점을 구하기 위함
	/만나는지 만나지 않는지는 검사하지 않음 만나지 않을 경우 (0, 0) 반환
	@param 검사할 직성을 인자로 전달
	*/
	cocos2d::Vec2 getIntersectionPoint(const CLinearFunction&);

	/*
	@brief 이 진선이 특정한 점을 지나는가를 알기 위함
	@param 검사할 점의 좌표를 인자로 전달
	@return 점이 선 위에 있으면 0, 점이 선보다 아래에 있으면 -1, 점이 선보다 위에 있으면 1 반환
	*/
	int intersectsPoint(const cocos2d::Vec2&);

	/*
	@brief x좌표로 y좌표 얻어오기
	@param x좌표 float 형으로 전달
	*/
	float getYFromFunc(float fX);

	/*
	@brief y좌표로 x좌표를 얻어오기 위함
	@param y좌표를 인자로 전달
	*/
	float getXFromFunc(float fY);

	/*
	@brief Y축 방향으로 평행이동
	@param 이동시킬 값을 전달
	*/
	void parrarrelTranslationByY(const float&);

	/*
	@brief 함수에서 특정한 점에서 특정한 거리에 있는 점을 구함
	@param 원점을 전달
	@param 이동할 거리를 전달
	@param x축으로 양수 방향 이동인지 음수 방향 이동인지 전달
	@return 좌표를 반환
	*/
	Vec2 getVec2ByDis(Vec2 cOri, float fDis, bool bPlus);

	/*
	@brief 기울기를 받아온다.
	*/
	float getSlope() const;

	/*
	@brief 두 점 사이의 거리를 알기 위함
	@param 한 점을 인자로 전달
	@param 다른 한 점을 인자로 전달
	*/
	static float getDistanceByVec2(const Vec2&, const Vec2&);
};