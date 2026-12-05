#pragma once

namespace Fan
{
	class CUISlot : public CUI
	{
	private:
		GH::CGHSprite					*m_pBG;			//!<배경스프라이트
		std::string						m_strFileName;	//!<파일 이름
		std::vector<CUnit*>				m_pObjects;		//!<보여줄 오브젝트
		std::vector<Label*>				m_pLabels;		//!<붙일 설명
		std::vector<CUI*>				m_pUIs;			//!<UI들이다 버튼 등이 주류
	public:
		/*
		@brief CUISlot 클래스의 생성자
		@param 배경으로 사용할 파일의 이름을 전달
		*/
		CUISlot(std::string str) : m_strFileName(str)
		{

		}

		~CUISlot()
		{
			Destroy();
		}

		/*
		@brief 단순한 초기화 함수 파일 이름에 따라 배경을 만들어줌
		*/
		void Init();

		/*
		@brief 단순한 update 함수
		@param update를 위한 delta 값 전달
		*/
		void Update(float);

		/*
		@brief 이 객체를 파괴할 때 사용하는 함수
		*/
		void Destroy();

		/*
		@brief 배경 스프라이트의 boundingbox에 접근
		@return 배경 스프라이트의 boundingbox를 반환
		*/
		CRect getRect() const;

		/*
		@brief Object들을 추가한다
		@param 추가할 Object을 전달
		*/
		void addObject(CUnit*);

		/*
		@brief Label들을 추가한다. 주로 설명용으로
		@param 추가할 Label을 전달
		*/
		void addLabel(Label*);

		/*
		@brief UI들을 추가한다.
		@param 추가할 UI를 전달
		*/
		void addUI(CUI*);
	};
}