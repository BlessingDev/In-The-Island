#include "stdafx.h"

CFactory *CFactory::mInstance = nullptr;

CFactory::CFactory()
{

}

CFactory *CFactory::getInstance()
{
	if (!mInstance)
		mInstance = new CFactory();
	return mInstance;
}

CItem *CFactory::makeObjectItemByType(CItem::ItemCode _code)
{
	CItem *item = nullptr;
	GH::CGHSprite *sprite = nullptr;
	switch (_code)
	{
	case CItem::ItemCode::kNone:

		break;
	case CItem::ItemCode::kCrub:
		item = new CItem(CItem::ItemCode::kCrub);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/crub/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kAxe:
		item = new CItem(CItem::ItemCode::kAxe);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/axe/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kPickAxe:
		item = new CItem(CItem::ItemCode::kPickAxe);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/itme/pickaxe/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBambooSpear:
		item = new CItem(CItem::ItemCode::kBambooSpear);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/bamboo_spear/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kCanineSpear:
		item = new CItem(CItem::ItemCode::kCanineSpear);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/canine_spear/cuspid spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kTorch:
		item = new CItem(CItem::ItemCode::kTorch);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/torch/bamboo spear.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFishingRod:
		item = new CItem(CItem::ItemCode::kFishingRod);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fishing_rod/bamboo spear.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFig:
		item = new CItem(CItem::ItemCode::kFig);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fig/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRaspBerry:
		item = new CItem(CItem::ItemCode::kRaspBerry);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/raspberry/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kMeat:
		item = new CItem(CItem::ItemCode::kMeat);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/meat/meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRoastenMeat:
		item = new CItem(CItem::ItemCode::kRoastenMeat);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/roasten_meat/rost meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBearsGall:
		item = new CItem(CItem::ItemCode::kBearsGall);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/bears_gall/meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kApple:
		item = new CItem(CItem::ItemCode::kApple);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/apple/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kPersimmon:
		item = new CItem(CItem::ItemCode::kPersimmon);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/persimmon/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFish:
		item = new CItem(CItem::ItemCode::kFish);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fish/dead fish.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRoastenFish:
		item = new CItem(CItem::ItemCode::kRoastenFish);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/roasten_fish/baked fish.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBambooTrunk:
		item = new CItem(CItem::ItemCode::kBambooTrunk);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/bamboo_trunk/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kLogTrunk:
		item = new CItem(CItem::ItemCode::kLogTrunk);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/log_trunk/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBranch:
		item = new CItem(CItem::ItemCode::kBranch);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/branch/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kStone:
		item = new CItem(CItem::ItemCode::kStone);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/stone/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kOil:
		item = new CItem(CItem::ItemCode::kOil);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/oil/meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFigSeed:
		item = new CItem(CItem::ItemCode::kFigSeed);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fig_seed/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRaspSeed:
		item = new CItem(CItem::ItemCode::kRaspSeed);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/rasp_seed/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kStraw:
		item = new CItem(CItem::ItemCode::kStraw);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/straw/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kCanine:
		item = new CItem(CItem::ItemCode::kCanine);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/canine/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kVine:
		item = new CItem(CItem::ItemCode::kVine);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/vine/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFirePot:
		item = new CItem(CItem::ItemCode::kFirePot);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fire_pot/cooking stove.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRaft:
		item = new CItem(CItem::ItemCode::kRaft);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/raft/rock 1.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kTrap:
		item = new CItem(CItem::ItemCode::kTrap);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/trap/cooking stove.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kLeather:
		item = new CItem(CItem::ItemCode::kLeather);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/leather/leather.png");
		item->addSprite(sprite);
		break;
	}
	return item;
}

