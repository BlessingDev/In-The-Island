#pragma once

class CUIPausePopup : public Fan::CUIPopup
{
private:
	GH::CGHSprite	*mSprite;

	Fan::CUIButton	*mContinue;
	Fan::CUIButton	*mSound;
	Fan::CUIButton	*mExit;
private:
	void Init();

	void removePopup();
public:
	CUIPausePopup();

	virtual ~CUIPausePopup();

	Fan::CRect getRect() const;

	void createPopup();

	void Update(const float&);
};