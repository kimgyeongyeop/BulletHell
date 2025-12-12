#pragma once
#include "monster.h"
#pragma comment(linker, "/entry:WinMainCRTStartup /subsystem:console")
class Boss : public monster
{

private :
	float Xspeed;
	float Yspeed;
public:
	Boss();
	~Boss();


	HRESULT init();
	HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual void draw();
	virtual bool bulletCountFire();
	virtual int getMonsterIndex() { return _monsterindex; }
	virtual int getHP() { return _HP; }

};

