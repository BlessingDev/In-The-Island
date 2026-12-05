#include "stdafx.h"

void CDiamondTile::Init()
{
	m_pVertexes[0] = Vec2(m_cPos.x, m_cPos.y + m_cSize.height / 2);
	m_pVertexes[1] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y);
	m_pVertexes[2] = Vec2(m_cPos.x, m_cPos.y - m_cSize.height / 2);
	m_pVertexes[3] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y);
	m_pLines[0] = new CLinearFunction(m_pVertexes[0], m_pVertexes[1]);
	m_pLines[1] = new CLinearFunction(m_pVertexes[1], m_pVertexes[2]);
	m_pLines[2] = new CLinearFunction(m_pVertexes[2], m_pVertexes[3]);
	m_pLines[3] = new CLinearFunction(m_pVertexes[3], m_pVertexes[0]);
}

bool CDiamondTile::containsPoint(Vec2 &cPos)
{
	if (cPos.x > m_cPos.x)
	{
		if (m_pLines[0]->intersectsPoint(cPos) <= 0)
		{
			if (m_pLines[1]->intersectsPoint(cPos) >= 0)
			{
				return true;
			}
			return false;
		}
	}
	else
	{
		if (m_pLines[3]->intersectsPoint(cPos) <= 0)
		{
			if (m_pLines[2]->intersectsPoint(cPos) >= 0)
			{
				return true;
			}
			return false;
		}
	}
}