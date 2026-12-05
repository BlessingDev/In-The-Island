#pragma once

class SInputDirector
{
private:
	static SInputDirector	*m_pInstance;	//!<싱글톤 인스턴스

private:
	/*
	@brief 기본 생성자(private)
	*/
	SInputDirector()
	{
		Init();
	}
private:
	std::string				m_strKeyboard;	//!<키보드 입력 문자열
	bool					m_bInputing;	//!<키보드 입력 중인가
	bool					*m_pKeyCodes;	//!<입력된 키코드들
	Vec2					m_cTouchPos;	//!<터치된 자리
	Vec2					m_cStartPos;	//!<터치가 시작된 자리
	bool					m_bTouching;	//!<터치 중인가
public:
	/*
	@brief static 싱글톤 instance를 얻는 함수
	@return 싱글톤 instance를 반환
	*/
	static SInputDirector *getInstance();

	/*
	@brief 싱글톤 초기화 함수
	*/
	void Init();

	/*
	@brief 입력 string 클래스를 초기화
	*/
	void initString();

	/*
	@brief Keyboard 문자열 멤버변수에 접근
	@return Keyboard 문자열 멤버변수를 반환
	*/
	std::string getString() const;

	/*
	@brief 입력중인지를 bool로 전달
	@param true나 false로 전달
	*/
	void setInputing(bool);

	/*
	@brief keycode를 입력받아 등록/string에 추가한다.
	@param 입력받은 keycode를 전달
	*/
	void pressKeyCode(EventKeyboard::KeyCode);

	/*
	@brief 전달된 keycode를 release
	@param 해제된 keycode를 전달
	*/
	void releaseKeyCode(EventKeyboard::KeyCode);

	/*
	@brief 등록된 모든 keycode를 반환한다.
	@return keycode의 bool vector 반환
	*/
	bool *getKeyCode() const;

	/*
	@brief 터치위치의 x,y좌표를 설정
	@param x, y좌표를 Vec2 클래스로 전달
	*/
	void setTouchPos(Vec2);

	/*
	@brief 등록된 터치위치를 반환
	@return Vec2 클래스로 등록된 터치 위치 반환
	*/
	Vec2 getTouchPos() const;

	/*
	@brief StartPos 멤버변수에 접근
	@param 대입할 좌표를 전달
	*/
	void setStartPos(Vec2);

	/*
	@brief StartPos 멤버변수에 접근
	@return Vec2의 형태로 반환
	*/
	Vec2 getStartPos() const;

	/*
	@brief 터치 중인지를 설정
	@param bool 형으로 true이면 터치 중, false이면 터치 중이지 않음
	*/
	void setTouching(bool);

	/*
	@brief 터치 중인지를 bool형으로 반환하는 함수
	@return true이면 터치 중, false이면 터치 중이지 않음
	*/
	bool isTouching() const;
};