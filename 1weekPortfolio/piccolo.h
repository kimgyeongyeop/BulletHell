#pragma once
#include "monster.h"
#define PI 3.14
#define DO PI/180 
class piccolo : public monster
{

private:
	int a;
	bool bulletGo;
	bool moveStart;
	int _moveCount;
public:
	piccolo();
	virtual~piccolo();

	HRESULT init();
	HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual void draw();
	virtual bool bulletCountFire()override;
	virtual int getMonsterIndex() { return _monsterindex; }
	virtual void setMinHP() { _HP -= 1; }
	virtual int getHP() { return _HP; }

	
};

