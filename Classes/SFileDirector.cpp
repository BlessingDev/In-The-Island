#include "stdafx.h"

#pragma region readFile
void SFileDirector::readFile(std::string _file)
{
	auto path = FileUtils::getInstance()->fullPathForFilename(_file);
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	stream >> str;
	if (str == "Crafting")
	{
		readCraftFile(data);
	}
	else if (str == "Map")
	{
		readMapFile(data);
	}
}

void SFileDirector::readCraftFile(std::string _data)
{
	stringstream stream(_data);

	std::string str = "";

	CCraftInfo	*info = nullptr;

	CItem::ItemCode code = CItem::ItemCode::kNone;

	int num = 0;

	while (!stream.eof())
	{
		stream >> str;
		if (str == "Target")
		{
			stream >> str;
			code = (CItem::ItemCode)atoi(str.c_str());
			info = new CCraftInfo(code);
		}
		else if (str == "Ing")
		{
			stream >> str;
			code = (CItem::ItemCode)atoi(str.c_str());
		}
		else if (str == "Num")
		{
			stream >> str;
			num = atoi(str.c_str());
			info->addNeededItem(code, num);
		}
		else if (str == "Finish")
		{
			SGameDirector::getInstance()->getCraftingDirector()->addInfo(*info);
			delete info;
			info = nullptr;
		}
	}
}

void SFileDirector::readMapFile(std::string _data)
{
	stringstream stream(_data);

	std::string str;

	CTile::TileType type;

	Vec2 mSize;

	Size tSize;

	while (!stream.eof())
	{
		stream >> str;
		if (str == "MapSize")
		{
			stream >> str;
			mSize.x = atof(str.c_str());
			stream >> str;
			mSize.y = atof(str.c_str());
		}
		else if (str == "TileSize")
		{
			stream >> str;
			tSize.width = atof(str.c_str());
			stream >> str;
			tSize.height = atof(str.c_str());
		}
		else if (str == "Data")
		{
			RectTileDrawer *drawer = new RectTileDrawer(SGameDirector::getInstance()->getRunningLayer(), mSize, tSize);
			for (int i = 0; i < mSize.x*mSize.y; i++)
			{
				stream >> str;
				type = (CTile::TileType)atoi(str.c_str());
				drawer->addTileByType(type);
			}
			SGameDirector::getInstance()->setRTileDrawer(drawer);
		}
	}
}

#pragma endregion

#pragma region writeFile
void SFileDirector::writeTime(const CTimer &_time, ofstream &_file)
{
	_file << "Time" << endl;

	_file << "Day " << _time.getDay() << endl;
	_file << "Hour " << (float)_time.getTime() << endl;
}

void SFileDirector::writeFile(const SGameDirector *_director)
{
	auto str = FileUtils::getInstance()->fullPathForFilename("save/game.dat");

	ofstream file(str);

	writeTime(_director->getTime(), file);
}

void SFileDirector::writeFile(const CPlayer *_player)
{
	auto str = FileUtils::getInstance()->fullPathForFilename("save/player.dat");

	ofstream file(str);

	file << "Pos ";
	file << _player->getPosition().x << " " << _player->getPosition().y << endl;

	file << "Hunger ";
	file << _player->getHunger() << endl;

	file << "Health ";
	file << _player->getHealth() << endl;

	file << "Equip ";
	file << _player->getEquipedItem() << endl;

	file.close();
}

void SFileDirector::writeFile(const CPlant *_plant, const int &_num)
{
	char fileName[256] = { 0, };

	sprintf(fileName, "save/plant/plant%d.dat", _num);

	auto str = FileUtils::getInstance()->fullPathForFilename(fileName);

	ofstream file(str);

	file << "Type ";
	file << _plant->getPlantType() << endl;

	file << "Growth ";
	file << _plant->getGrowth() << endl;

	file << "Pos ";
	file << _plant->getPosition().x << " " << _plant->getPosition().y << endl;

	file << "Health ";
	file << _plant->getHealth() << endl;

	writeTime(_plant->getPlantedTime(), file);

	file.close();
}

