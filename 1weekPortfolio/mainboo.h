#pragma once
#include "monster.h"
#define PI 3.14
#define DO PI/180 
class mainboo : public monster
{
private:
	bool _movecheak;
public:
	mainboo();
	virtual~mainboo();

	virtual HRESULT init();
	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual void draw();
	virtual bool bulletCountFire();
	void setMove(bool cheak) { _movecheak = cheak; }
	virtual int getMonsterIndex() { return _monsterindex; }
	virtual void setMinHP() { _HP -= 1; }
	virtual int getHP() { return _HP; }
};

