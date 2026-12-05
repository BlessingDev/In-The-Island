#include "stdafx.h"

DiamondMapDrawer::DiamondMapDrawer(Size &_size, Vec2 &_pos, Layer *_layer)
	: mTileSize(_size), mCurTileX(0.0f), mMapSize(_pos), mLayer(_layer)
{
	CDiamondTile *tile = new CDiamondTile(_size, Vec2(0, mMapSize.y*mTileSize.height), CDiamondTile::TileType::kDirt);
	tile->Init();
	Vec2 *vertexes = tile->getVertexes();
	mLine = new CLinearFunction(vertexes[1], vertexes[2]);

	delete vertexes;
	delete tile;
}

DiamondMapDrawer::~DiamondMapDrawer()
{
	delete mLine;
	if (!mTiles.empty())
	{
		mTiles.clear();
	}
}

void DiamondMapDrawer::goToNextLine()
{
	mCurTileX = 0.0f;
	mLine->parrarrelTranslationByY(mTileSize.height);
}

void DiamondMapDrawer::addTileOnTheLine(CDiamondTile::TileType _type)
{
	Vec2 pos = Vec2(mCurTileX, mLine->getYFromFunc(mCurTileX));
	CDiamondTile *tile = CFactory::makeDTileByType(_type, pos, mTileSize);
	tile->addChild(mLayer);
	tile->Update(0.0f);

	mCurTileX += mTileSize.width / 2;
}

void DiamondMapDrawer::Update(float dt)
{
	for (auto iter = mTiles.begin(); iter!= mTiles.end(); iter++)
	{
		(*iter)->Update(dt);
	}
}