void SFileDirector::writeFile(const std::vector<CPlant*> &_vector)
{
	auto str = FileUtils::getInstance()->fullPathForFilename("save/d_plant.dat");

	ofstream file(str);

	file << "Num ";
	file << _vector.size() << endl;

	file.close();
	int i = 0;
	for (auto iter = _vector.begin(); iter != _vector.end(); iter++, i++)
	{
		writeFile((*iter), i);
	}
}

void SFileDirector::writeFile(const Animal *_animal, const int &_num)
{
	char fileName[256] = { 0, };

	sprintf(fileName, "save/animal/animal%d.dat", _num);

	auto str = FileUtils::getInstance()->fullPathForFilename(fileName);

	ofstream file(str);

	file << "Type " << _animal->getNPCType() << endl;

	file << "Pos " << _animal->getPosition().x << " " << _animal->getPosition().y << endl;

	file << "Health " << _animal->getHealth() << endl;

	file.close();
}

void SFileDirector::writeFile(const std::vector<Animal*> &_vector)
{
	auto str = FileUtils::getInstance()->fullPathForFilename("save/d_animal.dat");

	ofstream file(str);

	file << "Num ";
	file << _vector.size() << endl;

	file.close();
	int i = 0;
	for (auto iter = _vector.begin(); iter != _vector.end(); iter++, i++)
	{
		writeFile((*iter), i);
	}
}

void SFileDirector::writeFile(const std::vector<CItem*> &_items)
{
	auto str = FileUtils::getInstance()->fullPathForFilename("save/d_item.dat");

	ofstream file(str);

	file << "Num ";
	file << _items.size() << endl;

	file.close();
	int i = 0;
	for (auto iter = _items.begin(); iter != _items.end(); iter++, i++)
	{
		writeFile((*iter), i);
	}
}

void SFileDirector::writeFile(CItem *_item, const int &_num, const bool &_isInven, const bool &_isQuickon)
{
	char fileName[256] = { 0, };

	if (_isInven)
		sprintf(fileName, "save/inven/item%d.dat", _num);
	else
		sprintf(fileName, "save/item/item%d.dat", _num);
	if (_isQuickon)
		sprintf(fileName, "save/quickon/item%d.day", _num);

	auto str = FileUtils::getInstance()->fullPathForFilename(fileName);

	ofstream file(str);

	file << "Code " << _item->getItemCode() << endl;

	file << "Pos " << _item->getPosition().x << " " << _item->getPosition().y << endl;

	CCraftedItem *cItem = dynamic_cast<CCraftedItem*>(_item);
	CEnvironmentItem *eItem = dynamic_cast<CEnvironmentItem*>(_item);

	if (cItem)
		file << "Durability " << cItem->getDurability() << endl;
	else if (eItem)
		file << "Num " << eItem->getNum() << endl;

	file.close();
}

void SFileDirector::writeInventory(const std::vector<CItem*> &_inven, const std::vector<CItem*> &_quickon)
{
	auto str = FileUtils::getInstance()->fullPathForFilename("save/d_inven.dat");

	ofstream file(str);


	
	file.close();
	int i = 0;
	int count = 0;
	for (auto iter = _inven.begin(); iter != _inven.end(); iter++, i++)
	{
		if ((*iter))
		{
			writeFile((*iter), i, true);
			count++;
		}
	}
	file << "InvenNum ";
	file << count << endl;

	count = 0;
	for (auto iter = _quickon.begin(); iter != _quickon.end(); iter++, i++)
	{
		if ((*iter))
		{
			writeFile((*iter), i, true, true);
			count++;
		}
	}
	file << "QuickNum ";
	file << count << endl;

}

#pragma endregion

#pragma region readFile

