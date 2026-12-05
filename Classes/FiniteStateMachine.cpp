#include "stdafx.h"

FiniteStateMachine::FiniteStateMachine()
{

}

FiniteStateMachine::~FiniteStateMachine()
{
	for (auto iter = mStates.begin(); iter != mStates.end(); iter++)
	{
		delete (*iter).second;
	}
	mStates.clear();
}

void FiniteStateMachine::addState(const std::string &_str, IState *_state)
{
	mNOfState++;
	mStates.insert(std::unordered_map<std::string, IState*>::value_type(_str, _state));
}

int FiniteStateMachine::getNOfState() const
{
	return mNOfState;
}

void FiniteStateMachine::deleteState(const std::string &_str)
{
	mStates.erase(_str);
	mNOfState--;
}

IState *FiniteStateMachine::getState(const std::string &_str)
{
	auto iter = mStates.find(_str);

	if (iter != mStates.end())
	{
		mCurState = _str;
		return (*iter).second;
	}
	else
	{
		return nullptr;
	}
}

std::string FiniteStateMachine::getCurString() const
{
	return mCurState;
}