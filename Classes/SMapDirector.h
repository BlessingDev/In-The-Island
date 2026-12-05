#pragma once

#include "STileDirector.h"
#include "CPlayer.h"
#include "cocos2d.h"
using namespace cocos2d;

class SMapDirector
{
private:
	static SMapDirector *m_pInstance;
private:
	SMapDirector()
	{
	}
private:
	Layer *m_pLayer;
	CPlayer *m_pPlayer;
public:
	static SMapDirector *getInstance();

	void setLayer(Layer*);

	void setPlayer(CPlayer*);

	void Update(float);

	Vec2 getMovedPos() const;
};