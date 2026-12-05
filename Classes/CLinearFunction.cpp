#include "stdafx.h"

CLinearFunction::CLinearFunction()
	: m_fA(0), m_fB(0), m_fC(0)
{

}

CLinearFunction::CLinearFunction(const Vec2 &cPos1, const Vec2 &cPos2)
{
	if (cPos1.x == cPos2.x)
	{
		m_fA = -1;
		m_fB = 0;
		m_fC = cPos1.x;
	}
	else if (cPos1.y == cPos2.y)
	{
		m_fA = 0;
		m_fB = -1;
		m_fC = cPos1.y;
	}
	else
	{
		float fM = (cPos1.y - cPos2.y) / (cPos1.x - cPos2.x);
		m_fA = fM;
		m_fB = -1;
		m_fC = -fM*cPos1.x + cPos1.y;
	}
}

CLinearFunction::CLinearFunction(const Vec2 &cPos, const float &fSlope)
{
	m_fA = fSlope;
	m_fB = -1;
	m_fC = -fSlope*cPos.x + cPos.y;
}

void CLinearFunction::setFunction(const Vec2 &cPos1, const Vec2 &cPos2)
{
	if (cPos1.x == cPos2.x)
	{
		m_fA = -1;
		m_fB = 0;
		m_fC = cPos1.x;
	}
	else if (cPos1.y == cPos2.y)
	{
		m_fA = 0;
		m_fB = -1;
		m_fC = cPos1.y;
	}
	else
	{
		float fM = (cPos1.y - cPos2.y) / (cPos1.x - cPos2.x);
		m_fA = fM;
		m_fB = -1;
		m_fC = -fM*cPos1.x + cPos1.y;
	}
}

void CLinearFunction::setFunction(const Vec2 &cPos, const float &fSlope)
{
	m_fA = fSlope;
	m_fB = -1;
	m_fC = -fSlope*cPos.x + cPos.y;
}

int CLinearFunction::intersectsLine(const CLinearFunction &cLine)
{
	float fA = m_fA / cLine.m_fA;
	float fB = m_fB / cLine.m_fB;
	float fC = m_fC / cLine.m_fC;

	if (fA != fB)
	{
		return 1;
	}
	else
	{
		if (fA == fC)
		{
			return -1;
		}
		else
		{
			return 0;
		}
	}
}

Vec2 CLinearFunction::getIntersectionPoint(const CLinearFunction &cLine)
{
	Vec2 cPos;

	if (intersectsLine(cLine) != -1)
	{
		cPos.x = (m_fC - cLine.m_fC) / (-m_fA + cLine.m_fA);
		cPos.y = m_fA*cPos.x + m_fC;
	}
	return cPos;
}

int CLinearFunction::intersectsPoint(const Vec2 &_pos)
{
	if (m_fA == 0)
	{
		float val = -m_fC / m_fB;
		float com = (val > _pos.y) ? val - _pos.y : _pos.y - val;
		if (com < 0.01f)
		{
			return 0;
		}
		else
		{
			return (_pos.y > val) ? 1 : -1;
		}
	}
	if (m_fB == 0)
	{
		float val = -m_fC / m_fA;
		float com = (val > _pos.x) ? val - _pos.x : _pos.x - val;
		if (com<0.01f)
		{
			return 0;
		}
		else
		{
			return (_pos.x > val) ? 1 : -1;
		}
	}
	float fY = getYFromFunc(_pos.x);
	float com = (fY > _pos.y) ? fY - _pos.y : _pos.y - fY;

	if (com < 0.1f)
	{
		return 0;
	}
	else
	{
		return (_pos.y > fY) ? 1 : -1;
	}
}

float CLinearFunction::getYFromFunc(float fX)
{
	return fX*m_fA + m_fC;
}

float CLinearFunction::getXFromFunc(float fY)
{
	return fY / m_fA - m_fC / m_fA;
}

void CLinearFunction::parrarrelTranslationByY(const float &_y)
{
	m_fC += _y;
}

Vec2 CLinearFunction::getVec2ByDis(Vec2 cOri, float fDis, bool bPlus)
{
	if (this->intersectsPoint(cOri))
	{
		return Vec2(-1, -1);
	}
	if (m_fA == 0)
	{
		float fX = bPlus ? (cOri.x + fDis) : (cOri.x - fDis);
		Vec2 cPos = Vec2(fX, m_fC);
		return cPos;
	}
	else if (m_fB == 0)
	{
		float fY = bPlus ? (cOri.y + fDis) : (cOri.y - fDis);
		Vec2 cPos = Vec2(m_fC, fY);
		return cPos;
	}
	Vec2 cPos1 = Vec2();
	float fDeg = 0.0f;
	cPos1 = Vec2(cOri.x - 1, getYFromFunc(cOri.x - 1));
	fDeg = CMath::getAtanByXAndY(1, cOri.y - cPos1.y);
	float fCos = CMath::getCosByDegree(fDeg);

	float fDef = fCos*fDis;
	float fX = 0.0f;
	fX = bPlus ? (cOri.x + fDef) : (cOri.x - fDef);
	log("(%fx) + (%fy) + (%f) = 0", m_fA, m_fB, m_fC);
	ErrorLogger::logVec2("comp1 ", cOri);
	ErrorLogger::logVec2("comp2 ", cPos1);
	log("Deg : %f Cos : %f fDef : %f", fDeg, fCos, fDef);
	return Vec2(fX, getYFromFunc(fX));
}

float CLinearFunction::getSlope() const
{
	return m_fA / -m_fB;
}

float CLinearFunction::getDistanceByVec2(const Vec2 &cPos1, const Vec2 &cPos2)
{
	int fX = (cPos1.x - cPos2.x);
	int fY = (cPos1.y - cPos2.y);

	return sqrt(fX*fX + fY*fY);
}