#pragma once
#include "CFreeObject.h"
#include "CUIIntCounting.h"

class CItem : public CFreeObject
{
public:
	enum ItemCode
	{
		kNone,
		//장비
		kCrub,
		kAxe,
		kPickAxe,
		kBambooSpear,
		kCanineSpear,
		kTorch,
		kFishingRod,
		//조합
		kFirePot,
		kRaft,
		kTrap,
		//소비
		kFig, //무화과
		kRaspBerry, //산딸기
		kMeat,
		kRoastenMeat,
		kBearsGall,
		kApple,
		kPersimmon,
		kFish,
		kRoastenFish,
		//기타
		kBambooTrunk,
		kLogTrunk,
		kBranch,
		kStone,
		kOil,
		kFigSeed,
		kRaspSeed,
		kStraw,
		kCanine,
		kVine,
		kLeather
	};
protected:
	ItemCode			mCode;	//!<아이템의 타입
public:
	CItem(ItemCode eType);

	/*
	@brief CItem 클래스를 업데이트하기 위함
	@param delta 값을 인자로 전달
	*/
	void Update(const float&);

	/*
	@brief 멤버변수 Type에 접근하기 위함
	@return Type을 반환
	*/
	ItemCode getItemCode() const;


};