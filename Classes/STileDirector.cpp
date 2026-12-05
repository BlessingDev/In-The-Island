#include "stdafx.h"

bool STileDirector::m_bInit = false;

Size STileDirector::m_cBaseSize = Size(30, 30);

Vec2 STileDirector::m_cEntireSize = Vec2(300, 300);

std::vector<std::vector<CRectTile*>> STileDirector::m_vTiles;

std::vector<Fan::CUnit*> STileDirector::m_vObjects;

void STileDirector::Init(Layer *_layer, const Size &_tSize, const Vec2 &_mapSize)
{
	if (!m_bInit)
	{
		m_cBaseSize = _tSize;
		m_cEntireSize = _mapSize;
		CRectTile *tile = nullptr;
		GH::CGHSprite *sprite = nullptr;
		for (int i = 0; i < m_cEntireSize.x; i++)
		{
			std::vector<CRectTile*> v;
			m_vTiles.push_back(v);

			for (int j = 0; j < m_cEntireSize.y; j++)
			{
				tile = new CRectTile(m_cBaseSize, Vec2(i, j));
				m_vTiles[i].push_back(tile);
			}
		}
		m_bInit = true;
	}
}

void STileDirector::setUnit(Fan::CUnit *pUnit)
{
	m_pUnit = pUnit;
}

void STileDirector::setEntireSize(Vec2 cPos)
{
	m_cEntireSize = cPos;
}

Vec2 STileDirector::getEntireSize() const
{
	return m_cEntireSize;
}

Size STileDirector::getTileSize()
{
	return m_cBaseSize;
}

void STileDirector::addObject(Fan::CUnit *pUnit)
{
	m_vObjects.push_back(pUnit);
}

void STileDirector::Update(float dt)
{
	
}

Vec2 STileDirector::getIndexFromVec2(Vec2 cPos)
{
	Vec2 cTilePos = Vec2((int)(cPos.x / m_cBaseSize.width), (int)(cPos.y / m_cBaseSize.height));
	if (cTilePos.x >= m_cEntireSize.x)
	{
		cTilePos.x = m_cEntireSize.x - 1;
	}
	else if (cTilePos.x<0)
	{
		cTilePos.x = 0;
	}
	if (cTilePos.y >= m_cEntireSize.y)
	{
		cTilePos.y = m_cEntireSize.y - 1;
	}
	else if (cTilePos.y < 0)
	{
		cTilePos.y = 0;
	}
	return cTilePos;
}

Vec2 STileDirector::getVec2FromIndex(Vec2 cIdx)
{
	Vec2 cPos = Vec2((cIdx.x + 0.5)*m_cBaseSize.width, (cIdx.y + 0.5)*m_cBaseSize.height);
	return cPos;
}

bool STileDirector::collitionCheck()
{
	Fan::Circle circle = m_pUnit->getCircle();

	Fan::CRect rect = m_pUnit->getRect();

	for (auto iter = m_vObjects.begin(); iter != m_vObjects.end(); iter++)
	{
		Fan::CUnit *unit = (*iter);

		if (unit != m_pUnit)
		{
			Fan::Circle uCircle = unit->getCircle();

			Fan::CRect uRect = unit->getRect();

			if (circle.intersectsCircle(uCircle))
			{
				if (rect.intersectsRect(uRect))
				{
					if (rect.m_cOriPos.y >= uRect.getMinY() && rect.m_cOriPos.y <= uRect.getMaxY())
					{
						return true;
						if (rect.getMaxX() >= uRect.getMinX() && rect.getMinX() <= uRect.getMaxX())
						{
							return true;
						}
					}
				}
			}
		}
	}
	return false;
}

bool STileDirector::collitionCheck(Fan::CUnit *_unit1, Fan::CUnit *_unit2)
{
	Fan::Circle circle = _unit1->getCircle();

	Fan::CRect cRect = _unit1->getRect();

	Vec2 ori = cRect.m_cOriPos;

	//cRect.m_cOriPos = _unit1->getPosition();

	Fan::CRect rect = _unit2->getRect();

	if (cRect.getMinY() > rect.getMinY())
	{
		if (cRect.getMaxX() >= rect.getMinX() ||
			cRect.getMinX() <= rect.getMaxX())
		{
			return true;
		}
	}

	return false;
}

