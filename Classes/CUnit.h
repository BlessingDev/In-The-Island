#pragma once

namespace Fan
{
	class CUnit : public CGameObject
	{
	private:
		void setParent(CUnit*);
	private:
		Node							*mNode;			//!<이 객체가 속한 Layer
		CUnit							*m_pUParent;	//!<Fan 유닛 부모
		std::vector<GH::CGHAnimation*>	mAnimationComponents;
		std::vector<GH::CGHSprite*>		mSpriteComponents;
		std::vector<CUnit*>				mChildrenComponents;
		Node*							mControlNode;
		std::deque<Vec2>				mBefPos;
		bool							m_bStop;		//!<멈춰 있는가
	protected:
		void addSprite(GH::CGHSprite*);

		void addAnimation(GH::CGHAnimation*);

		void UpdateBefPos();

		Vec2 peekBefPos();
	public:
		CUnit(ObjectType eType) 
			: CGameObject(eType), mNode(nullptr), m_bStop(false), m_pUParent(nullptr), mControlNode(nullptr)
		{
		}

		virtual ~CUnit()
		{
			for (auto iter = mAnimationComponents.begin(); iter != mAnimationComponents.end(); iter++)
			{
				delete (*iter);
			}
			for (auto iter = mSpriteComponents.begin(); iter != mSpriteComponents.end(); iter++)
			{
				(*iter)->removeFromParent();
				delete (*iter);
			}
			for (auto iter = mChildrenComponents.begin(); iter != mChildrenComponents.end(); iter++)
			{
				delete (*iter);
			}
		}

		virtual void Init() = 0;

		void rollbackToBefPos();

		void InitWithSprite(GH::CGHSprite* __sprite);

		void initWithAni(GH::CGHAnimation* __ani);

		/*
		@brief 이 객체의 textureRect를 설정한다. 실 길이가 아닌 비율로
		*/
		void setTextureRect(Rect &__rect);

		/*
		@brief 이 객체의 원을 반환받음
		@return 서브객체가 정의한 원을 반환
		@return 오버라이딩이 없으면 단위원 반환
		*/
		virtual Circle getCircle() const;

		virtual void Update(const float&);

		virtual void addControlNode(Node*);

		virtual CRect getRect() const = 0;

		void UpdateTransForm(const float&);

		/*
		@brief 이 객체의 크기를 알기 위함
		@return 크기를 Size로 반환
		*/
		Size getContentSize() const;

		/*
		@brief 애니메이션 구성요소를 삭제하기 위함
		@param 삭제할 애니메이션의 포인터를 인자로 전달
		@return 존재&삭제 시에 true 반환 아니면 false 반환
		*/
		bool deleteAnimation(GH::CGHAnimation*);

		/*
		@breif 스프라이트 구성요소를 삭제하기 위함
		@param 삭제할 스프라이트의 포인터를 인자로 전달
		@return 존재&삭제 시에 true 반환 아니면 false 반환
		*/
		bool deleteSprite(GH::CGHSprite*);

		/*
		@brief 이 객체에 속하는 모든 스프라이트를 addChild함
		@param 스프라이트 요소들을 addChild할 부모객체를 전달
		*/
		virtual void addChild(Node*);

		void addChild(CUnit*);

		/*
		@brief 이 객체에 속하는 모든 스프라이트를 부모로부터 해제하기 위함
		*/
		virtual void removeFromParent();

		/*
		@brief 부모를 얻기 위함
		@return 부모 노드를 반환
		*/
		CUnit *getParent() const;

		Node *getNode() const;

		virtual void changeAnimation(GH::CGHAnimation **_dest, GH::CGHAnimation *_ani);

		/*
		@brief 멤버변수 Stop에 접근하기 위함
		@param 대입할 값을 인자로 전달
		*/
		void setStop(bool);

		/*
		@brief 멤버변수 Stop에 접근하기 위함
		@return Stop을 반환
		*/
		bool isStop() const;
	};
}