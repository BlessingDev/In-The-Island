#include "stdafx.h"

namespace Fan
{
	CUIPopup::~CUIPopup()
	{
		removePopup();
	}
	void CUIPopup::createPopup()
	{
		m_pLayer = LayerColor::create(ccc4(0, 0, 0, 150), D_DESIGN_WIDTH, D_DESIGN_HEIGHT);
		Director::getInstance()->getRunningScene()->addChild(m_pLayer);
	}

	void CUIPopup::removePopup()
	{
		if (m_pLayer)
		{
			m_pLayer->removeFromParent();
		}
	}
}