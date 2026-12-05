#pragma once

#include "Animal.h"

class AnimalSpawner
{
private:
	std::vector<Animal*> mAnimals;
	Layer	*mLayer;
	int mBefDay = -1;
private:
	/*
	@brief 놓을 수 있는가
	*/
	bool canPut(const Vec2&) const;
public:
	AnimalSpawner(Layer*);

	~AnimalSpawner();

	void initAni();

	bool putAnimal(CNpc::NPCType);

	bool putAnimal(Animal*);

	void setPlayer(CPlayer*);

	void saveData() const;

	void Update(const float&);

	void spawnMonster();

	
};