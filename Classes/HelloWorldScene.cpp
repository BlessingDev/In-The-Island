#include "stdafx.h"

Scene* HelloWorld::createScene()
{
    //!< 씬을 Auto Release 가능하도록 Create 메소드로 만듬
	//!< 씬을 Retain 메소드와 Auto Release 메소드에 등록
    auto scene = Scene::create();
    
    //!< 씬에 Layer를 생성해서 등록시킴
    auto layer = HelloWorld::create();

    //!< 현재 씬 리스트에 등록
    scene->addChild(layer);

    //!< 이 씬에 대한 정보를 반환
    return scene;
}

/**
 @brief : 초기화 하는 구문
 @param : 없음
*/
bool HelloWorld::init()
{

	//!< 최상위 레이어에서 초기화를 시행하고 초기화가 정상적으로 되었는지 확인
	//!< 만약 false 를 하게 되면 정상적이지 않은걸로 판단하고 이하의 구문 실행 안함
	if ( !Layer::init() )
		return false;
	m_fSavedTime = 0.f;


    //!< Sprite 생성 (이미지 생성)
	//!< 이미지의 기본 경로는 Resources/ 
	auto sprite = new GH::CGHSprite;
	sprite->initWithFile("logo/school_logo.png");
 //   //!< 이미지의 위치 생성
	sprite->setPosition(Vec2(D_DESIGN_WIDTH / 2, D_DESIGN_HEIGHT / 2));
	sprite->autorelease();
 //   //!< 이미지를 이 씬에 등록
    this->addChild(sprite, 0);


	schedule(schedule_selector(HelloWorld::Update) , 0.0f);

    return true;
}

void HelloWorld::Update(float dt)
{
	//m_pAni->AnimationUpdate(dt);
	//m_pAni2->AnimationUpdate(dt);

	static bool isOnce = false;

	m_fSavedTime += dt;
	if (m_fSavedTime >= 2.f && isOnce == false)
	{
		isOnce = true;
		this->doPushScene(this);
	}

}

void HelloWorld::doPushScene(Object* pSender)
{
	//넘어가는구분
		auto pScene = CStart::createScene();
		pScene = TransitionFade::create(1.5f, pScene);

		Director::getInstance()->replaceScene(pScene);
}


 /*@brief : 메뉴 누르면 만들어지는 버튼 함수 생성*/

void HelloWorld::menuCloseCallback(Ref* pSender)
{
	//!< 만약 플랫폼이 윈도우 관련 일경우 (pc 제외)
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WP8) || (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT)
	//!< 메시지 박스 출력 하고 반환
	MessageBox("You pressed the close button. Windows Store Apps do not implement a close button.","Alert");
    return;
#endif

	//!< 시퀸스 종료
    Director::getInstance()->end();

	//!< ios 일 경우
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	//!< 종료
    exit(0);
#endif
}
