#pragma once

class ActionDirector
{
private:
	static ActionDirector *mInstance;

	ActionDirector();
private:
	std::vector<Fan::Action*> mActions;
	std::vector<Fan::Action*> mReseved;
public:
	static ActionDirector *getInstance();

	void addAction(Fan::Action*);

	void deleted(Fan::CUnit*);

	void Update(const float&);
};