Animal *SFileDirector::readAnimal(const int &_num)
{
	char file[256] = { 0, };

	sprintf(file, "save/animal/animal%d.dat", _num);

	auto path = FileUtils::getInstance()->fullPathForFilename(file);
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	Animal *animal = nullptr;

	while (!stream.eof())
	{
		stream >> str;
		if (str == "Type")
		{
			CNpc::NPCType type;

			stream >> str;

			type = static_cast<CNpc::NPCType>(atoi(str.c_str()));

			animal = CFactory::getInstance()->makeAnimalByType(type);
			if (!animal)
				log("animal not Initialized! / SFileDirector::readFile");
		}
		else if (str == "Pos")
		{
			Vec2 pos;
			stream >> str;

			pos.x = atof(str.c_str());

			stream >> str;
			pos.y = atof(str.c_str());

			animal->setPosition(pos);
		}
		else if (str == "Health")
		{
			float val = 0.0f;
			stream >> str;

			val = atof(str.c_str());

			animal->addHealth(val - animal->getHealth());
		}
	}
	return animal;
}

CPlant *SFileDirector::readPlant(const int &_num)
{
	char file[256] = { 0, };

	sprintf(file, "save/plant/plant%d.dat", _num);

	auto path = FileUtils::getInstance()->fullPathForFilename(file);
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	CPlant *plant = nullptr;
	CPlant::PlantType type;
	CPlant::PlantGrowth growth;

	while (!stream.eof())
	{
		stream >> str;
		if (str == "Type")
		{
			stream >> str;

			type = static_cast<CPlant::PlantType>(atoi(str.c_str()));
		}
		else if (str == "Growth")
		{
			stream >> str;

			growth = static_cast<CPlant::PlantGrowth>(atoi(str.c_str()));

			plant = CFactory::getInstance()->makePlantByType(type, growth);
		}
		else if (str == "Pos")
		{
			Vec2 pos;
			stream >> str;

			pos.x = atof(str.c_str());

			stream >> str;
			pos.y = atof(str.c_str());

			plant->setPosition(pos);
		}
		else if (str == "Health")
		{
			float val = 0.0f;
			stream >> str;

			val = atof(str.c_str());

			plant->addHealth(val - plant->getHealth());
		}
		else if (str == "Time")
		{
			plant->setPlantedTime(readTime(stream));
		}
	}
	return plant;
}

CItem *SFileDirector::readItem(const int &_num)
{
	char file[256] = { 0, };

	sprintf(file, "save/item/item%d.dat", _num);

	auto path = FileUtils::getInstance()->fullPathForFilename(file);
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	CItem *item = nullptr;

	while (!stream.eof())
	{
		stream >> str;
		if (str == "Code")
		{
			CItem::ItemCode code;

			stream >> str;

			code = static_cast<CItem::ItemCode>(atoi(str.c_str()));

			item = CFactory::getInstance()->makeObjectItemByType(code);
		}
		else if (str == "Pos")
		{
			Vec2 pos;
			stream >> str;

			pos.x = atof(str.c_str());

			stream >> str;
			pos.y = atof(str.c_str());

			item->setPosition(pos);
		}
	}
	return item;
}

CItem *SFileDirector::readInvenItem(const int &_num, const bool &_quickOn)
{
	char file[256] = { 0, };

	sprintf(file, "save/inven/item%d.dat", _num);
	if (_quickOn)
		sprintf(file, "save/quickon/item%d.dat", _num);

	auto path = FileUtils::getInstance()->fullPathForFilename(file);
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	CItem *item = nullptr;

	while (!stream.eof())
	{
		stream >> str;
		if (str == "Code")
		{
			stream >> str;
			CItem::ItemCode code = static_cast<CItem::ItemCode>(atoi(str.c_str()));


		}
	}

	return item;
}

