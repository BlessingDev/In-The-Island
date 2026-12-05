#include "stdafx.h"

namespace Fan
{
	FiniteTimeAction::FiniteTimeAction(CUnit *_unit, ActionType _type, const float &_duration)
		:Action(_unit, _type), mDuration(_duration), mCurTime(0.0f), mFinished(false)
	{

	}

	float FiniteTimeAction::getTime() const
	{
		return mDuration;
	}

	void FiniteTimeAction::addCurTime(const float &_val)
	{
		mCurTime += _val;
	}

	float FiniteTimeAction::getCurTime() const
	{
		return mCurTime;
	}

	void FiniteTimeAction::setFinished(const bool &_chk)
	{
		mFinished = _chk;
	}

	bool FiniteTimeAction::isFinished() const
	{
		return mFinished;
	}
}