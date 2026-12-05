#pragma once

#include "CFreeObject.h"
#include "CLinearFunction.h"

class CTile : public CFreeObject
{
public:
	enum TileType
	{
		kDirt,
		kGrass,
		kSand,
		kSea
	};
protected:
	std::vector<Fan::CGameObject*>	m_vRelatedObjects;	//!<관련된 오브젝트들
	Vec2*							m_pVertexes;		//!<이 타일의 정점들
	int								m_nOfVertexes;		//!<정정의 개수
	CLinearFunction**				m_pLines;			//!<이 타일의 선들
	int								m_nNofLines;		//!<선의 개수
	Size							m_cSize;			//!<이 타일의 크기
	Vec2							m_cPos;			//!<이 타일의 전 좌표
	TileType						mType;
public:
	CTile(int nOfVertex, int nOfLinses, Size _size, Vec2 _pos)
		: CFreeObject(ObjectType::Tile), m_nOfVertexes(nOfVertex), m_nNofLines(nOfLinses), m_cSize(_size), m_cPos(_pos)
	{
		setPosition(_pos);
		m_pLines = new CLinearFunction*[nOfLinses];
		for (int i = 0; i < nOfLinses; i++)
		{
			m_pLines[i] = nullptr;
		}
		m_pVertexes = new Vec2[nOfVertex];
	}

	CTile(int _nOfVertex, int _nOfLines, Size _size, Vec2 _pos, TileType _type)
		: CFreeObject(ObjectType::Tile), m_nOfVertexes(_nOfVertex), m_nNofLines(_nOfLines), mType(_type)
	{
		setPosition(_pos);
		m_pLines = new CLinearFunction*[_nOfLines];
		for (int i = 0; i < _nOfLines; i++)
		{
			m_pLines[i] = nullptr;
		}
		m_pVertexes = new Vec2[_nOfVertex];
	}

	virtual ~CTile()
	{
		for (int i = 0; i < m_nNofLines; i++)
		{
			if (m_pLines[i])
				delete m_pLines[i];
		}
		delete []m_pLines;
		delete []m_pVertexes;
	}

	/*
	@brief 이 타일의 위치를 초기화하기 위함
	@param 움직일 위치를 취치를 전달
	*/
	virtual void Init() = 0;

	/*
	@brief 이 타일에 어떤 점이 들어가는지 검사하기 위함
	@param 검사할 점을 전달
	*/
	virtual bool containsPoint(Vec2&) = 0;

	/*
	@brief 이 타일의 정점들을 얻기 위함
	@return Vec2 형태로 반환
	*/
	Vec2 *getVertexes() const;

	void addObjects(Fan::CGameObject*);

	void initObjects();

	std::vector<Fan::CGameObject*> getObjects() const;

	TileType getTileType() const;

	void deleteObject(Fan::CGameObject*);
};