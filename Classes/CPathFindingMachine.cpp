#include "stdafx.h"

#pragma region private 메서드

void CPathFindingMachine::setTargetIntheTile(const Fan::CRect &_tile, const Vec2 &_ori)
{
	Vec2 choice;

	bool chk = (_ori.x != _tile.getMaxX());
	if (chk)
	{
		chk = (m_cDetiny.y<_tile.getMaxY() && m_cDetiny.y>_tile.getMinY());
		choice.x = _tile.getMaxX();
		if (chk)
		{
			choice.y = m_cDetiny.y;
		}
		else
		{
			if (_tile.getMinY() >= m_cDetiny.y)
				choice.y = _tile.getMinY();
			else
				choice.y = _tile.getMaxY();
		}
		m_pObject->setPosition(choice);
		m_pObject->UpdateTransForm(0.0f);
		if (!m_pTileDirector->collitionCheck())
		{
			m_lOpenNode.top().push_back(choice);
			ErrorLogger::logVec2("Choice1", choice);
		}
		else
		{
			//Vec2 des = m_pTileDirector->getFixedPath();
			//m_lOpenNode.top().push_back(des);
		}
	}

	chk = (_ori.x != _tile.getMinX());
	if (chk)
	{
		chk = (m_cDetiny.y<_tile.getMaxY() && m_cDetiny.y>_tile.getMinY());
		choice.x = _tile.getMinX();
		if (chk)
		{
			choice.y = m_cDetiny.y;
		}
		else
		{
			if (_tile.getMinY() >= m_cDetiny.y)
				choice.y = _tile.getMinY();
			else
				choice.y = _tile.getMaxY();
		}
		m_pObject->setPosition(choice);
		m_pObject->UpdateTransForm(0.0f);
		if (!m_pTileDirector->collitionCheck())
		{
			m_lOpenNode.top().push_back(choice);
			ErrorLogger::logVec2("Choice2", choice);
		}
		else
		{
			//Vec2 des = m_pTileDirector->getFixedPath();
			//m_lOpenNode.top().push_back(des);
		}
	}

	chk = (_ori.y != _tile.getMaxY());
	if (chk)
	{
		chk = (m_cDetiny.x<_tile.getMaxX() && m_cDetiny.x>_tile.getMinX());
		choice.y = _tile.getMaxY();
		if (chk)
		{
			choice.x = m_cDetiny.x;
		}
		else
		{
			if (_tile.getMinX() >= m_cDetiny.x)
				choice.x = _tile.getMinX();
			else
				choice.x = _tile.getMaxX();
		}
		m_pObject->setPosition(choice);
		m_pObject->UpdateTransForm(0.0f);
		if (!m_pTileDirector->collitionCheck())
		{
			m_lOpenNode.top().push_back(choice);
			ErrorLogger::logVec2("Choice3", choice);
		}
		else
		{
			//Vec2 des = m_pTileDirector->getFixedPath();
			//m_lOpenNode.top().push_back(des);
		}
	}

	chk = (_ori.y != _tile.getMinY());
	if (chk)
	{
		chk = (m_cDetiny.x<_tile.getMaxX() && m_cDetiny.x>_tile.getMinX());
		choice.y = _tile.getMinY();
		if (chk)
		{
			choice.x = m_cDetiny.x;
		}
		else
		{
			if (_tile.getMinX() >= m_cDetiny.x)
				choice.x = _tile.getMinX();
			else
				choice.x = _tile.getMaxX();
		}
		m_pObject->setPosition(choice);
		m_pObject->UpdateTransForm(0.0f);
		if (!m_pTileDirector->collitionCheck())
		{
			m_lOpenNode.top().push_back(choice);
			ErrorLogger::logVec2("Choice4", choice);
		}
		else
		{
			//Vec2 des = m_pTileDirector->getFixedPath();
			//m_lOpenNode.top().push_back(des);
		}
	}
}

bool CPathFindingMachine::isDetination(const Vec2 &_idx1, const Vec2 &_idx2)
{
	return (_idx1 == _idx2);
}

#pragma endregion

