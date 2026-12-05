#include "stdafx.h"

void CTimer::Update(float dt)
{
	_curTime += dt;
	_time = _curTime / (3600 / _rate);
	if (_time >= 24.0f)
	{
		_curTime = 0.0f;
		_day++;
	}
}

int CTimer::getDay() const
{
	return _day;
}

float CTimer::getTime() const
{
	return _time;
}

bool CTimer::isDay() const
{
	if (_time >= 6.0f&&_time <= 18.0f)
	{
		return true;
	}
	else
	{
		return false;
	}
}