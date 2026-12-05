#pragma once

#include "CTile.h"

class CDiamondTile : public CTile
{
public:
	CDiamondTile(Size _size, Vec2 _pos, TileType _type)
		: CTile(4, 4, _size, _pos, _type)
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

	void Init();

	/*
	@brief 타일이 어떠한 점을 포함하고 있는지 알기 위함
	@param 검사할 점의 좌표를 인자로 전달
	@return 포함하면 true 아니면 false를 반환
	*/
	bool containsPoint(Vec2&);
};