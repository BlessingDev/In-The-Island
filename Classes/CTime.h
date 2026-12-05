#pragma once

class CTimer
{
private:
	int		_day;		//!<³¯
	float	_time;	//!<½Ã°£
	float	_rate;
	float	_curTime;
public:
	CTimer(float __rate, int nDay = 0.0f, float fTime = 0.0f)
		: _day(nDay), _time(fTime), _rate(__rate)
	{
		_curTime = _time*(3600 / _rate);
	}

	void Update(float dt);

	int getDay() const;

	float getTime() const;

	bool isDay() const;
};