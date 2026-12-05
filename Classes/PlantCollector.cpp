#include "stdafx.h"

PlantCollector::~PlantCollector()
{
	for (auto iter = mPlantVector.begin(); iter != mPlantVector.end(); iter++)
	{
		delete (*iter);
	}
	mPlantVector.clear();
}

void PlantCollector::Init(Layer *_layer)
{
	mLayer = _layer;
}

bool PlantCollector::canPlant(const Vec2 &_pos)
{
	if (SGameDirector::getInstance()->collitionMap(_pos))
		return false;
	CTile::TileType type = SGameDirector::getInstance()->getTileTypeAt(_pos);
	bool chk = false;
	switch (type)
	{
	case CTile::TileType::kGrass:
	case CTile::TileType::kDirt:
		chk = true;
		break;
	}
	return chk;
}

bool PlantCollector::plant(CPlant::PlantType _type, CPlant::PlantGrowth _growth, const Vec2 &_pos)
{
	if (!canPlant(_pos))
		return false;
	Size map = SGameDirector::getInstance()->getMapSize();

	CPlant *plant = CFactory::getInstance()->makePlantByType(_type, _growth);
	plant->setPosition(_pos);
	plant->addChild(mLayer);
	plant->setZOrder(map.height - _pos.y);
	addPlant(plant);

	return true;
}

bool PlantCollector::plant(CPlant *_plant)
{
	_plant->addChild(mLayer);
	mPlantVector.push_back(_plant);
	return true;
}

CPlant::PlantType PlantCollector::getSpawnRate()
{
	random_device rnd;

	int rate = rnd() % 100;

	if (rate <= 45)
		return CPlant::PlantType::kTree;
	else if (rate <= 49)
		return CPlant::PlantType::kBamboo;
	else if (rate <= 54)
		return CPlant::PlantType::kBigTree;
	else if (rate <= 64)
		return CPlant::PlantType::kRock;
	else if (rate <= 90)
		return CPlant::PlantType::kSmallTree;
	else
		return CPlant::PlantType::kRaspBerry;
}

void PlantCollector::spawnPlants()
{
	Size map = SGameDirector::getInstance()->getMapSize();

	random_device rnd;

	int nOfGroup = rnd() % 10 + 10;

	for (int i = 0; i < nOfGroup; i++)
	{
		float radius = rnd() % 100 + 100;

		Vec2 center = SGameDirector::getInstance()->getRandomPos();

		while (1)
		{
			if (canPlant(center))
				break;
			else
				center = SGameDirector::getInstance()->getRandomPos();
		}

		Fan::Circle circle(radius, center);

		int nOfTree = rnd() % (int)(radius / 10) + 5;

		for (int j = 0; j < nOfTree; j++)
		{
			int random = rnd() % 5;
			CPlant::PlantType type = getSpawnRate();
			
			Vec2 randPos = circle.getRandomPoint();
			while (1)
			{
				if (!SGameDirector::getInstance()->collitionMap(randPos))
				{
					break;
				}
				else
				{
					randPos = circle.getRandomPoint();
				}
			}

			bool chk = plant(type, CPlant::PlantGrowth::Adult, randPos);

			if (!chk)
				j--;
		}
	}
	int nOfTree = rnd() % ((int)map.width / 10) + 20;

	for (int i = 0; i < nOfTree; i++)
	{
		int random = rnd() % 6;
		CPlant::PlantType type = getSpawnRate();

		Vec2 pos = SGameDirector::getInstance()->getRandomPos();

		bool chk = plant(type, CPlant::PlantGrowth::Adult, pos);

		if (!chk)
			i--;
	}

	int nOfStone = rnd() % ((int)map.width / 100) + 20;

	for (int i = 0; i < nOfStone; i++)
	{
		CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kStone);
		item->addChild(mLayer);
		item->setPosition(SGameDirector::getInstance()->getRandomPos());
		SGameDirector::getInstance()->addItem(item);
	}
}

void PlantCollector::addPlant(CPlant *_plant)
{
	mPlantVector.push_back(_plant);
}

void PlantCollector::Update(float dt)
{
	bool chk = SInputDirector::getInstance()->isTouching();
	Vec2 touchPos;
	if (chk)
		touchPos = SInputDirector::getInstance()->getTouchPos();
	for (auto iter = mPlantVector.begin(); iter != mPlantVector.end(); iter++)
	{
		CPlant *plant = (*iter);
		plant->Update(dt);
		SGameDirector::getInstance()->getInterActionDirector()->playerPlant(plant);

		if (chk)
		{
			if (plant->getRect().containsPoint(touchPos))
			{
				SGameDirector::getInstance()->getInterActionDirector()->interactUnit(true, plant);
			}
		}

		if (plant->getHealth() == 0)
		{
			AfterTreatmentDirector::getInstance()->afterTreatPlant(plant);
			mPlantVector.erase(iter);
			break;
		}
	}
}

void PlantCollector::saveData() const
{
	SFileDirector::writeFile(mPlantVector);
}