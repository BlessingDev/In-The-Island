#include "stdafx.h"

void CPathFindingObject::Init()
{
	m_cMachine = new CPathFindingMachine(m_fSpeed, this);
}

void CPathFindingObject::initPath(Vec2 cDes, const bool &_layerFix)
{
	m_cMachine->Init(cDes, _layerFix);
}

void CPathFindingObject::setPath(Vec2 cPos, const bool &_layerFix)
{
	initPath(cPos, _layerFix);
	m_cMachine->findPath();
}

void CPathFindingObject::deletePath()
{
	m_cTargetPos = getPosition();
	m_cMachine->deletePath();
}

Vec2 CPathFindingObject::getDestiny() const
{
	return m_cMachine->getDestiny();
}

Vec2 CPathFindingObject::getPath()
{
	return m_cMachine->getPath();
}

float CPathFindingObject::getSpeed() const
{
	return m_fSpeed;
}

Vec2 CPathFindingObject::getNextPos(const float &_dt)
{
	if (!m_bTargeted)
	{
		setTargetPos(getPosition());
	}
	if (getPosition() == m_cTargetPos)
	{
		m_bTargeted = false;
		return getPosition();
	}
	else
	{
		bool bPlus = (m_cTargetPos.x - getPosition().x) > 0;
		if (m_cTargetPos.x == getPosition().x)
		{
			bPlus = (m_cTargetPos.y - getPosition().y) > 0;
		}

		Vec2 pos;
		int i = 0;
		float speed = m_fSpeed*(_dt * DeltaToSec);

		while (1)
		{
			pos = m_cLine.getVec2ByDis(getPosition(), speed, bPlus);
			if (pos.x == -1 && pos.y == -1)
				m_cLine.setFunction(getPosition(), m_cTargetPos);
			else
				break;
			if (i > 10)
				break;
			i++;
		}

		bool bComPlus = (m_cTargetPos.x - pos.x) > 0;
		if (m_cTargetPos.x == getPosition().x)
		{
			bComPlus = (m_cTargetPos.y - pos.y) > 0;
		}
		if (bComPlus != bPlus)
		{
			m_bTargeted = false;
			pos = m_cTargetPos;
		}
		return pos;
	}
}

void CPathFindingObject::setTargetPos(const Vec2 &_pos)
{
	m_cTargetPos = getPath();
	m_cLine = CLinearFunction(_pos, m_cTargetPos);
	m_bTargeted = true;
}