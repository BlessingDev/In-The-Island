#pragma once

#include "CUnit.h"

class IState
{
private:
	std::function<void(Fan::CUnit*)> m_cFunc;
	Fan::CUnit *mUnit;
public:
	IState(Fan::CUnit *pUnit, std::function<void(Fan::CUnit*)> cFunc)
		: mUnit(pUnit), m_cFunc(cFunc)
	{

	}

	void doState()
	{
		m_cFunc(mUnit);
	}

	void setUnit(Fan::CUnit *_unit)
	{
		mUnit = _unit;
	}
};