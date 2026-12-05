#include "CMath.h"

CMath::CMath()
{
}

float CMath::getSinByDegree(const float &fAngle)
{
	return sin(fAngle*DegToRad);
}

float CMath::getCosByDegree(const float &fAngle)
{
	return cos(fAngle*DegToRad);
}

float CMath::absoluteValue(const float &fValue)
{
	return (fValue >= 0) ? fValue : -fValue;
}

int CMath::getRoundOff(const float &_val)
{
	int nVal = (int)_val;
	float rest = _val - nVal;

	return (rest >= 0.5f) ? nVal + 1 : nVal;
}

float CMath::getAtanByXAndY(const float &fX, const float &fY)
{
	return atan2(fY, fX) * RadToDeg;
}