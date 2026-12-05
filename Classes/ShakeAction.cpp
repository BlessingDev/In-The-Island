#include "stdafx.h"

namespace Fan
{
	ShakeAction::ShakeAction(Fan::CUnit *_unit, const float &_duration, const int &_num, const float &_dif, const bool &_horizontal)
		: FiniteTimeAction(_unit, ActionType::kShake, _duration), mNum(_num), mDif(_dif), mHorizontal(_horizontal), mCurMove(nullptr), mCurState(0)
	{

	}

	void ShakeAction::Update(const float &_dt)
	{
		if (!mCurMove)
		{
			if (mHorizontal)
			{
				switch (mCurState)
				{
				case 0:
					mCurMove = new Fan::MoveAction(getUnit(), getTime() / mNum / 4, getUnit()->getPosition(), Vec2(getUnit()->getPosition().x + mDif, getUnit()->getPosition().y));
					ActionDirector::getInstance()->addAction(mCurMove);

					mCurState++;
					break;
				case 1:
				case 2:
					mCurMove = new Fan::MoveAction(getUnit(), getTime() / mNum / 4, getUnit()->getPosition(), Vec2(getUnit()->getPosition().x - mDif, getUnit()->getPosition().y));
					ActionDirector::getInstance()->addAction(mCurMove);

					mCurState++;
					break;
				case 3:
					mCurMove = new Fan::MoveAction(getUnit(), getTime() / mNum / 4, getUnit()->getPosition(), Vec2(getUnit()->getPosition().x + mDif, getUnit()->getPosition().y));
					ActionDirector::getInstance()->addAction(mCurMove);

					mCurState = 0;

					break;

				}
			}
			else
			{
				switch (mCurState)
				{
				case 0:
					mCurMove = new Fan::MoveAction(getUnit(), getTime() / mNum / 4, getUnit()->getPosition(), Vec2(getUnit()->getPosition().x, getUnit()->getPosition().y + mDif));
					ActionDirector::getInstance()->addAction(mCurMove);

					mCurState++;
					break;
				case 1:
				case 2:
					mCurMove = new Fan::MoveAction(getUnit(), getTime() / mNum / 4, getUnit()->getPosition(), Vec2(getUnit()->getPosition().x, getUnit()->getPosition().y - mDif));
					ActionDirector::getInstance()->addAction(mCurMove);

					mCurState++;
					break;
				case 3:
					mCurMove = new Fan::MoveAction(getUnit(), getTime() / mNum / 4, getUnit()->getPosition(), Vec2(getUnit()->getPosition().x, getUnit()->getPosition().y + mDif));
					ActionDirector::getInstance()->addAction(mCurMove);

					mCurState = 0;

					break;

				}
			}
		}
		else
		{
			if (mCurMove->isFinished())
				mCurMove = nullptr;
		}
	}
}