#pragma once

/*
@brief 사후처리를 위한 싱글톤 객체 (업데이트 필요)
*/
class AfterTreatmentDirector
{
private:
	static AfterTreatmentDirector *m_pInstance;

	std::vector<GH::CGHAnimation*> mAnis;
	bool mGameOver;
private:
	AfterTreatmentDirector();
public:
	static AfterTreatmentDirector *getInstance();

	void afterTreatPlayer(CPlayer*);

	void afterTreatPlant(CPlant*);

	void afterTreatAnimal(Animal*);

	void Update(const float&);
};