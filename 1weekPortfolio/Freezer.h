#pragma once
#include "monster.h"
class Freezer : public monster
{
public:
	Freezer();
	virtual~Freezer();

	virtual HRESULT init();
	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual void draw();

	virtual RECT& getRect() { return _rc; }
	virtual const RECT& getRect() const { return _rc; }
	virtual bool bulletCountFire();
	virtual int getMonsterIndex() { return _monsterindex; }
};

