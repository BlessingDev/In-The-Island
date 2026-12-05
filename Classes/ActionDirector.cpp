#include "stdafx.h"

ActionDirector *ActionDirector::mInstance = nullptr;

ActionDirector::ActionDirector()
{

}

ActionDirector *ActionDirector::getInstance()
{
	if (!mInstance)
		mInstance = new ActionDirector;
	return mInstance;
}

void ActionDirector::addAction(Fan::Action *_act)
{
	mActions.push_back(_act);
}

void ActionDirector::deleted(Fan::CUnit *_unit)
{
	for (auto iter = mActions.begin(); iter != mActions.end(); iter++)
	{
		Fan::Action* action = (*iter);
		if (action->getUnit() == _unit)
		{
			mReseved.push_back(action);
			break;
		}
	}
}

void ActionDirector::Update(const float &_dt)
{
	for (auto iter = mActions.begin(); iter != mActions.end(); iter++)
	{
		Fan::Action *act = (*iter);

		if (!mReseved.empty())
		{
			for (auto rIter = mReseved.begin(); rIter != mReseved.end(); rIter++)
			{
				if ((*rIter) == act)
				{
					mReseved.erase(rIter);
					mActions.erase(iter);
					delete act;
					act = nullptr;
					log("reserve found and deleted! / ActionDirector::Update");
					break;
				}
			}
		}

		if (act)
		{
			act->Update(_dt);
			Fan::FiniteTimeAction *fAct = dynamic_cast<Fan::FiniteTimeAction*>(act);
			if (fAct)
			{
				if (fAct->isFinished())
				{
					log("%s %p finished and deleted", typeid(fAct).name(), act);
					delete act;
					mActions.erase(iter);
					break;
				}
			}
		}
		else
		{
			break;
		}
	}
}