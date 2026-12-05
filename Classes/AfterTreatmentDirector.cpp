#include "stdafx.h"

AfterTreatmentDirector::AfterTreatmentDirector()
	: mGameOver(false)
{

}

AfterTreatmentDirector *AfterTreatmentDirector::m_pInstance = nullptr;

AfterTreatmentDirector *AfterTreatmentDirector::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new AfterTreatmentDirector;
	}
	return m_pInstance;
}

void AfterTreatmentDirector::afterTreatPlayer(CPlayer *_player)
{
	mGameOver = true;
	Director::getInstance()->setAnimationInterval(1.0f / 8.0f);
	GH::CGHAnimation *ani = CFactory::getInstance()->makePlayerAniByEquipAndState(_player->getEquipedItem(), -1);
	ani->addChild(_player->getNode());
	ani->setPosition(_player->getPosition());
	mAnis.push_back(ani);
}

void AfterTreatmentDirector::afterTreatPlant(CPlant *_plant)
{
	CPlant::PlantType type = _plant->getPlantType();

	Vec2 pos = _plant->getPosition();

	Node *node = _plant->getNode();

	GH::CGHAnimation *ani = CFactory::getInstance()->makePlantAniByTypeAndState(type, _plant->getGrowth(), -1);
	ani->setPosition(pos);
	ani->setAnchorPositon(Vec2(0.5f, 0.0f));
	ani->addChild(node);
	mAnis.push_back(ani);


	if (_plant->getGrowth())
	{
		GameSoundDirector::getInstance()->playEffectMusic("sound/ui/item_drop.mp3" , true);
		std::random_device rnd;

		int nOfItem = 0;

		Fan::Circle circle(_plant->getContentSize().width / 2, Vec2(pos.x, pos.y));

		switch (type)
		{
		case CPlant::PlantType::kBamboo:
			nOfItem = rnd() % 2 + 1; //대나무 줄기

			for (int i = 0; i < nOfItem; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kBambooTrunk);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}

			break;
		case CPlant::PlantType::kBigTree:
			nOfItem = rnd() % 2 + 4; //나무 줄기

			for (int i = 0; i < nOfItem; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kBambooTrunk);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}

			nOfItem = rnd() % 2 + 2; //사과
			for (int i = 0; i < nOfItem; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kBambooTrunk);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}
			break;
		case CPlant::PlantType::kSmallTree:
			nOfItem = rnd() % 2 + 1; //나뭇가지
			for (int i = 0; i < nOfItem; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kBranch);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}
			break;
			/*case CPlant::PlantType::kFig:
			nOfItem = rnd() % 2 + 1; //무화과
			for (int i = 0; i < nOfItem; i++)
			{
			pos = circle.getRandomPoint();
			CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kFig);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
			}

			//nOfItem = rnd() % 2 + 2; //무화과 씨앗
			for (int i = 0; i < 1; i++)
			{
			pos = circle.getRandomPoint();
			CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kFigSeed);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
			}
			break;*/
		case CPlant::PlantType::kRaspBerry:
			nOfItem = rnd() % 2 + 1; //산딸기
			for (int i = 0; i < nOfItem; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kRaspBerry);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}

			//nOfItem = rnd() % 2 + 2; //사과
			for (int i = 0; i < 1; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kRaspSeed);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}
			break;
		case CPlant::PlantType::kRock:
			nOfItem = rnd() % 3 + 1; //산딸기
			for (int i = 0; i < nOfItem; i++)
			{
				pos = circle.getRandomPoint();
				CItem *item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kBambooTrunk);
				item->setPosition(pos);
				item->addChild(node);
				SGameDirector::getInstance()->addItem(item);
			}
			break;
		}
	}

	
	ActionDirector::getInstance()->deleted(_plant);
	SGameDirector::getInstance()->getInterActionDirector()->killed(_plant);
	delete _plant;
}

void AfterTreatmentDirector::afterTreatAnimal(Animal *_animal)
{
	GH::CGHAnimation *ani = CFactory::getInstance()->makeNPCAniByTypeAndState(_animal->getNPCType(), _animal->getDeathState());
	ani->addChild(_animal->getNode());
	ani->setAnchorPositon(Vec2(0.0f, 0.5f));
	ani->setPosition(_animal->getPosition());
	mAnis.push_back(ani);

	Vec2 pos = _animal->getPosition();
	Node *node = _animal->getNode();

	random_device rnd;
	Fan::Circle circle(_animal->getContentSize().width / 2, Vec2(pos.x, pos.y));
	int nOfItem = 0;
	CItem *item = nullptr;

	GameSoundDirector::getInstance()->playEffectMusic("sound/ui/item_drop.mp3", true);
	switch (_animal->getNPCType())
	{
	case CNpc::NPCType::kBear:
		nOfItem = rnd() % 3 + 2; // 고기
		for (int i = 0; i < nOfItem; i++)
		{
			pos = circle.getRandomPoint();
			item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
		}

		nOfItem = rnd() % 2 + 1; // 가죽
		for (int i = 0; i < nOfItem; i++)
		{
			pos = circle.getRandomPoint();
			item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
		}

		pos = circle.getRandomPoint();
		item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
		item->setPosition(pos);
		item->addChild(node);
		SGameDirector::getInstance()->addItem(item);

		break;
	case CNpc::NPCType::kDeer:
		nOfItem = rnd() % 4 + 2;
		for (int i = 0; i < nOfItem; i++)
		{
			pos = circle.getRandomPoint();
			item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
		}

		//nOfItem = rnd() % 3 + 2;
		
		pos = circle.getRandomPoint();
		item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
		item->setPosition(pos);
		item->addChild(node);
		SGameDirector::getInstance()->addItem(item);
		break;
	case CNpc::NPCType::kPig:
		nOfItem = rnd() % 3 + 1;
		for (int i = 0; i < nOfItem; i++)
		{
			pos = circle.getRandomPoint();
			item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
		}

		nOfItem = rnd() % 4 + 2;
		for (int i = 0; i < nOfItem; i++)
		{
			pos = circle.getRandomPoint();
			item = CFactory::getInstance()->makeObjectItemByType(CItem::ItemCode::kMeat);
			item->setPosition(pos);
			item->addChild(node);
			SGameDirector::getInstance()->addItem(item);
		}
		break;
	}

	SGameDirector::getInstance()->getInterActionDirector()->killed(_animal);
	delete _animal;
}

void AfterTreatmentDirector::Update(const float &_dt)
{
	for (auto iter = mAnis.begin(); iter != mAnis.end(); iter++)
	{
		GH::CGHAnimation *ani = (*iter);
		ani->AnimationUpdate(_dt);
		if (ani->isFinished())
		{
			delete ani;
			mAnis.erase(iter);
			break;
		}
	}
}