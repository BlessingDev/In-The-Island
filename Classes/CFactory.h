#pragma once

#include "CItem.h"

class CFactory
{
private:
	static CFactory *mInstance;

	CFactory();
public:
	static CFactory *getInstance();

	CItem *makeObjectItemByType(CItem::ItemCode);

	CItem *makeIconItemByType(CItem::ItemCode, CInventory*, const bool &_craft = false);

	GH::CGHAnimation *makePlayerAniByEquipAndState(CItem::ItemCode, const int&);

	GH::CGHAnimation *makeNPCAniByTypeAndState(CNpc::NPCType, const int&);

	GH::CGHAnimation *makePlantAniByTypeAndState(CPlant::PlantType, CPlant::PlantGrowth, const int&);

	GH::CGHSprite *makeItemExplainByType(CItem::ItemCode, const bool &_craft);

	CPlant *makePlantByType(CPlant::PlantType, CPlant::PlantGrowth);

	 Animal *makeAnimalByType(CNpc::NPCType);

	static CDiamondTile *makeDTileByType(CDiamondTile::TileType, const Vec2&, const Size&);

	static CRectTile *makeRTileByType(CRectTile::TileType, const Vec2&, const Size&);

	static void setScaleTo(const Size &_size, Fan::CUnit*);

	static void setScaleTo(const Size &_size, Node *_node);
};