#pragma once

#include "CustomLayer.h"
#include "CPlayer.h"

class TestScene : public CustomLayer
{
public:
	bool init();

	static Scene *createScene();

	void Update(float);

	CREATE_FUNC(TestScene);
};