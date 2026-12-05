#pragma once

#include "cocos2d.h"
using namespace cocos2d;

class UILayer : public CustomLayer
{
public:
	bool init();

	void Update(float);

	CREATE_FUNC(UILayer);
};