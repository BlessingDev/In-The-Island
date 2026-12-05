#pragma once

class CUIFirepotPopup : public Fan::CUIPopup
{
private:
	GH::CGHSprite	*mSprite;

	Fan::CUIButton	*mInteract;
	Fan::CUIButton	*mSave;
	Fan::CUIButton	*mExit;
private:
	void Init();
public:
	CUIFirepotPopup();

	~CUIFirepotPopup();

	Fan::CRect getRect() const;

	void Update(const float&);

	void createPopup();

	void removePopup();
};