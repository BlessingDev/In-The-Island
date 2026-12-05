#include "stdafx.h"

SMapDirector *SMapDirector::m_pInstance = nullptr;

SMapDirector *SMapDirector::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new SMapDirector;
	}
	return m_pInstance;
}

void SMapDirector::setLayer(Layer *pLayer)
{
	m_pLayer = pLayer;
}

void SMapDirector::setPlayer(CPlayer *pPlayer)
{
	m_pPlayer = pPlayer;
}

void SMapDirector::Update(float dt)
{
	Vec2 playerPos = m_pPlayer->getPosition();
	Vec2 movePos = m_pLayer->getPosition();
	if (playerPos.x > D_DESIGN_WIDTH/2 && playerPos.x < STileDirector::getMapSize().x - D_DESIGN_WIDTH/2)
	{
		movePos.x = -playerPos.x + D_DESIGN_WIDTH/2;
	}
	if (playerPos.y > D_DESIGN_HEIGHT / 2 && playerPos.y < STileDirector::getMapSize().y - D_DESIGN_HEIGHT/2)
	{
		movePos.y = -playerPos.y + D_DESIGN_HEIGHT/2;
	}
	m_pLayer->setPosition(movePos);
}

Vec2 SMapDirector::getMovedPos() const
{
	Vec2 playerPos = m_pPlayer->getPosition();
	Size mSize = SGameDirector::getInstance()->getMapSize();
	Vec2 pos;
	if (playerPos.x > D_DESIGN_WIDTH / 2 && playerPos.x < STileDirector::getMapSize().x - D_DESIGN_WIDTH/2)
	{
		pos.x = (playerPos.x - D_DESIGN_WIDTH/2);
		if (playerPos.x > mSize.width - D_DESIGN_WIDTH / 2)
		{
			pos.x -= playerPos.x - mSize.width + D_DESIGN_WIDTH / 2;
		}
	}
	if (playerPos.y > D_DESIGN_HEIGHT / 2 && playerPos.y < STileDirector::getMapSize().y - D_DESIGN_HEIGHT/2)
	{
		pos.y = (playerPos.y - D_DESIGN_HEIGHT / 2);
		if (playerPos.y > mSize.height - D_DESIGN_HEIGHT / 2)
		{
			pos.y -= playerPos.y - mSize.height + D_DESIGN_HEIGHT / 2;
		}
	}
	return pos;
}