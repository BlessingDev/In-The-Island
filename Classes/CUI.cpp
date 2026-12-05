#include "stdafx.h"

namespace Fan
{
	void CUI::Init()
	{

	}

	void CUI::setRelated(CGameObject *pObject)
	{
		m_pRelated = pObject;
	}

	CGameObject *CUI::getRelated() const
	{
		return m_pRelated;
	}

	void CUI::setActive(bool bChk)
	{
		m_bActive = bChk;
	}

	bool CUI::getActive() const
	{
		return m_bActive;
	}
}