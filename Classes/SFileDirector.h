#pragma once

#include <string>

class SFileDirector
{
private:
	static void readCraftFile(std::string);
	
	static void readMapFile(std::string);

	static CTimer readTime(std::stringstream&);

	static Animal *readAnimal(const int&);

	static CPlant *readPlant(const int&);

	static CItem *readItem(const int&);

	static CItem *readInvenItem(const int&, const bool& = false);

	/**write files**/
	static void writeTime(const CTimer&, ofstream&);

	static void writeFile(const CPlant*, const int &_num);

	static void writeFile(const Animal*, const int &);

	static void writeFile(CItem*, const int &, const bool & = false, const bool & = false);
public:
	static void readFile(std::string);

	static CPlayer *readFile();

	static CTimer readTime();

	static AnimalSpawner *readAnimalDFile(Layer*);

	static PlantCollector *readPlantDFile(Layer*);

	static ItemDirector *readItemDFile(Layer*);

	static CInventory *readInven(Layer *_ui);

	static void writeFile(const SGameDirector*);

	static void writeFile(const CPlayer*);

	static void writeFile(const std::vector<CPlant*>&);

	static void writeFile(const std::vector<Animal*>&);

	static void writeFile(const std::vector<CItem*>&);

	static void writeInventory(const std::vector<CItem*> &_inven, const std::vector<CItem*> &_quickon);
};