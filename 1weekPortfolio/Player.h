#pragma once
#include "gameNode.h"
#include "Bullet.h"
#define PI 3.14
#define DO PI/180 
#include <vector>
class monsterManager;

enum PlayerState {
	IDLE,
	FRONT,
	BACK,
	UP,
	DOWN,
	GUARD,
	ATK,
	ONEGIOK,
	ENERGY


};
struct Explosion 
{
	image* _explosion;
	int frameX;
	int _timeCount;
};
class Player : public gameNode
{

private:
	RECT _rc;
	image* explosion;
	vector<Explosion*>           _vexplosin;
	//vector<image*>::iterator _viexplosin;
	PlayerState _playerState;
	int _count, _index;
	float _speed;
	float _playerX;
	float _playerY;
	float _player2X;
	float _player2Y;
	float _player3X;
	float _player3Y;
	image* playerimg1;
	image* playerimg2;
	image* playerimg;
	Bullet* _skill1;
	Bullet* _skill2;
	Bullet* _pa4;
	Bullet* _pb;
	Bullet* _fb;
	int _pacount;
	bool _Ispa;
	int _bulletIntervel;
	monsterManager* _monsterMG;
	int player_life; // 플레이어 목숨 갯수 
	int limitskill1, limitskill2, limitskill3; // 스킬 제한 걸어줄 변수 1.에너지파 2.원기옥 3.유체화
	int _fadeOut;
	bool _IsClocking;
	int _ClockingCount;
	int _DeadCount;
	bool _Isfriend1, _Isfriend2;
	bool _IsDead;
	int _guardCount;
	int _score;
	
	int _skill1Damagecount;
	int _skill2Damagecount;
public:

	Player();
	~Player();

	virtual HRESULT init();
	virtual void release();
	virtual void update();
	virtual void render();
	void playerControll();
	void playerState();
	void energyPa();
	void collision();
	void clocking();
	void touchPlayerEffect();

	
	image* get_playerImage() { return playerimg; }
	float getXPosition() {
		return _playerX;
	}
	float getYPosition() { return _playerY; }
	void setMemoryAddressLink(monsterManager* monsterMG) { _monsterMG = monsterMG; }
	RECT& getRect() { return _rc; }
	const RECT& getRect() const { return _rc; }
	void setlimitskill1() { limitskill1 += 1; } // 아이템 먹으면 스킬1갯수를 가져옴
	void setlimitskill2() { limitskill2 += 1; }
	void setlimitskill3() { limitskill3 += 1; }// 아이템 먹으면 스킬2 갯수를 가져옴
	int getLife() { return player_life; }
	int getSkill1() { return limitskill1; }
	int getSkill2() { return limitskill2; }
	int getSkill3() { return limitskill3; }
	void setfriend1(bool set) { _Isfriend1 = set; }
	void setfriend2(bool set) { _Isfriend2 = set; }
	void setPlusLife() { player_life += 1; } // 아이템 먹으면 라이프+1 값 가져옴
	void setMinLife() { player_life -= 1; } // 맞으면 라이프-1 값 가져옴
	void set_IsDead(bool set) { _IsDead = set; }
	bool get_IsDead() { return _IsDead; }
	bool getIs_clocking(){ return _IsClocking;}
	void set_guardCount() { _guardCount += 1; }
	int getState() { return (int)_playerState; } // 플레이어 상태 반환
	int getScore() { return _score; }

	void limitSkill(); // 스킬 MAX갯수 넘어서면 초기화 함수

};

