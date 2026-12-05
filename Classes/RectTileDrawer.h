#pragma once

#include "CRectTile.h"

class RectTileDrawer
{
private:
	Layer	*mLayer;
	std::vector<CRectTile*> mTiles;
	Vec2	mCurPos;
	Vec2	mMapSize;
	Size	mTileSize;
private:
	Vec2 getIndexFromVec2(const Vec2&);
public:
	RectTileDrawer(Layer*, const Vec2&, const Size&);

	~RectTileDrawer();

	void addTileByType(CTile::TileType);

	CTile::TileType getTileTypeAt(const Vec2 &_pos);

	Size getMapSize() const;

	Vec2 getRandomPos() const;
};