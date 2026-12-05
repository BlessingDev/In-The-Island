#include "stdafx.h"

PrologueScene::PrologueScene()
	: mSprite(nullptr), mCut1(nullptr), mCut2(nullptr), mCut3(nullptr), mCut4(nullptr), mCut5(nullptr), mCut6(nullptr), mSkip(nullptr), mCurCut(0), mChkTime(0.0f)
{

}

PrologueScene::~PrologueScene()
{
	mSprite->removeFromParentAndCleanup(true);
	delete mSprite;

	delete mCut1;
	delete mCut2;
	delete mCut3;
	delete mCut4;
	delete mCut5;
	delete mCut6;
}

void PrologueScene::setPrologue(const bool &_pro)
{
	mPrologue = _pro;
}

Scene *PrologueScene::createScene(const bool &_prologue)
{
	Scene *scene = Scene::create();

	auto layer = PrologueScene::create();

	layer->setPrologue(_prologue);

	scene->addChild(layer);

	return scene;
}

bool PrologueScene::init()
{
	if (!Layer::init())
	{
		return false;
	}

	mSprite = new GH::CGHSprite;
	mSprite->initWithFile("ui/prologue/background.png");
	mSprite->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	mSprite->setZOrder(-1.0f);
	this->addChild(mSprite);

	GH::CGHSprite *sprite = nullptr;

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/prologue/cut1.png");

	mCut1 = new CFreeObject(ObjectType::UI);
	mCut1->addSprite(sprite);
	mCut1->setPosition(Vec2(220, 530));
	mCut1->addChild(this);

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/prologue/cut2.png");

	mCut2 = new CFreeObject(ObjectType::UI);
	mCut2->addSprite(sprite);
	mCut2->setPosition(Vec2(640, 530));
	mCut2->setOpacity(0);
	mCut2->addChild(this);

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/prologue/cut3.png");

	mCut3 = new CFreeObject(ObjectType::UI);
	mCut3->addSprite(sprite);
	mCut3->setPosition(Vec2(1060, 530));
	mCut3->setOpacity(0);
	mCut3->addChild(this);

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/prologue/cut4.png");

	mCut4 = new CFreeObject(ObjectType::UI);
	mCut4->addSprite(sprite);
	mCut4->setPosition(Vec2(220, 175));
	mCut4->setOpacity(0);
	mCut4->addChild(this);

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/prologue/cut5.png");

	mCut5 = new CFreeObject(ObjectType::UI);
	mCut5->addSprite(sprite);
	mCut5->setPosition(Vec2(640, 180));
	mCut5->setOpacity(0);
	mCut5->addChild(this);

	sprite = new GH::CGHSprite;
	sprite->initWithFile("ui/prologue/cut6.png");

	mCut6 = new CFreeObject(ObjectType::UI);
	mCut6->addSprite(sprite);
	mCut6->setPosition(Vec2(1060, 175));
	mCut6->setOpacity(0);
	mCut6->addChild(this);

	auto listener = EventListenerTouchOneByOne::create();
	listener->onTouchBegan = CC_CALLBACK_2(CustomLayer::onTouchBegan, this);
	listener->onTouchCancelled = CC_CALLBACK_2(CustomLayer::onTouchCancelled, this);
	listener->onTouchEnded = CC_CALLBACK_2(CustomLayer::onTouchEnded, this);
	listener->onTouchMoved = CC_CALLBACK_2(CustomLayer::onTouchMoved, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

	schedule(schedule_selector(PrologueScene::Update));

	return true;
}

void PrologueScene::Update(float dt)
{
	mChkTime += dt;
	if (SInputDirector::getInstance()->isTouching())
		if (mChkTime >= 0.5f)
			showNextCut();

	ActionDirector::getInstance()->Update(dt);
	mCut1->Update(dt);
	mCut2->Update(dt);
	mCut3->Update(dt);
	mCut4->Update(dt);
	mCut5->Update(dt);
	mCut6->Update(dt);
}

void PrologueScene::showNextCut()
{
	Fan::Action *act = nullptr;
	switch (mCurCut)
	{
	case 0:
		act = new Fan::OpacityAction(mCut2, 0.5f, 255.0f);
		ActionDirector::getInstance()->addAction(act);
		break;
	case 1:
		act = new Fan::OpacityAction(mCut3, 0.5f, 255.0f);
		ActionDirector::getInstance()->addAction(act);
		break;
	case 2:
		act = new Fan::OpacityAction(mCut4, 0.5f, 255.0f);
		ActionDirector::getInstance()->addAction(act);
		break;
	case 3:
		act = new Fan::OpacityAction(mCut5, 0.5f, 255.0f);
		ActionDirector::getInstance()->addAction(act);
		break;
	case 4:
		act = new Fan::OpacityAction(mCut6, 0.5f, 255.0f);
		ActionDirector::getInstance()->addAction(act);
		break;
	case 5:
		Scene *scene = nullptr;
		if (mPrologue)
			scene = TestScene::createScene();
		else
			scene = Cinfo::createScene();
		Director::getInstance()->replaceScene(scene);
	}
	mChkTime = 0.0f;
	mCurCut++;
}