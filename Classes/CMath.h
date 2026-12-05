#pragma once

#include <math.h>

#define PI 3.141592
#define RadToDeg 57.29577951f
#define DegToRad 0.017453293f
#define DeltaToSec 62.5



class CMath
{
public:
	CMath();
	/*
	@brief sin을 얻기 위함
	@param 각도를 인자로 전달
	@return 각도에 대한 sin 값을 반환
	*/
	static float getSinByDegree(const float &_val);

	/*
	@brief cos을 얻기 위함
	@param 각도를 인자로 전달
	@return 각도에 대한 cos 값을 반환
	*/
	static float getCosByDegree(const float &_val);

	/*
	@brief 절댓값을 얻기 위함
	@param 절댓값을 얻고 싶은 수를 인자로 전달
	@return 수에 대한 절댓값을 반환
	*/
	static float absoluteValue(const float &_val);

	/*
	@brief 반올림을 해줌
	*/
	int getRoundOff(const float &_val);

	static float getAtanByXAndY(const float &_x, const float &_y);
};