#include "stdafx.h"

namespace Fan
{
	OpacityAction::OpacityAction(CUnit *_unit, const float &_duration, const float &_opacity)
		: FiniteTimeAction(_unit, ActionType::kOpacity, _duration), mOpacity(_opacity)
	{
		mInterpolation.setFunction(Vec2(0.0f, _unit->getOpacity()), Vec2(_duration, _opacity));
	}

	void OpacityAction::Update(const float &_dt)
	{
		if (!isFinished())
		{
			addCurTime(_dt);
			getUnit()->setOpacity(mInterpolation.getYFromFunc(getCurTime()));
			if (getCurTime() >= getTime())
				setFinished(true);
		}
	}
}