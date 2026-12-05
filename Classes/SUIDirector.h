#pragma once

class SUIDirector
{
private:
	static SUIDirector		*m_pInstance;	//!<싱글톤 인스턴스
private:
	/*
	@brief private 생성자
	*/
	SUIDirector()
	{
		Init();
	}
private:
	std::vector<std::vector<Fan::CUI*>>	m_vUIs;	//!<UI들 (Layer 방식)
	std::vector<Fan::CUIPopup*>			m_vPopups;	//!<Popup들
	bool								m_bCancellReselved;
	bool								mClearReserved;
	Fan::CUI							*m_pRevervedUI;
public:
	static SUIDirector *getInstance();

	/*
	@brief 이 클래스의 초기화 함수
	*/
	void Init();

	/*
	@brief 이 클래스의 업데이트 함수 모든 소속 UI를 업데이트한다
	@param 업데이트에 필요한 delta 값을 인자로 전달
	*/
	void Update(float);

	/*
	@brief 하나의 논리적 UILayer를 생성
	*/
	void addLayer();

	/*
	@brief 가장 위의 논리적 UILayer를 제거
	@param 메모리 해제 여부를 bool로 전달
	*/
	void popLayerAndCleanup(bool);

	/*
	@brief 가장 위의 논리적 UILayer에 UI를 추가
	@param 추가할 UI의 포인터를 전달
	*/
	void addUIOnTopLayer(Fan::CUI*);

	/*
	@brief 팝업을 추가하기 위함
	@param 추가할 팝업의 포인터를 인자로 전달
	*/
	void addPopup(Fan::CUIPopup*);

	/*
	@brief 팝업을 삭제하기 위함
	@param 스택의 가장 위에 있던 팝업을 삭제
	*/
	void popPopup();

	/*
	@brief 특정 위치의 논리적 UILayer의 뢀성화 여부를 결정
	@param 활성화 여부를 bool로 전달
	*/
	void setActiveOnLayer(bool, int nIdx = 1);

	void removeAll();
};