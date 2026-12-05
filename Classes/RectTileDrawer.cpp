#include "stdafx.h"

RectTileDrawer::RectTileDrawer(Layer *_layer, const Vec2 &_mapSize, const Size &_tileSize)
	:mLayer(_layer), mMapSize(_mapSize), mTileSize(_tileSize), mCurPos(Vec2(0, _mapSize.y - 1))
{

}

RectTileDrawer::~RectTileDrawer()
{
	for (auto iter = mTiles.begin(); iter != mTiles.end(); iter++)
	{
		delete (*iter);
	}
	mTiles.clear();
}

Vec2 RectTileDrawer::getIndexFromVec2(const Vec2 &_pos)
{
	if (_pos.x<0 || _pos.x>getMapSize().width ||
		_pos.y<0 || _pos.y>getMapSize().height)
	{
		return Vec2(-1, - 1);
	}

	Vec2 tileIdx;

	tileIdx.x = (int)(_pos.x / mTileSize.width);
	tileIdx.y = (int)(_pos.y / mTileSize.height);

	return tileIdx;
}

void RectTileDrawer::addTileByType(CTile::TileType _type)
{
	CRectTile *tile = CFactory::makeRTileByType(_type, Vec2(mCurPos.x*mTileSize.width+mTileSize.width/2, mCurPos.y*mTileSize.height+mTileSize.height/2), mTileSize);
	tile->addChild(mLayer);
	tile->Update(0.0f);
	mTiles.push_back(tile);
	mCurPos.x++;
	if (mCurPos.x >= mMapSize.x)
	{
		mCurPos.x = 0;
		mCurPos.y--;
	}
}

CTile::TileType RectTileDrawer::getTileTypeAt(const Vec2 &_pos)
{
	Vec2 tileIdx = getIndexFromVec2(_pos);

	int idx = 0;
	idx += tileIdx.y*mMapSize.x;
	idx += tileIdx.x;

	return mTiles.at(idx)->getTileType();
}

Size RectTileDrawer::getMapSize() const
{
	return Size(mTileSize.width*mMapSize.x, mTileSize.height*mMapSize.y);
}

Vec2 RectTileDrawer::getRandomPos() const
{
	Vec2 pos;
	random_device rnd;
	Size map = getMapSize();
	pos.x = rnd() % (int)map.width;
	pos.y = rnd() % (int)map.height;

	return pos;
}