CPlayer *SFileDirector::readFile()
{
	auto path = FileUtils::getInstance()->fullPathForFilename("save/player.dat");
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;

	CPlayer *player = new CPlayer();

	while (!stream.eof())
	{
		stream >> str;
		if (str == "Pos")
		{
			Vec2 pos;
			stream >> str;

			pos.x = atof(str.c_str());
			pos.y = atof(str.c_str());

			player->setPosition(pos);
		}
		else if (str == "Hunger")
		{
			float val = 0.0f;
			stream >> str;

			val = atof(str.c_str());

			player->addHunger(val - 100);
		}
		else if (str == "Health")
		{
			float val = 0.0f;
			stream >> str;

			val = atof(str.c_str());

			player->addHealth(val - 100);
		}
		else if (str == "Equip")
		{
			CItem::ItemCode code;
			stream >> str;

			code = static_cast<CItem::ItemCode>(atoi(str.c_str()));

			player->setEquipedItem(code);
		}
	}

	return player;
}

CTimer SFileDirector::readTime(std::stringstream &_stream)
{
	std::string str;

	int day = 0;

	float hour = 0.0f;
	while (!_stream.eof())
	{
		_stream >> str;
		if (str == "Day")
		{
			_stream >> str;

			day = atoi(str.c_str());
		}
		if (str == "Hour")
		{
			_stream >> str;

			hour = atof(str.c_str());
		}
	}

	return CTimer(24, day, hour);
}

CTimer SFileDirector::readTime()
{
	auto path = FileUtils::getInstance()->fullPathForFilename("save/game.dat");
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;

	stream >> str;
	return readTime(stream);
}

AnimalSpawner *SFileDirector::readAnimalDFile(Layer *_layer)
{
	auto path = FileUtils::getInstance()->fullPathForFilename("save/d_animal.dat");
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	AnimalSpawner *spawner = new AnimalSpawner(_layer);
	int num = 0;

	stream >> str;
	stream >> str;

	num = atoi(str.c_str());

	for (int i = 0; i < num; i++)
	{
		Animal *animal = readAnimal(i);
		spawner->putAnimal(animal);
	}
	return spawner;
}

PlantCollector *SFileDirector::readPlantDFile(Layer *_layer)
{
	auto path = FileUtils::getInstance()->fullPathForFilename("save/d_plant.dat");
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	PlantCollector *spawner = new PlantCollector();
	spawner->Init(_layer);
	int num = 0;

	stream >> str;
	stream >> str;

	num = atoi(str.c_str());

	for (int i = 0; i < num; i++)
	{
		CPlant *plant = readPlant(i);
		spawner->plant(plant);
	}
	return spawner;
}

ItemDirector *SFileDirector::readItemDFile(Layer *_layer)
{
	auto path = FileUtils::getInstance()->fullPathForFilename("save/d_item.dat");
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	ItemDirector *spawner = new ItemDirector();
	int num = 0;

	stream >> str;
	stream >> str;

	num = atoi(str.c_str());

	for (int i = 0; i < num; i++)
	{
		CItem *item = readItem(i);
		item->addChild(_layer);
		spawner->addItem(item);
	}
	return spawner;
}

CInventory *SFileDirector::readInven(Layer *_uiLayer)
{
	auto path = FileUtils::getInstance()->fullPathForFilename("save/d_inven.dat");
	auto data = FileUtils::getInstance()->getStringFromFile(path);

	stringstream stream(data);
	std::string str;
	int num = 0;
	CInventory *inven = new CInventory();
	CFreeObject *unit = new CFreeObject(ObjectType::None);
	unit->addChild(_uiLayer);

	stream >> str;

	stream >> str;
	num = atoi(str.c_str());

	for (int i = 0; i < num; i++)
	{
		CItem *item = readInvenItem(i);
		inven->addItem(item);
	}
	stream >> str;

	stream >> str;
	num = atoi(str.c_str());
	for (int i = 0; i < num; i++)
	{
		CItem *item = readInvenItem(i, true);
		inven->addQuickon(item, i);
	}
	return inven;
}

#pragma endregion