#include "stdafx.h"

namespace Fan
{
	CRect::CRect(const float &_x, const float &_y, const float &_width, const float &_height)
		: m_cOriPos(_x, _y), m_cSize(_width, _height)
	{

	}

	CRect::CRect(const Vec2 &_pos, const Size &_size)
		: m_cOriPos(_pos), m_cSize(_size)
	{

	}

	float CRect::getMaxX() const
	{
		return m_cOriPos.x + m_cSize.width / 2;
	}

	float CRect::getMaxY() const
	{
		return m_cOriPos.y + m_cSize.height / 2;
	}

	float CRect::getMinX() const
	{
		return m_cOriPos.x - m_cSize.width / 2;
	}

	float CRect::getMinY() const
	{
		return m_cOriPos.y - m_cSize.height / 2;
	}

	bool CRect::containsPoint(const Vec2 &cPos)
	{
		if (cPos.x <= m_cOriPos.x + m_cSize.width / 2 &&
			cPos.x >= m_cOriPos.x - m_cSize.width / 2 &&
			cPos.y <= m_cOriPos.y + m_cSize.height / 2 &&
			cPos.y >= m_cOriPos.y - m_cSize.height / 2)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	CRect CRect::intersectsError(const CRect &cRect)
	{
		CRect cError;
		if (intersectsRect(cRect))
		{
			if (getMaxX() - cRect.getMinX() >= 0)
			{
				cError.m_cSize.width = getMaxX() - cRect.getMinX();
			}
			if (cRect.getMaxX() - getMinX() >= 0)
			{
				cError.m_cSize.height = cRect.getMaxX() - getMinX();
			}
			if (getMaxY() - cRect.getMinY() >= 0)
			{
				cError.m_cOriPos.x = getMaxY() - cRect.getMinY();
			}
			if (cRect.getMaxY() - getMinY() >= 0)
			{
				cError.m_cOriPos.y = cRect.getMaxY() - getMinY();
			}
		}
		return cError;
	}

	bool CRect::intersectsRect(const CRect &cRect)
	{
		return !(getMaxX() <= cRect.getMinX() ||
			cRect.getMaxX() <= getMinX() ||
			getMaxY() <= cRect.getMinY() ||
			cRect.getMaxY() <= getMinY());
	}

	Vec2 *CRect::getVertexes() const
	{
		Vec2 *pBool = new Vec2[4];

		pBool[0] = Vec2(m_cOriPos.x - m_cSize.width / 2, m_cOriPos.y + m_cSize.height / 2);
		pBool[1] = Vec2(m_cOriPos.x + m_cSize.width / 2, m_cOriPos.y + m_cSize.height / 2);
		pBool[2] = Vec2(m_cOriPos.x + m_cSize.width / 2, m_cOriPos.y - m_cSize.height / 2);
		pBool[3] = Vec2(m_cOriPos.x - m_cSize.width / 2, m_cOriPos.y - m_cSize.height / 2);

		return pBool;
	}

	float CRect::getDiagonal() const
	{
		Vec2 *vertexes = getVertexes();

		Vec2 end1 = vertexes[0];
		Vec2 end2 = vertexes[2];

		delete[]vertexes;
		return CLinearFunction::getDistanceByVec2(end1, end2);
	}

	CRect CRect::makeRect(Node *pNode)
	{
		CRect cRect;
		Vec2 cPos = pNode->getPosition();
		Vec2 cAnc = pNode->getAnchorPoint();

		Node *pParent = pNode;

		//더 이상 부모가 없을 때까지 검색
		while (1)
		{
			if (pParent->getParent())
			{
				pParent = pParent->getParent();
				cPos = pParent->convertToWorldSpace(cPos);
			}
			else
			{
				break;
			}
		}

		cRect.m_cSize = Size(pNode->getContentSize().width*pNode->getScaleX(), pNode->getContentSize().height*pNode->getScaleY());
		cRect.m_cOriPos = Vec2(cPos.x + cRect.m_cSize.width*(0.5 - cAnc.x), cPos.y + cRect.m_cSize.height*(0.5 - cAnc.y));

		return cRect;
	}
	/**oprecator**/
	CRect &CRect::operator*(const float &_val)
	{
		Size ori = m_cSize;
		m_cSize = m_cSize*_val;

		float xDif = ori.width - m_cSize.width;
		float yDif = ori.height - m_cSize.height;

		m_cOriPos.x += -xDif / 2;
		m_cOriPos.y += -yDif / 2;

		return *this;
	}
}