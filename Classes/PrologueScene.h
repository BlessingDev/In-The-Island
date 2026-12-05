#pragma once

class PrologueScene : public CustomLayer
{
private:
	int				mCurCut;
	float			mChkTime;

	bool			mPrologue;

	GH::CGHSprite	*mSprite;
	CFreeObject		*mCut1;
	CFreeObject		*mCut2;
	CFreeObject		*mCut3;
	CFreeObject		*mCut4;
	CFreeObject		*mCut5;
	CFreeObject		*mCut6;

	Fan::CUIButton	*mSkip;
private:
	void setPrologue(const bool &);
public:
	static Scene *createScene(const bool &_prologue = true);

	PrologueScene();

	~PrologueScene();

	bool init();

	void Update(float);

	void showNextCut();

	CREATE_FUNC(PrologueScene);
};