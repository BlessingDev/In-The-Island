#include "stdafx.h"

namespace Fan
{
	void CUISlot::Init()
	{
		m_pBG = new GH::CGHSprite;
		m_pBG->initWithFile(m_strFileName);
		addSprite(m_pBG);
	}

	void CUISlot::Update(float dt)
	{
		if (m_bActive)
		{
			UpdateTransForm(dt);
			for (int i = 0; i < m_pObjects.size(); i++)
			{
				m_pObjects[i]->Update(dt);
			}
			for (int i = 0; i < m_pUIs.size(); i++)
			{
				m_pUIs[i]->Update(dt);
			}
		}
	}

	void CUISlot::Destroy()
	{
		for (int i = 0; i < m_pObjects.size(); i++)
		{
			delete m_pObjects[i];
		}
		for (int i = 0; i < m_pUIs.size(); i++)
		{
			delete m_pUIs[i];
		}
		m_pObjects.clear();
		m_pUIs.clear();
	}

	CRect CUISlot::getRect() const
	{
		return CRect::makeRect(m_pBG);
	}

	void CUISlot::addObject(CUnit *pUnit)
	{
		pUnit->addChild(getNode());
		m_pObjects.push_back(pUnit);
	}

	void CUISlot::addLabel(Label *pLabel)
	{
		m_pBG->addChild(pLabel);
		m_pLabels.push_back(pLabel);
	}

	void CUISlot::addUI(CUI *pUI)
	{
		pUI->addChild(getNode());
		m_pUIs.push_back(pUI);
	}
}