#include "stdafx.h"


SInputDirector *SInputDirector::m_pInstance = nullptr;

SInputDirector *SInputDirector::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new SInputDirector;
	}
	return	m_pInstance;
}

void SInputDirector::Init()
{
	m_bInputing = false;
	m_bTouching = false;
	m_pKeyCodes = new bool[163];
	for (int i = 0; i < 163; i++)
	{
		m_pKeyCodes[i]=false;
	}
	if (!m_strKeyboard.empty())
	{
		m_strKeyboard.clear();
	}
}

void SInputDirector::initString()
{
	m_strKeyboard.clear();
}

std::string SInputDirector::getString() const
{
	return m_strKeyboard;
}

void SInputDirector::setInputing(bool bChk)
{
	m_bInputing = bChk;
}

void SInputDirector::pressKeyCode(EventKeyboard::KeyCode eCode)
{
	int nIdx = (int)eCode;
	m_pKeyCodes[nIdx] = true;
	//키보드 입력 중일 때
	/*if (m_bInputing)
	{
		switch (eCode)
		{
		case EventKeyboard::KeyCode::KEY_0:
			m_strKeyboard += to_string(0);
			break;
		case EventKeyboard::KeyCode::KEY_1:
			m_strKeyboard += to_string(1);
			break;
		case EventKeyboard::KeyCode::KEY_2:
			m_strKeyboard += to_string(2);
			break;
		case EventKeyboard::KeyCode::KEY_3:
			m_strKeyboard += to_string(3);
			break;
		case EventKeyboard::KeyCode::KEY_4:
			m_strKeyboard += to_string(4);
			break;
		case EventKeyboard::KeyCode::KEY_5:
			m_strKeyboard += to_string(5);
			break;
		case EventKeyboard::KeyCode::KEY_6:
			m_strKeyboard += to_string(6);
			break;
		case EventKeyboard::KeyCode::KEY_7:
			m_strKeyboard += to_string(7);
			break;
		case EventKeyboard::KeyCode::KEY_8:
			m_strKeyboard += to_string(8);
			break;
		case EventKeyboard::KeyCode::KEY_9:
			m_strKeyboard += to_string(9);
			break;
		case EventKeyboard::KeyCode::KEY_A:
			m_strKeyboard += 'a';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_A:
			m_strKeyboard += 'A';
			break;
		case EventKeyboard::KeyCode::KEY_B:
			m_strKeyboard += 'b';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_B:
			m_strKeyboard += 'B';
			break;
		case EventKeyboard::KeyCode::KEY_C:
			m_strKeyboard += 'c';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_C:
			m_strKeyboard += 'C';
			break;
		case EventKeyboard::KeyCode::KEY_D:
			m_strKeyboard += 'd';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_D:
			m_strKeyboard += 'D';
			break;
		case EventKeyboard::KeyCode::KEY_E:
			m_strKeyboard += 'e';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_E:
			m_strKeyboard += 'E';
			break;
		case EventKeyboard::KeyCode::KEY_F:
			m_strKeyboard += 'f';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_F:
			m_strKeyboard += 'F';
			break;
		case EventKeyboard::KeyCode::KEY_G:
			m_strKeyboard += 'g';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_G:
			m_strKeyboard += 'G';
			break;
		case EventKeyboard::KeyCode::KEY_H:
			m_strKeyboard += 'h';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_H:
			m_strKeyboard += 'H';
			break;
		case EventKeyboard::KeyCode::KEY_I:
			m_strKeyboard += 'i';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_I:
			m_strKeyboard += 'I';
			break;
		case EventKeyboard::KeyCode::KEY_J:
			m_strKeyboard += 'j';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_J:
			m_strKeyboard += 'J';
			break;
		case EventKeyboard::KeyCode::KEY_K:
			m_strKeyboard += 'k';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_K:
			m_strKeyboard += 'K';
			break;
		case EventKeyboard::KeyCode::KEY_L:
			m_strKeyboard += 'l';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_L:
			m_strKeyboard += 'L';
			break;
		case EventKeyboard::KeyCode::KEY_M:
			m_strKeyboard += 'm';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_M:
			m_strKeyboard += 'M';
			break;
		case EventKeyboard::KeyCode::KEY_N:
			m_strKeyboard += 'n';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_N:
			m_strKeyboard += 'N';
			break;
		case EventKeyboard::KeyCode::KEY_O:
			m_strKeyboard += 'o';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_O:
			m_strKeyboard += 'O';
			break;
		case EventKeyboard::KeyCode::KEY_P:
			m_strKeyboard += 'p';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_P:
			m_strKeyboard += 'P';
			break;
		case EventKeyboard::KeyCode::KEY_Q:
			m_strKeyboard += 'q';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_Q:
			m_strKeyboard += 'Q';
			break;
		case EventKeyboard::KeyCode::KEY_R:
			m_strKeyboard += 'r';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_R:
			m_strKeyboard += 'R';
			break;
		case EventKeyboard::KeyCode::KEY_S:
			m_strKeyboard += 's';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_S:
			m_strKeyboard += 'S';
			break;
		case EventKeyboard::KeyCode::KEY_T:
			m_strKeyboard += 't';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_T:
			m_strKeyboard += 'T';
			break;
		case EventKeyboard::KeyCode::KEY_U:
			m_strKeyboard += 'u';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_U:
			m_strKeyboard += 'U';
			break;
		case EventKeyboard::KeyCode::KEY_V:
			m_strKeyboard += 'v';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_V:
			m_strKeyboard += 'V';
			break;
		case EventKeyboard::KeyCode::KEY_W:
			m_strKeyboard += 'w';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_W:
			m_strKeyboard += 'W';
			break;
		case EventKeyboard::KeyCode::KEY_X:
			m_strKeyboard += 'x';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_X:
			m_strKeyboard += 'X';
			break;
		case EventKeyboard::KeyCode::KEY_Y:
			m_strKeyboard += 'y';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_Y:
			m_strKeyboard += 'Y';
			break;
		case EventKeyboard::KeyCode::KEY_Z:
			m_strKeyboard += 'z';
			break;
		case EventKeyboard::KeyCode::KEY_CAPITAL_Z:
			m_strKeyboard += 'Z';
			break;
		case EventKeyboard::KeyCode::KEY_BACKSPACE:
			if (!m_strKeyboard.empty())
			{
				m_strKeyboard.pop_back();
			}
			break;
		case EventKeyboard::KeyCode::KEY_PERIOD:
			m_strKeyboard += '.';
			break;
		}
	}*/
}

void SInputDirector::releaseKeyCode(EventKeyboard::KeyCode eCode)
{
	m_pKeyCodes[(int)eCode] = false;
}

bool *SInputDirector::getKeyCode() const
{
	return m_pKeyCodes;
}

void SInputDirector::setTouchPos(Vec2 cPos)
{
	m_cTouchPos = cPos;
}

Vec2 SInputDirector::getTouchPos() const
{
	return m_cTouchPos;
}

void SInputDirector::setStartPos(Vec2 cPos)
{
	m_cStartPos = cPos;
}

Vec2 SInputDirector::getStartPos() const
{
	return m_cStartPos;
}

void SInputDirector::setTouching(bool bChk)
{
	m_bTouching = bChk;
}

bool SInputDirector::isTouching() const
{
	return m_bTouching;
}
