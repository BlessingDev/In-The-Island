#include "stdafx.h"

SUIDirector *SUIDirector::m_pInstance = nullptr;

SUIDirector *SUIDirector::getInstance()
{
	if (!m_pInstance)
	{
		m_pInstance = new SUIDirector;
	}
	return m_pInstance;
}

void SUIDirector::Init()
{
	m_bCancellReselved = false;
	mClearReserved = false;
	if (!m_vUIs.empty())
	{
		for (int i = 0; i < m_vUIs.size(); i++)
		{
			for (int j = 0; j < m_vUIs[i].size(); j++)
			{
				delete m_vUIs[i][j];
			}
		}
		m_vUIs.clear();
	}
}

void SUIDirector::Update(float dt)
{
	for (int i = 0; i < m_vUIs.size(); i++)
	{
		for (int j = 0; j < m_vUIs[i].size(); j++)
		{
			m_vUIs[i][j]->Update(dt);
		}
	}
	if (m_bCancellReselved)
	{
		for (auto iter = m_vUIs.end() - 1; iter != m_vUIs.begin(); iter--)
		{
			if (!(*iter).empty())
			{
				if ((*iter)[0] == m_pRevervedUI)
				{
					for (int j = 0; j < (*iter).size(); j++)
					{
						delete (*iter)[j];
					}
					m_vUIs.erase(iter);
					break;
				}
			}
		}
		m_bCancellReselved = false;
	}
	if (mClearReserved)
	{
		m_vUIs.clear();
		mClearReserved = false;
	}
}

void SUIDirector::addLayer()
{
	std::vector<Fan::CUI*> vector;
	m_vUIs.push_back(vector);
}

void SUIDirector::popLayerAndCleanup(bool bCleanup)
{
	if (!m_vUIs.empty())
	{
		m_bCancellReselved = true;
		m_pRevervedUI = m_vUIs[m_vUIs.size() - 1][0];
	}
}

void SUIDirector::addUIOnTopLayer(Fan::CUI *pUI)
{
	if (!m_vUIs.empty())
	{
		m_vUIs[m_vUIs.size() - 1].push_back(pUI);
	}
}

void SUIDirector::addPopup(Fan::CUIPopup *pPopup)
{
	m_vPopups.push_back(pPopup);
}

void SUIDirector::popPopup()
{
	if (!m_vPopups.empty())
	{
		m_vPopups.pop_back();
	}
}

void SUIDirector::setActiveOnLayer(bool bChk, int nIdx)
{
	if (!m_vUIs.empty())
	{
		for (int i = 0; i < m_vUIs[m_vUIs.size() - nIdx].size(); i++)
		{
			m_vUIs[m_vUIs.size() - nIdx][i]->setActive(bChk);
		}
	}
}

void SUIDirector::removeAll()
{
	mClearReserved = true;
}