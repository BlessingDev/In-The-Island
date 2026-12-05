#pragma once

#include "CUI.h"

NS_FAN_BEGIN
class CUIPopup : public CUI
{
private:
	bool	m_bLayer;	//!<배경 레이어가 존재하는가
protected:
	Layer*	m_pLayer;	//!<배경레이어
public:
	CUIPopup(bool bLayer) : m_bLayer(bLayer), m_pLayer(nullptr)
	{

	}
	~CUIPopup();

	virtual void createPopup();

	virtual void removePopup();
};
NS_FAN_END