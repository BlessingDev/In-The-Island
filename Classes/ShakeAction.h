#pragma once

namespace Fan
{
	class ShakeAction : public FiniteTimeAction
	{
	private:
		MoveAction*	mCurMove;
		int			mCurState;
		int			mNum;
		float		mDif;
		bool		mHorizontal;
	public:
		ShakeAction(Fan::CUnit *_unit, const float &_duration, const int &_num, const float &_dif, const bool &_horizental = true);

		void Update(const float &_dt);
	};
}