#pragma once
#include "gameNode.h"
class monster : public gameNode
{
protected :
	int _monsterindex;
	image* _imageName;
	float _speed;
	float _angle;
	RECT _rc;

	int _currentFrameX;		//프레임이미지 1개를 가지가 각각 다른 프레임을 유지하려고
	int _currentFrameY;

	int _count;				//프레임 카운트용
	int _fireCount;			//총알 발사용
	int _rndFireCount;		//랜덤하게 쏠 변수

	int _HP;

public:
	monster();
	virtual~monster();
	virtual HRESULT init();
	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release() ;
	virtual void update();
	virtual void render();
	virtual void move();
	virtual void draw();

	virtual RECT& getRect() { return _rc; }
	virtual const RECT& getRect() const { return _rc; }
	virtual bool bulletCountFire();
	virtual int getMonsterIndex() { return _monsterindex; }
	virtual void setMinHP() { _HP -= 1; }
	virtual int getHP() { return _HP; }
};


