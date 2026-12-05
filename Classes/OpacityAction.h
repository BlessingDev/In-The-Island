#pragma once

namespace Fan
{
	class OpacityAction : public FiniteTimeAction
	{
	private:
		float mOpacity;
	public:
		/*
		@brief 목표 객체, 지속 시간, 목표치
		*/
		OpacityAction(CUnit*, const float&, const float&);

		void Update(const float&);
	};
}