#include "stdafx.h"

AnimalSpawner::AnimalSpawner(Layer *_layer)
	: mLayer(_layer)
{

}

AnimalSpawner::~AnimalSpawner()
{
	for (auto iter = mAnimals.begin(); iter != mAnimals.end(); iter++)
	{
		delete (*iter);
	}
	mAnimals.clear();
}

bool AnimalSpawner::canPut(const Vec2 &_pos) const
{
	if (SGameDirector::getInstance()->collitionMap(_pos))
		return false;
	CTile::TileType type = SGameDirector::getInstance()->getTileTypeAt(_pos);
	bool chk = true;

	switch (type)
	{
	case CTile::TileType::kSea:
		chk = false;
		break;
	}
	return chk;
}

void AnimalSpawner::initAni()
{
	for (auto iter = mAnimals.begin(); iter != mAnimals.end(); iter++)
	{
		Animal *animal = (*iter);

		Node *node = animal->getNode();

		animal->Init();

		animal->addChild(node);
	}
}

bool AnimalSpawner::putAnimal(CNpc::NPCType type)
{
	Animal *animal = CFactory::getInstance()->makeAnimalByType(type);
	animal->addChild(mLayer);
	Vec2 pos = SGameDirector::getInstance()->getRandomPos();
	animal->setPosition(pos);
	while (1)
	{
		if (animal->mapCollision())
		{
			pos = SGameDirector::getInstance()->getRandomPos();
			animal->setPosition(pos);
		}
		else
			break;
	}


	mAnimals.push_back(animal);
	return true;
}

bool AnimalSpawner::putAnimal(Animal *_animal)
{
	_animal->addChild(mLayer);
	mAnimals.push_back(_animal);
	return true;
}

void AnimalSpawner::setPlayer(CPlayer *_player)
{
	for (auto iter = mAnimals.begin(); iter != mAnimals.end(); iter++)
	{
		
		(*iter)->setPlayer(_player);
	}
}

void AnimalSpawner::Update(const float &_dt)
{
	bool chk = SInputDirector::getInstance()->isTouching();
	Vec2 touchPos;
	if (chk)
		touchPos = SInputDirector::getInstance()->getTouchPos();

	for (auto iter = mAnimals.begin(); iter != mAnimals.end(); iter++)
	{
		Animal *animal = (*iter);
		animal->Update(_dt);
		if (animal->getHealth() == 0)
		{
			AfterTreatmentDirector::getInstance()->afterTreatAnimal(animal);
			mAnimals.erase(iter);
			break;
		}
		if (chk)
		{
			if (animal->getRect().containsPoint(touchPos))
			{
				SGameDirector::getInstance()->getInterActionDirector()->interactUnit(true, animal);
			}
		}
	}

	if (mBefDay != SGameDirector::getInstance()->getTime().getDay())
	{
		spawnMonster();
	}
	mBefDay = SGameDirector::getInstance()->getTime().getDay();
}

void AnimalSpawner::spawnMonster()
{
	int day = SGameDirector::getInstance()->getTime().getDay();

	if (day <= 4)
	{
		for (int i = 0; i < 2; i++)
		{
			putAnimal(CNpc::NPCType::kBear);
			
		}
		for (int i = 0; i < 3; i++)
		{
			putAnimal(CNpc::NPCType::kDeer);

			putAnimal(CNpc::NPCType::kPig);
		}

	}
}

void AnimalSpawner::saveData() const
{
	SFileDirector::writeFile(mAnimals);
}