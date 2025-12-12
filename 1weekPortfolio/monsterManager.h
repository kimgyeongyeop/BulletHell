#pragma once
#include "gameNode.h"
#include "piccolo.h"
#include "mainboo.h"
#include "bigmainboo.h"
#include "Boss.h"
#include "Freezer.h"
#include "Bullet.h"
#include <vector>
#define PI 3.14
#define DO PI/180 

class Player;
class monsterManager : public gameNode
{

private:
	Player* _player;
	Bullet* _bullet;
	Bullet* _bullet2;
	Bullet* _bullet3;
	Bullet* _bullet4;
	vector<monster*>           _vmonster;
	vector<monster*>::iterator _vimonster;
	float _angle;
	int player_guardCount;
	int bossCount;
	int bossBool;
	int bossCount2;

public: 
	monsterManager();
	~monsterManager();

	HRESULT init();
	void release();
	void update();
	void render();
	void monsterBulletFire();
	void setMinion();
	void setBoss();
	void removemonster(int arrNum);
	//void removemonster2(int arrNum);
	void setPlayerMemoryAddressLink(Player* player) { _player = player; }
	void collision();
	void clip();
	vector<monster*> getVmonster() { return _vmonster; }
	vector<monster*>::iterator getVimonster() { return _vimonster; }

};

