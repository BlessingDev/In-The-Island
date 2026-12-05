#pragma once

#include "CUnit.h"

namespace Fan
{
	class Action
	{
	protected:
		enum ActionType
		{
			kNone,
			kOpacity,
			kMove, 
			kShake
		};
	private:
		Fan::CUnit	*mUnit;
		ActionType	mType;
	public:
		virtual void Update(const float&) = 0;
	protected:
		Action(Fan::CUnit*, ActionType);
	public:
		virtual ~Action();

		Fan::CUnit *getUnit() const;
	};
}