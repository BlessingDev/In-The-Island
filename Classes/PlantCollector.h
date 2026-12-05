#pragma once

#include "CPlant.h"

class PlantCollector
{
private:
	std::vector<CPlant*> mPlantVector;
	Layer				*mLayer;
private:
	CPlant::PlantType getSpawnRate();

	bool isPlantable(const Vec2&);
public:
	~PlantCollector();

	void Init(Layer*);

	void spawnPlants();

	bool canPlant(const Vec2&);

	bool plant(CPlant::PlantType, CPlant::PlantGrowth, const Vec2&);

	bool plant(CPlant*);

	void addPlant(CPlant*);

	void saveData() const;

	void Update(float dt);
};