Vec2 STileDirector::getMapSize()
{
	Vec2 cMap;
	cMap.x = m_cBaseSize.width*m_cEntireSize.x;
	cMap.y = m_cBaseSize.height*m_cEntireSize.y;
	return cMap;
}

Vec2 STileDirector::getFixedDestiny(Fan::CUnit *_unit, const Vec2 &_des, const Vec2 &_ori)
{
	Vec2 cDes = _des;
	Vec2 coll = _unit->getCircle().getCenter();
	Fan::Circle circle = _unit->getCircle();
	Fan::CRect rect = _unit->getRect();

	for (int i = 0; i < m_vObjects.size(); i++)
	{
		Fan::CUnit *unit = m_vObjects[i];
		if (unit != _unit)
		{
			Fan::Circle uCircle = unit->getCircle();
			if (circle.intersectsCircle(uCircle))
			{
				Fan::CRect uRect = unit->getRect();
				if (uRect.intersectsRect(rect))
				{
					if (uRect.containsPoint(coll))
					{
						CLinearFunction cLine = CLinearFunction(_ori, cDes);
						if (_ori.x > cDes.x)
						{
							cDes.x = (unit->getPosition().x + uRect.m_cSize.width / 2) + rect.m_cSize.width / 2 + 1;
							cDes.y = cLine.getYFromFunc(cDes.x);
						}
						else
						{
							cDes.x = (unit->getPosition().x - uRect.m_cSize.width / 2) - rect.m_cSize.width / 2 - 1;
							cDes.y = cLine.getYFromFunc(cDes.x);
						}
					}
					else
					{
						Fan::CRect cError = uRect.intersectsError(rect);
						float fMin = cError.m_cOriPos.x;
						//1이면 x, 2면 y, 3이면 width, 4면 height
						int nType = 1;
						if (fMin > cError.m_cOriPos.y)
						{
							nType = 2;
							fMin = cError.m_cOriPos.y;
						}
						if (fMin > cError.m_cSize.width)
						{
							nType = 3;
							fMin = cError.m_cSize.width;
						}
						if (fMin > cError.m_cSize.height)
						{
							nType = 4;
							fMin = cError.m_cSize.height;
						}
						switch (nType)
						{
						case 1:
							cDes.y += fMin + 5;
							break;
						case 2:
							cDes.y -= fMin - 5;
							break;
						case 3:
							cDes.x += fMin + 5;
							break;
						case 4:
							cDes.y -= fMin - 5;
						}
					}
				}
			}
		}
	}
	return cDes;
}

Vec2 STileDirector::getFixedPath()
{
	Vec2 ori = m_pUnit->getPosition();

	Vec2 des;

	Fan::Circle circle = m_pUnit->getCircle();

	Fan::CRect rect = m_pUnit->getRect();

	for (auto iter = m_vObjects.begin(); iter != m_vObjects.end(); iter++)
	{
		Fan::CUnit *unit = (*iter);

		Fan::Circle uCircle = unit->getCircle();

		Fan::CRect uRect = unit->getRect();
		if (unit != m_pUnit)
		{
			if (circle.intersectsCircle(uCircle))
			{
				if (rect.intersectsRect(uRect))
				{
					Fan::CRect cError = rect.intersectsError(uRect);
					float fMin = cError.m_cOriPos.x;
					//1이면 x, 2면 y, 3이면 width, 4면 height
					int nType = 1;
					if (fMin > cError.m_cOriPos.y)
					{
						nType = 2;
						fMin = cError.m_cOriPos.y;
					}
					if (fMin > cError.m_cSize.width)
					{
						nType = 3;
						fMin = cError.m_cSize.width;
					}
					if (fMin > cError.m_cSize.height)
					{
						nType = 4;
						fMin = cError.m_cSize.height;
					}
					switch (nType)
					{
					case 1:
						des.y += fMin + 5;
						break;
					case 2:
						des.y -= fMin - 5;
						break;
					case 3:
						des.x += fMin + 5;
						break;
					case 4:
						des.y -= fMin - 5;
					}
				}
			}
		}
	}
	return des;
}