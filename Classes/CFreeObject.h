#pragma once

#include "CUnit.h"

class CFreeObject : public Fan::CUnit
{
protected:
	GH::CGHSprite		*m_pSprite;	//!<메인 스프레이트

private:
	/*
	@brief 기본 초기화 변수 아무런 역활도 안함
	*/
	void Init();

	/*
	@brief 소멸자에서 불려지는 변수
	*/
	void Destroy();
public:
	CFreeObject(ObjectType eType) : CUnit(eType)
	{
		m_pSprite = nullptr;
	}

	~CFreeObject()
	{
		Destroy();
	}

	/*
	@brief 객체의 사각형에 접근함
	@return CRect로 바운딩박스 반환
	*/
	Fan::CRect getRect() const;

	Fan::Circle getCircle() const;

	/*
	@brief 객체의 업데이트 함수
	@param delta값 전달
	*/
	void Update(const float&);

	/*
	@brief AnimationComponent 멤버변수에 push_back함
	@param push_back할 Animation클래스의 포인터 전달
	*/
	void addAnimation(GH::CGHAnimation*);

	/*
	@brief SpriteComponent 멤버변수에 push_back함
	@param push_back할 Sprite클래스의 포인터 전달
	*/
	void addSprite(GH::CGHSprite*);
};