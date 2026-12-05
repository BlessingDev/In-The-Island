#pragma once

#include "CustomLayer.h"

class LogoScene : public CustomLayer
{
public:
	static Scene *createScene();

	bool init();

	void changeScene(float);

	CREATE_FUNC(LogoScene);
};