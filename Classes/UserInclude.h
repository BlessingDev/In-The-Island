#pragma once

#include "cocos2d.h"
#include <vector>
#include <map>
//#include <hash_map>
#include <cmath>
#include <algorithm>
#include <stdlib.h>
#include <time.h>
#include <random>
#include <fstream>


USING_NS_CC;
using namespace std;

//lib
#include "CGHSprite.h"
#include "cGHAnimation.h"
#include "CTransform.h"
#include "CRect.h"
#include "Circle.h"
#include "CGameObject.h"
#include "CUnit.h"

#include "Action.h"
#include "FiniteTimeAction.h"
#include "OpacityAction.h"
#include "MoveAction.h"
#include "ShakeAction.h"

#include "AppDelegate.h"

//data
#include "CCraftInfo.h"
#include "CLinearFunction.h"
#include "CInventory.h"
#include "CPathFindingMachine.h"
#include "FiniteStateMachine.h"
#include "CMath.h"
#include "CTime.h"
#include "Shadow.h"

//interface
#include "IState.h"
#include "ErrorLogger.h"

//ui
#include "CUI.h"
#include "CUIButton.h"
#include "CUIPopup.h"
#include "CUIIntCounting.h"
#include "CUISlot.h"
#include "CUIBar.h"
#include "CUIInventoryPopup.h"
#include "CUIPausePopup.h"
#include "CUIFirepotPopup.h"

//unit
#include "CUnit.h"
#include "CFreeObject.h"

#include "CPathFindingObject.h"

#include "CPlayer.h"

#include "CNpc.h"
#include "Animal.h"
#include "AttackAnimal.h"
#include "NonAttackAnimal.h"

#include "CTile.h"
#include "CRectTile.h"
#include "CDiamondTile.h"

#include "CPlant.h"

#include "CItem.h"
#include "IconItem.h"
#include "CCraftedItem.h"
#include "CEnvironmentItem.h"

//system
#include "CFactory.h"
#include "AfterTreatmentDirector.h"
#include "ActionDirector.h"
#include "SInputDirector.h"
#include "SUIDirector.h"
#include "STileDirector.h"
#include "PlantCollector.h"
#include "AnimalSpawner.h"
#include "SMapDirector.h"
#include "InterActionDirector.h"
#include "CraftingDirector.h"
#include "DiamondMapDrawer.h"
#include "RectTileDrawer.h"
#include "ItemDirector.h"
#include "GameSoundDirector.h"
#include "SGameDirector.h"
#include "SFileDirector.h"


//scene
#include "HelloWorldScene.h"
#include "CustomLayer.h"
#include "UILayer.h"
#include "TestScene.h"
#include "LogoScene.h"
#include "CStart.h"
#include "Cinfo.h"
#include "PrologueScene.h"


#ifdef _DEBUG
//#include "vld.h"

#endif