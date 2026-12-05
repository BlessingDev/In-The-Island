#pragma once

#include "CTile.h"

class CRectTile : public CTile
{
private:
	
public:
	CRectTile(const Size &_size, const Vec2 &_pos, TileType _type)
		: CTile(4, 4, _size, _pos, _type)
	{
		m_pVertexes[0] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y + m_cSize.height / 2);
		m_pVertexes[1] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y + m_cSize.height / 2);
		m_pVertexes[2] = Vec2(m_cPos.x + m_cSize.width / 2, m_cPos.y - m_cSize.height / 2);
		m_pVertexes[3] = Vec2(m_cPos.x - m_cSize.width / 2, m_cPos.y - m_cSize.height / 2);
	}

	CRectTile(const Size &_size, const Vec2 &_pos);

	void Init();

	bool containsPoint(Vec2&);
};