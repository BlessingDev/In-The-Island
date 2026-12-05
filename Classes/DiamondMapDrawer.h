#pragma once

#include "CLinearFunction.h"
#include "CDiamondTile.h"

class DiamondMapDrawer
{
private:
	CLinearFunction *mLine = nullptr;
	Layer			*mLayer;
	Vec2			mMapSize;
	Size			mTileSize;
	float			mCurTileX;
	std::vector<CDiamondTile*> mTiles;
public:
	DiamondMapDrawer(Size&, Vec2&, Layer*);

	~DiamondMapDrawer();

	void goToNextLine();

	void addTileOnTheLine(CDiamondTile::TileType);

	void Update(float);
};