void CPathFindingMachine::Init(const Vec2 &cDes, const bool &_layerFix)
{
	if (!m_lCloseNode.empty())
	{
		m_lCloseNode.clear();
	}
	if (!m_lOpenNode.empty())
	{
		for (int i = 0; i < m_lOpenNode.size(); i++)
		{
			m_lOpenNode.pop();
		}
	}
	Vec2 cOri = m_pObject->getPosition();
	m_lCloseNode.push_back(cOri);
	Vec2 moved = SMapDirector::getInstance()->getMovedPos();
	Vec2 destination = cDes;
	if (_layerFix)
		destination += moved;
	m_pObject->setPosition(destination);
	m_pObject->UpdateTransForm(0.0f);
	m_cDetiny = destination;
	m_cDetiny = STileDirector::getFixedDestiny(m_pObject, destination, cOri);

	m_pObject->setPosition(cOri);
	m_pObject->UpdateTransForm(0.0f);
}

void CPathFindingMachine::setDistance(int nDis)
{
	m_nDistance = nDis;
}

int CPathFindingMachine::getDistance() const
{
	return m_nDistance;
}

bool CPathFindingMachine::findPath()
{
	Vec2 cCurPos = m_lCloseNode.back();

	Vec2 cCurTile = STileDirector::getIndexFromVec2(cCurPos);

	Vec2 cDesTile = STileDirector::getIndexFromVec2(m_cDetiny);


	std::deque<Vec2> q;
	m_lOpenNode.push(q);

	Size tileSize = STileDirector::getTileSize();

	Fan::CRect tileRect = Fan::CRect(STileDirector::getVec2FromIndex(cCurTile), tileSize);

	Fan::CRect rightTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x + 1, cCurTile.y)), tileSize);

	Fan::CRect leftTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x - 1, cCurTile.y)), tileSize);

	Fan::CRect upTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x, cCurTile.y + 1)), tileSize);

	Fan::CRect downTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x, cCurTile.y - 1)), tileSize);

	Fan::CRect upLeftTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x - 1, cCurTile.y + 1)), tileSize);

	Fan::CRect upRightTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x + 1, cCurTile.y + 1)), tileSize);

	Fan::CRect downRightTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x + 1, cCurTile.y - 1)), tileSize);

	Fan::CRect downLeftTile = Fan::CRect(STileDirector::getVec2FromIndex(Vec2(cCurTile.x - 1, cCurTile.y - 1)), tileSize);

	Vec2 ori = m_lCloseNode.back();

	bool upChk = (ori.y == tileRect.getMaxY());

	bool downChk = (ori.y == tileRect.getMinY());

	bool rightChk = (ori.x == tileRect.getMaxX());

	bool leftChk = (ori.x == tileRect.getMinX());

	//목적지와 같은 타일 상에 있을 때
	if (cDesTile == cCurTile)
	{
		m_lCloseNode.push_back(m_cDetiny);
		if (!m_lOpenNode.empty())
			m_lOpenNode.pop();
		return true;
	}

	setTargetIntheTile(tileRect, ori);
	if (upChk)
	{
		if (isDetination(cDesTile, Vec2(cCurTile.x, cCurTile.y+1)))
		{
			m_lCloseNode.push_back(m_cDetiny);
			if (!m_lOpenNode.empty())
				m_lOpenNode.pop();
			return true;
		}
		setTargetIntheTile(upTile, ori);
		if (rightChk)
		{
			if (isDetination(cDesTile, Vec2(cCurTile.x + 1, cCurTile.y)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			else if (isDetination(cDesTile, Vec2(cCurTile.x + 1, cCurTile.y + 1)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			setTargetIntheTile(rightTile, ori);
			setTargetIntheTile(upRightTile, ori);
		}
		else if (leftChk)
		{
			if (isDetination(cDesTile, Vec2(cCurTile.x - 1, cCurTile.y)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			else if (isDetination(cDesTile, Vec2(cCurTile.x - 1, cCurTile.y + 1)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			setTargetIntheTile(leftTile, ori);
			setTargetIntheTile(upLeftTile, ori);
		}
	}
	else if (downChk)
	{
		if (isDetination(cDesTile, Vec2(cCurTile.x, cCurTile.y - 1)))
		{
			m_lCloseNode.push_back(m_cDetiny);
			if (!m_lOpenNode.empty())
				m_lOpenNode.pop();
			return true;
		}
		setTargetIntheTile(downTile, ori);
		if (rightChk)
		{
			if (isDetination(cDesTile, Vec2(cCurTile.x + 1, cCurTile.y)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			else if (isDetination(cDesTile, Vec2(cCurTile.x + 1, cCurTile.y - 1)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			setTargetIntheTile(rightTile, ori);
			setTargetIntheTile(downRightTile, ori);
		}
		else if (leftChk)
		{
			if (isDetination(cDesTile, Vec2(cCurTile.x - 1, cCurTile.y)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			else if (isDetination(cDesTile, Vec2(cCurTile.x - 1, cCurTile.y - 1)))
			{
				m_lCloseNode.push_back(m_cDetiny);
				if (!m_lOpenNode.empty())
					m_lOpenNode.pop();
				return true;
			}
			setTargetIntheTile(leftTile, ori);
			setTargetIntheTile(downLeftTile, ori);
		}
	}
	else if (rightChk)
	{
		if (isDetination(cDesTile, Vec2(cCurTile.x + 1, cCurTile.y)))
		{
			m_lCloseNode.push_back(m_cDetiny);
			if (!m_lOpenNode.empty())
				m_lOpenNode.pop();
			return true;
		}
		setTargetIntheTile(rightTile, ori);
	}
	else if (leftChk)
	{
		if (isDetination(cDesTile, Vec2(cCurTile.x - 1, cCurTile.y)))
		{
			m_lCloseNode.push_back(m_cDetiny);
			if (!m_lOpenNode.empty())
				m_lOpenNode.pop();
			return true;
		}
		setTargetIntheTile(leftTile, ori);
	}
	
	


	if (m_lOpenNode.top().empty())
	{
		m_lOpenNode.pop();
		m_lCloseNode.pop_back();
		return false;
	}

	std::sort(m_lOpenNode.top().begin(), m_lOpenNode.top().end(), CC_CALLBACK_2(CPathFindingMachine::sortByDis, this));

	int size = m_lOpenNode.top().size();
	for (int i = 0; i < size; i++)
	{
		ErrorLogger::logVec2("Selected", m_lOpenNode.top()[i]);
		m_lCloseNode.push_back(m_lOpenNode.top()[i]);
		bool bFind = findPath();
		if (bFind)
		{
			if (!m_lOpenNode.empty())
				m_lOpenNode.pop();
			m_pObject->setPosition(m_lCloseNode.front());
			m_pObject->UpdateTransForm(0.0f);
			return true;
		}
	}

	//모든 길을 돌았을 때
	if (!m_lOpenNode.empty())
		m_lOpenNode.pop();

	log("warn! path find failed! / CPathFindingMachine::findPath");
	return false;
}

void CPathFindingMachine::deletePath()
{
	if (!m_lCloseNode.empty())
	{
		m_lCloseNode.clear();
	}
}

bool CPathFindingMachine::findPathByTile()
{
	Vec2 cCurPos = m_lCloseNode.back();

	Vec2 cCurTile = STileDirector::getIndexFromVec2(cCurPos);

	Vec2 cDesTile = STileDirector::getIndexFromVec2(m_cDetiny);

	ErrorLogger::logVec2("CurPos", cCurPos);
	ErrorLogger::logVec2("CurTile", cCurTile);
	ErrorLogger::logVec2("DesTile", cDesTile);

	//목적지와 같은 타일 상에 있을 때
	if (STileDirector::getIndexFromVec2(m_cDetiny) == cCurTile)
	{
		m_lCloseNode.push_back(m_cDetiny);
		if (!m_lOpenNode.empty())
			m_lOpenNode.pop();
		return true;
	}

	std::deque<Vec2> q;
	m_lOpenNode.push(q);

	Vec2 cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x, cCurTile.y + 1));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice1", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice1", cChoice);
		}
	}
	else
	{
		Vec2 des = m_pTileDirector->getFixedPath();
		m_lOpenNode.top().push_back(des);
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x + 1, cCurTile.y));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice2", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice2", cChoice);
		}
	}
	else
	{
		Vec2 des = m_pTileDirector->getFixedPath();
		m_lOpenNode.top().push_back(des);
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x, cCurTile.y - 1));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice3", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice3", cChoice);
		}
	}
	else
	{
		Vec2 des = m_pTileDirector->getFixedPath();
		m_lOpenNode.top().push_back(des);
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x - 1, cCurTile.y));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice4", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice4", cChoice);
		}
	}
	else
	{
		Vec2 des = m_pTileDirector->getFixedPath();
		m_lOpenNode.top().push_back(des);
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x - 1, cCurTile.y - 1));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice5", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice5", cChoice);
		}
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x + 1, cCurTile.y + 1));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice6", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice6", cChoice);
		}
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x + 1, cCurTile.y - 1));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
				ErrorLogger::logVec2("Choice7", cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
			ErrorLogger::logVec2("Choice7", cChoice);
		}
	}

	cChoice = STileDirector::getVec2FromIndex(Vec2(cCurTile.x - 1, cCurTile.y + 1));
	m_pObject->setPosition(cChoice);
	m_pObject->UpdateTransForm(0.0f);
	ErrorLogger::logVec2("Choice8", cChoice);
	if (!m_pTileDirector->collitionCheck())
	{
		if (m_lCloseNode.size() > 1)
		{
			if (cChoice != m_lCloseNode[m_lCloseNode.size() - 2])
			{
				m_lOpenNode.top().push_back(cChoice);
			}
		}
		else
		{
			m_lOpenNode.top().push_back(cChoice);
		}
	}
	else
	{
		Vec2 des = m_pTileDirector->getFixedPath();
		m_lOpenNode.top().push_back(des);
	}

	m_pObject->setPosition(m_lCloseNode.front());
	m_pObject->UpdateTransForm(0.0f);

	if (m_lOpenNode.top().empty())
	{
		m_lOpenNode.pop();
		m_lCloseNode.pop_back();
		return false;
	}

	std::sort(m_lOpenNode.top().begin(), m_lOpenNode.top().end(), CC_CALLBACK_2(CPathFindingMachine::sortByDis, this));

	if (CLinearFunction::getDistanceByVec2(cCurPos, m_lOpenNode.top()[0]) >
		CLinearFunction::getDistanceByVec2(m_cDetiny, cCurPos))
	{
		m_lCloseNode.push_back(m_cDetiny);
		if (!m_lOpenNode.empty())
			m_lOpenNode.pop();
		return true;
	}

	int size = m_lOpenNode.top().size();
	for (int i = 0; i < size; i++)
	{
		ErrorLogger::logVec2("Selected", m_lOpenNode.top()[i]);
		if (m_lCloseNode.back() == m_lOpenNode.top()[i])
		{
			m_lOpenNode.pop();
			return false;
		}
		m_lCloseNode.push_back(m_lOpenNode.top()[i]);
		bool bFind = findPathByTile();
		if (bFind)
		{
			if (!m_lOpenNode.empty())
				m_lOpenNode.pop();
			return true;
		}
		else
		{
			continue;
		}
	}

	//모든 길을 돌았을 때
	if (!m_lOpenNode.empty())
		m_lOpenNode.pop();

	return false;
}

Vec2 CPathFindingMachine::getPath()
{
	if (!m_lCloseNode.empty())
	{
		Vec2 cPos = m_lCloseNode.front();
		m_lCloseNode.pop_front();
		return cPos;
	}
	else
	{
		return m_pObject->getPosition();
	}
}

Vec2 CPathFindingMachine::getDestiny() const
{
	return m_cDetiny;
}

bool CPathFindingMachine::sortByDis(const Vec2 &cPos1, const Vec2 &cPos2)
{
	return CLinearFunction::getDistanceByVec2(cPos1, m_cDetiny) < CLinearFunction::getDistanceByVec2(cPos2, m_cDetiny);
}
