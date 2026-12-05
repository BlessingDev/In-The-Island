#include "stdafx.h"

namespace Fan
{
	Action::Action(Fan::CUnit *_unit, ActionType _type)
		: mUnit(_unit), mType(_type)
	{

	}

	Action::~Action()
	{

	}

	CUnit *Action::getUnit() const
	{
		return mUnit;
	}
}
