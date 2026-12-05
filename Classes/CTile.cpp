#include "stdafx.h"

void CTile::Init()
{

}

Vec2 *CTile::getVertexes() const
{
	return m_pVertexes;
}

void CTile::addObjects(Fan::CGameObject *pObject)
{
	m_vRelatedObjects.push_back(pObject);
}

void CTile::initObjects()
{
	if (!m_vRelatedObjects.empty())
	{
		m_vRelatedObjects.clear();
	}
}

std::vector<Fan::CGameObject*> CTile::getObjects() const
{
	return m_vRelatedObjects;
}

CTile::TileType CTile::getTileType() const
{
	return mType;
}

void CTile::deleteObject(Fan::CGameObject *pObject)
{
	for (int i = 0; i < m_vRelatedObjects.size(); i++)
	{
		if (m_vRelatedObjects[i] == pObject)
		{
			m_vRelatedObjects.erase(m_vRelatedObjects.begin() + i);
			return;
		}
	}
}