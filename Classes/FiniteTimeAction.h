#pragma once

#include "CLinearFunction.h"

namespace Fan
{
	class FiniteTimeAction : public Action
	{
	private:
		float			mDuration;
		float			mCurTime;
		bool			mFinished;
	protected:
		CLinearFunction mInterpolation;
	protected:
		FiniteTimeAction(CUnit*, ActionType, const float&);

		float getTime() const;

		void addCurTime(const float&);

		float getCurTime() const;

		void setFinished(const bool&);
	public:
		bool isFinished() const;
	};
}