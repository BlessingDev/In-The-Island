#pragma once

#include "CRect.h"
#include "CUnit.h"
#include "cocos2d.h"
using namespace cocos2d;

class ErrorLogger
{
public:
	static void logVec2(std::string str, const Vec2 &cPos)
	{
		log("%s (%f, %f)", str.c_str(), cPos.x, cPos.y);
	}

	static void logSize(std::string str, const Size &cSize)
	{
		log("%s (%f, %f)", str.c_str(), cSize.width, cSize.height);
	}

	static void logCRect(std::string str, const Fan::CRect &cRect)
	{
		log("%s Pos (%f, %f) Size (%f, %f)", str.c_str(), cRect.m_cOriPos.x, cRect.m_cOriPos.y, cRect.m_cSize.width, cRect.m_cSize.height);
	}

	static void logInterger(std::string str, const long &n)
	{
		log("%s %d", str.c_str(), n);
	}

	static void logFloat(std::string str, const float &f)
	{
		log("%s %f", str.c_str(), f);
	}

	static void logBoolean(std::string str, const bool &b)
	{
		if (b)
		{
			log("%s true", str.c_str());
		}
		else
		{
			log("%s false", str.c_str());
		}
	}

	static void logUnit(std::string str, Fan::CUnit *pUnit)
	{
		log("%s", str.c_str());
		logInterger("Type", pUnit->getType());
		logVec2("Position", pUnit->getPosition());
		logCRect("Rect", pUnit->getRect());
	}
};