CItem *CFactory::makeIconItemByType(CItem::ItemCode eCode, CInventory *_inventory, const bool &_craft)
{
	CItem *item = nullptr;
	GH::CGHSprite *sprite = nullptr;

	switch (eCode)
	{
	case CItem::ItemCode::kNone:

		break;
	case CItem::ItemCode::kCrub:
		item = new CCraftedItem(CItem::ItemCode::kCrub);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/crub/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kAxe:
		item = new CCraftedItem(CItem::ItemCode::kAxe);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/axe/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kPickAxe:
		item = new CCraftedItem(CItem::ItemCode::kPickAxe);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/pickaxe/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBambooSpear:
		item = new CCraftedItem(CItem::ItemCode::kBambooSpear);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/bamboo_spear/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kCanineSpear:
		item = new CCraftedItem(CItem::ItemCode::kCanineSpear);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/canine_spear/cuspid spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kTorch:
		item = new CCraftedItem(CItem::ItemCode::kTorch);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/torch/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFishingRod:
		item = new CCraftedItem(CItem::ItemCode::kFishingRod);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fishingrod/bamboo spire.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFig:
		item = new CEnvironmentItem(CItem::ItemCode::kFig);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fig/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRaspBerry:
		item = new CEnvironmentItem(CItem::ItemCode::kRaspBerry);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/raspberry/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kMeat:
		item = new CEnvironmentItem(CItem::ItemCode::kMeat);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/meat/meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRoastenMeat:
		item = new CEnvironmentItem(CItem::ItemCode::kRoastenMeat);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/roasten_meat/rost meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBearsGall:
		item = new CEnvironmentItem(CItem::ItemCode::kBearsGall);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/bears_gall/meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kApple:
		item = new CEnvironmentItem(CItem::ItemCode::kApple);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/apple/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kPersimmon:
		item = new CEnvironmentItem(CItem::ItemCode::kPersimmon);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/persimmon/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFish:
		item = new CEnvironmentItem(CItem::ItemCode::kFish);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fish/dead fish.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRoastenFish:
		item = new CEnvironmentItem(CItem::ItemCode::kRoastenFish);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/roasten_fish/baked fish.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBambooTrunk:
		item = new CEnvironmentItem(CItem::ItemCode::kBambooTrunk);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/bamboo_trunk/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kLogTrunk:
		item = new CEnvironmentItem(CItem::ItemCode::kLogTrunk);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/log_trunk/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kBranch:
		item = new CEnvironmentItem(CItem::ItemCode::kBranch);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/branch/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kStone:
		item = new CEnvironmentItem(CItem::ItemCode::kStone);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/stone/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kOil:
		item = new CEnvironmentItem(CItem::ItemCode::kOil);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/oil/meat.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFigSeed:
		item = new CEnvironmentItem(CItem::ItemCode::kFigSeed);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fig_seed/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRaspSeed:
		item = new CEnvironmentItem(CItem::ItemCode::kRaspSeed);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/rasp_seed/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kStraw:
		item = new CEnvironmentItem(CItem::ItemCode::kStraw);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/straw/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kCanine:
		item = new CEnvironmentItem(CItem::ItemCode::kCanine);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/canine/stone.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kVine:
		item = new CEnvironmentItem(CItem::ItemCode::kVine);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/vine/twig.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kFirePot:
		item = new CCraftedItem(CItem::ItemCode::kFirePot);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/fire_pot/cooking stove.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kRaft:
		item = new CCraftedItem(CItem::ItemCode::kRaft);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/raft/rock 1.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kTrap:
		item = new CCraftedItem(CItem::ItemCode::kTrap);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/trap/cooking stove.png");
		item->addSprite(sprite);
		break;
	case CItem::ItemCode::kLeather:
		item = new CEnvironmentItem(CItem::ItemCode::kLeather);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("objects/item/leather/leather.png");
		item->addSprite(sprite);
		break;
	}
	if (item)
	{
		IconItem *eItem = dynamic_cast<IconItem*>(item);
		if (eItem)
			eItem->initButton(_craft, _inventory);
		item->setZOrder(5.0f);
		item->setScale(Vec2(72 / item->getContentSize().width, 72 / item->getContentSize().height));
	}
	
	return item;
}

