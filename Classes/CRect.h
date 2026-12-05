#pragma once

#include "cocos2d.h"
USING_NS_CC;

namespace Fan
{
	class CRect
	{
	public:
		Vec2 m_cOriPos;
		Size m_cSize;
	public:
		/**operator**/
		CRect& operator*(const float &);
	public:
		CRect(const float &x = 0, const float &y = 0, const float &width = 0, const float &height = 0);

		CRect(const Vec2 &cPos, const Size &cSize);

		float getMaxX() const;

		float getMaxY() const;

		float getMinX() const;

		float getMinY() const;

		bool containsPoint(const Vec2&);

		bool intersectsRect(const CRect&);

		/*
		@brief 두 Rect 간의 오차를 얻기 위함
		@param 검사할 Rect를 인자로 전달
		@return width에 오른쪽, height에 왼쪽, x에 위쪽, y에 아래쪽 오차를 담아 반환
		@return 만약 만나지 않았다면 0으로 반환
		*/
		CRect intersectsError(const CRect&);

		Vec2 *getVertexes() const;

		float getDiagonal() const;

		static CRect makeRect(Node*);
	};
}