#pragma once
#include "gameNode.h"
#include "Bullet.h"
#include "Player.h"
#include "monsterManager.h"
#include "ItemManager.h"
#include "UIManager.h"
#include "ScoreManager.h"
class playGround : public gameNode
{
private:
	UIManager* _ui;
	Player* _player;
	monsterManager* _monsterMG;
	ItemManager* _ItemMG;
	int _backgoroundloopX, _backgoroundloopY;
	Bullet* bullet;
	int _bossRes;
	ScoreManager* _scoreui;
	image* _StartButton;
	bool _gameStart;
	RECT startRC;
public:
	playGround();
	~playGround();

	virtual HRESULT init();			//초기화 전용 함수
	virtual void release();			//메모리 해제 함수
	virtual void update();			//연산 전용 함수
	virtual void render();	//그리기 전용 함수
	void ItemCollison();
};

