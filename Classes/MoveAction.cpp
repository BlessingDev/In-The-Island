#include "stdafx.h"

namespace Fan
{
	MoveAction::MoveAction(Fan::CUnit *_unit, const float &_duration,const Vec2 &_pos1, const Vec2 &_pos2)
		: FiniteTimeAction(_unit, ActionType::kMove, _duration)
	{
		mMoveFunc.setFunction(_pos1, _pos2);
		mTimeXFunc.setFunction(Vec2(0, _pos1.x), Vec2(_duration, _pos2.x));
	}

	void MoveAction::Update(const float &_dt)
	{
		addCurTime(_dt);
		if (getCurTime() >= getTime())
			setFinished(true);
		float x = mTimeXFunc.getYFromFunc(getCurTime());
		float y = mMoveFunc.getYFromFunc(x);

		getUnit()->setPosition(Vec2(x, y));
	}
}