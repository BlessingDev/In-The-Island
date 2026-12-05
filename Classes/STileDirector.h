#pragma once

#include "CRectTile.h"
#include "cocos2d.h"

class STileDirector
{
private:
	Fan::CUnit	*m_pUnit;
	static bool m_bInit;
	static Vec2 m_cEntireSize;
	static Size m_cBaseSize;
	static std::vector<std::vector<CRectTile*>> m_vTiles;
	static std::vector<Fan::CUnit*>		m_vObjects;
public:
	STileDirector()
	{
	}

	static void Init(Layer*, const Size& = Size(30, 30), const Vec2& = Vec2(300, 300));

	void setUnit(Fan::CUnit*);

	void setEntireSize(Vec2);

	Vec2 getEntireSize() const;

	static Size getTileSize();

	static void addObject(Fan::CUnit*);

	static void deleteObject(Fan::CUnit*);

	static void Update(float);

	static Vec2 getIndexFromVec2(Vec2);

	static Vec2 getVec2FromIndex(Vec2);

	static Vec2 getFixedDestiny(Fan::CUnit*, const Vec2 &_des, const Vec2 &_ori);

	Vec2 getFixedPath();

	static Vec2 getMapSize();

	bool collitionCheck();
	static bool collitionCheck(Fan::CUnit *_unit1, Fan::CUnit *_unit2);
};