GH::CGHAnimation *CFactory::makePlayerAniByEquipAndState(CItem::ItemCode _equip, const int &_state)
{
	GH::CGHAnimation *ani = new GH::CGHAnimation;
	switch (_equip)
	{
	case CItem::ItemCode::kNone:
		switch (_state)
		{
		case 1:
			ani->Init("objects/player/normal/stand/player_normal_stand", "player_normal_stand", ".png", 6, 1);
			break;
		case 2:
			ani->Init("objects/player/normal/left_walk/player_normal_left_walk", "player_normal_left_walk", ".png", 8, 1);
			break;
		case 3:
			ani->Init("objects/player/normal/right_walk/player_normal_right_walk", "player_normal_right_walk", ".png", 8, 1);
			break;
		case 4:
			ani->Init("objects/player/normal/back_walk/player_normal_back_walk", "player_normal_back_walk", ".png", 10, 1);
			break;
		case 5:
			ani->Init("objects/player/normal/front_walk/player_normal_front_walk", "player_normal_front_walk", ".png", 10, 1);
			break;
		case 6:
			ani->Init("objects/player/normal/left_attack/player_normal_left_attack", "player_normal_left_attack", ".png", 5, 1);
			ani->setEffect(true);
			break;
		case 7:
			ani->Init("objects/player/normal/right_attack/player_normal_right_attack", "player_normal_right_attack", ".png", 5, 1);
			ani->setEffect(true);
			break;
		}
		break;
	case CItem::ItemCode::kCrub:
		switch (_state)
		{
		case 1:
			ani->Init("objects/player/crub/stand/crub_stand", "crub_stand", ".png", 6, 1);
			break;
		case 2:
			ani->Init("objects/player/curb/left/crub_left", "crub_left", ".png", 8, 1);
			break;
		case 3:
			ani->Init("objects/player/crub/right/crub_right", "crub_right", ".png", 8, 1);
			break;
		case 4:
			ani->Init("objects/player/crub/back_walk/crub_back", "crub_back", ".png", 6, 1);
			break;
		case 5:
			ani->Init("objects/player/crub/front_walk/crub_front", "crub_front", ".png", 4, 1);
			break;
		}
		break;
	case CItem::ItemCode::kAxe:
		switch (_state)
		{
		case 1:
			ani->Init("objects/player/axe/stand/player_axe_stand", "player_axe_stand", ".png", 6, 1);
			break;
		case 2:
			ani->Init("objects/player/axe/left_walk/player_axe_left_walk", "player_axe_left_walk", ".png", 8, 1);
			break;
		case 3:
			ani->Init("objects/player/axe/right_walk/player_axe_right_walk", "player_axe_right_walk", ".png", 8, 1);
			break;
		case 4:
			ani->Init("objects/player/axe/back_walk/player_axe_back_walk", "player_axe_back_walk", ".png", 10, 1);
			break;
		case 5:
			ani->Init("objects/player/axe/front_walk/player_axe_front_walk", "player_axe_front_walk", ".png", 10, 1);
			break;
		case 6:
			ani->Init("objects/player/axe/left_attack/player_axe_left_attack", "player_axe_left_attack", ".png", 4, 1);
			ani->setEffect(true);
			break;
		case 7:
			ani->Init("objects/player/axe/right_attack/player_axe_right_attack", "player_axe_right_attack", ".png", 4, 1);
			ani->setEffect(true);
			break;
		}
		break;
	case CItem::ItemCode::kPickAxe:
		switch (_state)
		{
		case 1:
			ani->Init("objects/player/pickaxe/stand/player_pickaxe_stand", "player_pickaxe_stand", ".png", 6, 1);
			break;
		case 2:
			ani->Init("objects/player/pickaxe/left_walk/player_pickaxe_left_walk", "player_pickaxe_left_walk", ".png", 8, 1);
			break;
		case 3:
			ani->Init("objects/player/pickaxe/right_walk/player_pickaxe_right_walk", "player_pickaxe_right_walk", ".png", 8, 1);
			break;
		case 4:
			ani->Init("objects/player/pickaxe/back_walk/player_pickaxe_back_walk", "player_pickaxe_back_walk", ".png", 10, 1);
			break;
		case 5:
			ani->Init("objects/player/pickaxe/front_walk/player_pickaxe_front_walk", "player_pickaxe_front_walk", ".png", 10, 1);
			break;
		case 6:
			ani->Init("objects/player/pickaxe/left_attack/player_pickaxe_left_attack", "player_pickaxe_left_attack", ".png", 4, 1);
			ani->setEffect(true);
			break;
		case 7:
			ani->Init("objects/player/pickaxe/right_attack/player_pickaxe_right_attack", "player_pickaxe_right_attack", ".png", 4, 1);
			ani->setEffect(true);
			break;
		}
		break;
	}
	return ani;
}

