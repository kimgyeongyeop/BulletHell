#pragma once
#include "gameNode.h"
#include <vector>

struct tagBullet
{
	image* bulletImage;		
	RECT rc;				
	float x, y;				
	float angle;			
	float radius;			
	float speed;			
	float fireX, fireY;		
	bool isFire;			
	int count;
	bool check;
	bool Bosscheck;
	float time;
	float _starttime;
	void setCheck(bool Bosscheck) { this->Bosscheck = Bosscheck; }
	
	//void setCheck(bool check) { this->check = check; }
};
class Bullet : public gameNode
{
private:
	vector<tagBullet*>			_vBullet;
	vector<tagBullet*>::iterator _viBullet;
	const char* _imageName;
	int _bulletMax;
	tagBullet* _myBullet;
	int _pacount;
public:
	Bullet();
	~Bullet();
	HRESULT init(const char* imageName, int bulletMax);
	void release();
	void update();
	void render();
	void bulletFire(float x, float y, float angle, float speed, bool cheak, bool boss);
	void bulletMove();
	void removeBullet(int arrNum);
	void setStartMove();
	vector<tagBullet*> getVBullet() { return _vBullet; }
	vector<tagBullet*>::iterator getViBullet() { return _viBullet; }
	

};

