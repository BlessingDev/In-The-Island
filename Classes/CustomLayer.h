#pragma once

class CustomLayer : public Layer
{
public:
	~CustomLayer();

	void onKeyPressed(EventKeyboard::KeyCode);

	void onKeyReleased(EventKeyboard::KeyCode);

	bool onTouchBegan(Touch*, Event*);

	void onTouchCancelled(Touch*, Event*);

	void onTouchEnded(Touch*, Event*);

	void onTouchMoved(Touch*, Event*);
};