GH::CGHAnimation *CFactory::makeNPCAniByTypeAndState(CNpc::NPCType _type, const int &_state)
{
	GH::CGHAnimation *ani = new GH::CGHAnimation;
	switch (_type)
	{
	case CNpc::NPCType::kBear:
		switch (_state)
		{
			case 1:
				ani->Init("objects/animal/bear/left_stand/bear_left_stand", "bear_left_stand", ".png", 7, 1);
				break;
			case 2:
				ani->Init("objects/animal/bear/right_stand/bear_right_stand", "bear_right_stand", ".png", 7, 1);
				break;
			case 3:
				ani->Init("objects/animal/bear/left_walk/bear_left", "bear_left", ".png", 4, 1);
				break;
			case 4:
				ani->Init("objects/animal/bear/right_walk/bear_right", "bear_right", ".png", 4, 1);
				break;
			case 5:
				delete ani;
				return nullptr;
				break;
			case 6:
				delete ani;
				return nullptr;
				break;
			case 7:
				ani->Init("objects/animal/bear/left_attack/bear_left_attack", "bear_left_attack", ".png", 7, 1);
				ani->setEffect(true);
				break;
			case 8:
				ani->Init("objects/animal/bear/right_attack/bear_right_attack", "bear_right_attack", ".png", 7, 1);
				ani->setEffect(true);
				break;
			case -1:
				ani->Init("objects/animal/bear/left_dead/bear_left_dead", "bear_left_dead", ".png", 4, 1);
				ani->setEffect(true);
				ani->setAniTime(0.2f);
				break;
			case -2:
				ani->Init("objects/animal/bear/right_dead/bear_right_dead", "bear_left_dead", ".png", 4, 1);
				ani->setEffect(true);
				ani->setAniTime(0.2f);
				break;
		}
		break;
	case CNpc::NPCType::kDeer:
		switch (_state)
		{
		case 1:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/dear/left_stand/dear_left_stand", "dear_left_stand", ".png", 8, 1);
			else
				ani->Init("objects/animal/dear/left_sleep/dear_left_sleep", "dear_left_sleep", ".png", 5, 1);
			break;
		case 2:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/dear/right_stand/dear_right_stand", "dear_right_stand", ".png", 8, 1);
			else
				ani->Init("objects/animal/dear/right_sleep/dear_right_sleep", "dear_right_sleep", ".png", 5, 1);
			break;
		case 3:
			ani->Init("objects/animal/dear/left_walk/dear_left_walk", "dear_left_walk", ".png", 9, 1);
			break;
		case 4:
			ani->Init("objects/animal/dear/right_walk/dear_right_walk", "dear_right_walk", ".png", 9, 1);
			break;
		case 5:
			delete ani;
			return nullptr;
			break;
		case 6:
			delete ani;
			return nullptr;
			break;
		case 7:
			ani->Init("objects/animal/dear/left_hit/dear_left_hit", "dear_left_hit", ".png", 3, 1);
			ani->setEffect(true);
			break;
		case 8:
			ani->Init("objects/animal/dear/right_hit/dear_right_hit", "dear_right_hit", ".png", 3, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/animal/dear/left_death/dear_left_death", "dear_left_death", ".png", 6, 1);
			ani->setEffect(true);
			ani->setAniTime(0.2f);
			break;
		case -2:
			ani->Init("objects/animal/dear/right_death/dear_right_death", "dear_right_death", ".png", 6, 1);
			ani->setEffect(true);
			ani->setAniTime(0.2f);
			break;
		}
		break;
	case CNpc::NPCType::kPig:
		switch (_state)
		{
		case 1:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/pig/day_left_stand/pig_day_left_stand", "pig_day_left_stand", ".png", 8, 1);
			else
				ani->Init("objects/animal/pig/night_left_stand/pig_night_left_stand", "pig_night_left_stand", ".png", 6, 1);
			break;
		case 2:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/pig/day_right_stand/pig_day_right_stand", "pig_day_right_stand", ".png", 8, 1);
			else
				ani->Init("objects/animal/pig/night_right_stand/pig_night_right_stand", "pig_night_right_stand", ".png", 6, 1);
			break;
		case 3:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/pig/day_left_walk/pig_day_left_walk", "pig_day_left_walk", ".png", 8, 1);
			else
				ani->Init("objects/animal/pig/night_left_walk/pig_night_left_walk", "pig_night_left_walk", ".png", 8, 1);
			break;
		case 4:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/pig/day_right_walk/pig_day_right_walk", "pig_day_right_walk", ".png", 8, 1);
			else
				ani->Init("objects/animal/pig/night_right_walk/pig_night_right_walk", "pig_night_right_walk", ".png", 8, 1);
			break;
		case 5:
			delete ani;
			return nullptr;
		case 6:
			delete ani;
			return nullptr;
		case 7:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/pig/day_left_attack/pig_day_left_attack", "pig_day_left_attack", ".png", 6, 1);
			else
				ani->Init("objects/animal/pig/night_left_attack/pig_night_left_attack", "pig_night_left_attack", ".png", 6, 1);
			ani->setEffect(true);
			break;
		case 8:
			if (SGameDirector::getInstance()->getTime().isDay())
				ani->Init("objects/animal/pig/day_right_attack/pig_day_right_attack", "pig_day_right_attack", ".png", 6, 1);
			else
				ani->Init("objects/animal/pig/night_right_attack/pig_night_rihgt_attakck", "pig_night_rihgt_attakck", ".png", 6, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/animal/pig/day_left_death/pig_day_left_death", "pig_day_left_death", ".png", 4, 1);
			ani->setEffect(true);
			ani->setAniTime(0.2f);
			break;
		case -2:
			ani->Init("objects/animal/pig/day_right_death/pig_day_right_death", "pig_day_right_death", ".png", 4, 1);
			ani->setEffect(true);
			ani->setAniTime(0.2f);
			break;
		}
		break;
	}
	return ani;
}

GH::CGHAnimation *CFactory::makePlantAniByTypeAndState(CPlant::PlantType _type, CPlant::PlantGrowth _growth, const int &_state)
{
	GH::CGHAnimation *ani= new GH::CGHAnimation;
	switch (_type)
	{
	case CPlant::PlantType::kBamboo:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/bamboo/normal/bamboo_normal", "bamboo_normal", ".png", 16, 1);
			break;
		case 2:
			ani->Init("objects/plant/bamboo/hit/bamboo_hit", "bamboo_hit", ".png", 4, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/bamboo/death/bamboo_death", "bamboo_death", ".png", 5, 1);
			ani->setEffect(true);
			break;
		}

		break;
	case CPlant::PlantType::kBigTree:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/big_tree/normal/big_tree_normal", "big_tree_normal", ".png", 16, 1);
			break;
		case 2:
			ani->Init("objects/plant/big_tree/hit/big_tree_hit", "big_tree_hit", ".png", 4, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/big_tree/death/big_tree_death", "big_tree_death", ".png", 6, 1);
			ani->setEffect(true);
			break;
		}

		break;
	case CPlant::PlantType::kSmallTree:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/small_tree/normal/small tree_normal", "small tree_normal", ".png", 1, 1);
			break;
		case 2:
			ani->Init("objects/plant/small_tree/hit/small tree_hit", "small tree_hit", ".png", 1, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/small_tree/death/small tree_death", "small tree_death", ".png", 1, 1);
			ani->setEffect(true);
			break;
		}

		break;
	case CPlant::PlantType::kRaspBerry:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/raspberry/normal/rasp_normal", "rasp_normal", ".png", 12, 1);
			break;
		case 2:
			ani->Init("objects/plant/raspberry/hit/rasp_hit", "rasp_hit", ".png", 1, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/raspberry/dead/rasp_dead", "rasp_dead", ".png", 5, 1);
			ani->setEffect(true);
			break;
		}

		break;
	/*case CPlant::PlantType::kFig:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/fig/normal/fig_normal", "fig_normal", ".png", 12, 1);
			break;
		case 2:
			ani->Init("objects/plant/fig/hit/fig_hit", "fig_hit", ".png", 1, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/fig/dead/fig_dead", "fig_dead", ".png", 5, 1);
			ani->setEffect(true);
			break;
		}

		break;*/
	case CPlant::PlantType::kRock:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/rock/normal/rock_normal", "rock_normal", ".png", 1, 1);
			break;
		case 2:
			ani->Init("objects/plant/rock/hit/rock_hit", "rock_hit", ".png", 1, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/rock/death/rock_death", "rock_death", ".png", 1, 1);
			ani->setEffect(true);
			break;
		}

		break;
	case CPlant::PlantType::kTree:
		switch (_state)
		{
		case 1:
			ani->Init("objects/plant/tree/normal/tree_normal", "tree_normal", ".png", 12, 1);
			break;
		case 2:
			ani->Init("objects/plant/tree/hit/tree_hit", "tree_hit", ".png", 4, 1);
			ani->setEffect(true);
			break;
		case -1:
			ani->Init("objects/plant/tree/death/tree_death", "tree_death", ".png", 6, 1);
			ani->setEffect(true);
			break;
		}

		break;
	default:
		CC_SAFE_DELETE(ani);
		break;
	}
	return ani;
}

GH::CGHSprite *CFactory::makeItemExplainByType(CItem::ItemCode _code, const bool &_craft)
{
	GH::CGHSprite *sprite = nullptr;
	switch (_code)
	{
	case CItem::ItemCode::kNone:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/None/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/None/explain.png");
		break;
	case CItem::ItemCode::kCrub:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/Crub/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/Crub/explain.png");
		break;
	case CItem::ItemCode::kAxe:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/Axe/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/Axe/explain.png");
		break;
	case CItem::ItemCode::kPickAxe:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/PickAxe/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/PickAxe/explain.png");
		break;
	case CItem::ItemCode::kBambooSpear:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/BambooSpear/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/BambooSpear/explain.png");
		break;
	case CItem::ItemCode::kCanineSpear:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/CanineSpear/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/CanineSpear/explain.png");
		break;
	case CItem::ItemCode::kTorch:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/PickAxe/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/PickAxe/explain.png");
		break;
	case CItem::ItemCode::kFishingRod:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/FishingRod/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/FishingRod/explain.png");
		break;
	case CItem::ItemCode::kFig:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Fig/explain.png");
		break;
	case CItem::ItemCode::kRaspBerry:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/RaspBerry/explain.png");
		break;
	case CItem::ItemCode::kMeat:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Meat/explain.png");
		break;
	case CItem::ItemCode::kRoastenMeat:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/RoastenMeat/explain.png");
		break;
	case CItem::ItemCode::kBearsGall:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/BearsGall/explain.png");
		break;
	case CItem::ItemCode::kApple:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Apple/explain.png");
		break;
	case CItem::ItemCode::kPersimmon:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Persimmon/explain.png");
		break;
	case CItem::ItemCode::kFish:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Fish/explain.png");
		break;
	case CItem::ItemCode::kRoastenFish:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/RoastenFish/explain.png");
		break;
	case CItem::ItemCode::kBambooTrunk:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/BambooTrunk/explain.png");
		break;
	case CItem::ItemCode::kLogTrunk:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/LogTrunk/explain.png");
		break;
	case CItem::ItemCode::kBranch:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Branch/explain.png");
		break;
	case CItem::ItemCode::kStone:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Stone/explain.png");
		break;
	case CItem::ItemCode::kOil:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Oil/explain.png");
		break;
	case CItem::ItemCode::kFigSeed:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/FigSeed/explain.png");
		break;
	case CItem::ItemCode::kRaspSeed:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/RaspSeed/explain.png");
		break;
	case CItem::ItemCode::kStraw:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Straw/explain.png");
		break;
	case CItem::ItemCode::kCanine:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Canine/explain.png");
		break;
	case CItem::ItemCode::kVine:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Vine/explain.png");
		break;
	case CItem::ItemCode::kFirePot:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/FirePot/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/FirePot/explain.png");
		break;
	case CItem::ItemCode::kRaft:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/Raft/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/Raft/explain.png");
		break;
	case CItem::ItemCode::kTrap:
		sprite = new GH::CGHSprite;
		if (_craft)
			sprite->initWithFile("ui/popup/inventory_popup/items/Trap/craft.png");
		else
			sprite->initWithFile("ui/popup/inventory_popup/items/Trap/explain.png");
		break;
	case CItem::ItemCode::kLeather:
		sprite = new GH::CGHSprite;
		sprite->initWithFile("ui/popup/inventory_popup/items/Leather/explain.png");
		break;
	}
	return sprite;
}

CPlant *CFactory::makePlantByType(CPlant::PlantType _type, CPlant::PlantGrowth _growth)
{
	CPlant *plant = nullptr;
	GH::CGHAnimation *ani = nullptr;
	CTimer time = SGameDirector::getInstance()->getTime();
	switch (_type)
	{
	case CPlant::PlantType::kBamboo:
		plant = new CPlant(CPlant::PlantType::kBamboo, _growth, time, 60);
		break;
	case CPlant::PlantType::kBigTree:
		plant = new CPlant(CPlant::PlantType::kBigTree, _growth, time, 160);
		break;
	case CPlant::PlantType::kTree:
		plant = new CPlant(CPlant::PlantType::kTree, _growth, time, 160);
		break;
	case CPlant::PlantType::kSmallTree:
		plant = new CPlant(CPlant::PlantType::kSmallTree, _growth, time, 5);
		break;
	/*case CPlant::PlantType::kFig:
		plant = new CPlant(CPlant::PlantType::kFig, _growth, time, 5);
		break;*/
	case CPlant::PlantType::kRaspBerry:
		plant = new CPlant(CPlant::PlantType::kRaspBerry, _growth, time, 5);
		break;
	case CPlant::PlantType::kRock:
		plant = new CPlant(CPlant::PlantType::kRock, _growth, time, 140);
	}
	if (plant)
	{
		plant->Init();
		plant->setAnchorPoint(Vec2(0.5f, 0.0f));
	}
	return plant;
}

Animal *CFactory::makeAnimalByType(CNpc::NPCType _type)
{
	Animal *animal = nullptr;

	switch (_type)
	{
	case CNpc::NPCType::kBear:
		animal = new AttackAnimal(CNpc::NPCType::kBear, 150, 5, 10, 17);
		break;
	case CNpc::NPCType::kDeer:
		animal = new NonAttackAnimal(CNpc::NPCType::kDeer, 6, 150, 10);
		break;
	case CNpc::NPCType::kPig:
		animal = new AttackAnimal(CNpc::NPCType::kPig, 130, 5, 10, 13);
		break;
	}
	animal->Init();
	animal->setAnchorPoint(Vec2(0.5f, 0.0f));
	return animal;
}

CDiamondTile *CFactory::makeDTileByType(CDiamondTile::TileType _type, const Vec2 &_pos, const Size &_size)
{
	CDiamondTile *tile = nullptr;
	switch (_type)
	{
		
	}
	return tile;
}

CRectTile *CFactory::makeRTileByType(CRectTile::TileType _type, const Vec2 &_pos, const Size &_size)
{
	CRectTile *tile = nullptr;
	GH::CGHSprite *sprite;

	switch (_type)
	{
	case CTile::TileType::kGrass:
		tile = new CRectTile(_size, _pos, _type);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("tile/grass.png");
		tile->addSprite(sprite);

		break;
	case CTile::TileType::kSand:
		tile = new CRectTile(_size, _pos, _type);
		sprite = new GH::CGHSprite;
		sprite->initWithFile("tile/sand.png");
		tile->addSprite(sprite);

		break;
	}

	return tile;
}

void CFactory::setScaleTo(const Size &_size, Fan::CUnit *_unit)
{
	Size size = _unit->getContentSize();

	_unit->setScale(Vec2(_size.width / size.width, _size.height / size.height));
}

void CFactory::setScaleTo(const Size &_size, Node *_node)
{
	Size size = _node->getContentSize();

	_node->setScaleX(_size.width / size.width);
	_node->setScaleY(_size.height / size.height);
}