#include "stdafx.h"

CRectTile::CRectTile(const Size &_size, const Vec2 &_pos)
	: CTile(4, 4, _size, _pos)
{
	m_pVertexes[0] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y + m_cSize.height / 2);
	m_pVertexes[1] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y + m_cSize.height / 2);
	m_pVertexes[2] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y - m_cSize.height / 2);
	m_pVertexes[3] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y - m_cSize.height / 2);
}

void CRectTile::Init()
{
	m_pVertexes[0] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y + m_cSize.height / 2);
	m_pVertexes[1] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y + m_cSize.height / 2);
	m_pVertexes[2] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y - m_cSize.height / 2);
	m_pVertexes[3] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y - m_cSize.height / 2);
}

bool CRectTile::containsPoint(Vec2 &cPos)
{
	if (cPos.x >= m_pVertexes[0].x)
	{
		if (cPos.x <= m_pVertexes[2].x)
		{
			if (cPos.y >= m_pVertexes[2].y)
			{
				if (cPos.y <= m_pVertexes[0].y)
				{
					return true;
				}
			}
		}
	}
	return false;
}