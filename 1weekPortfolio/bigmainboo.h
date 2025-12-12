#pragma once
#include "monster.h"
class bigmainboo : public monster
{
public:
	bigmainboo();
	~bigmainboo();


	virtual HRESULT init();
	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual void draw();
	virtual bool bulletCountFire();
	virtual int getMonsterIndex() { return _monsterindex; }
	virtual void setMinHP() { _HP -= 1; }
	virtual int getHP() { return _HP; }
};

