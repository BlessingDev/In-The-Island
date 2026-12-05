#pragma once


namespace Fan
{
	class Circle
	{
	private:
		float m_fRadius;
		Vec2 m_cCenter;
	public:
		Circle();

		Circle(const float &fRad, const Vec2 &cCen);

		void setRadius(const float&);

		float getRadius() const;

		void setCenter(const Vec2&);

		Vec2 getCenter() const;

		bool intersectsCircle(const Circle &);

		/*
		@brief 두 Circle 간의 오차를 얻기 위함
		@param 검사할 Circle을 인자로 전달
		@return width에 오른쪽, height에 왼쪽, x에 위쪽, y에 아래쪽 오차를 담아 반환
		@return 만약 만나지 않았다면 0으로 반환
		*/
		CRect intersectsError(const Circle&);

		bool containsPoint(Vec2) const;

		Vec2 getRandomPoint() const;

		float getMaxX() const;

		float getMinX() const;

		float getMaxY() const;

		float getMinY() const;

		/*
		@brief 특정한 객체의 원을 만들어주는 함수
		@param 원을 만들 객체를 전달
		@return 만들어진 원을 Circle로 반환
		*/
		static Circle makeCircle(Node*);
	};
}