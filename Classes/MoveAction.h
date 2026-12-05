#pragma once

namespace Fan
{
	class MoveAction : public FiniteTimeAction
	{
	private:
		CLinearFunction	mMoveFunc;
		CLinearFunction mTimeXFunc;
	public:
		MoveAction(Fan::CUnit *_unit, const float &_duration, const Vec2 &_pos1, const Vec2 &_pos2);

		void Update(const float &_dt);
	};
}