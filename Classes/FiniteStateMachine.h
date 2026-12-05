#pragma once

#include "IState.h"
#include <unordered_map>

/*
@brief string을 키로 상태들을 저장하고 가져올 수 있다.
*/
class FiniteStateMachine
{
private:
	std::unordered_map<std::string, IState*> mStates;
	std::string mCurState = "";
	int mNOfState = 0;
public:
	FiniteStateMachine();

	~FiniteStateMachine();

	void addState(const std::string&, IState*);

	int getNOfState() const;

	void deleteState(const std::string&);

	IState *getState(const std::string&);

	std::string getCurString() const;
};
