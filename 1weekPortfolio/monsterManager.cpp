#include "stdafx.h"
#include "monsterManager.h"
#include "Player.h"

monsterManager::monsterManager()
{
}


monsterManager::~monsterManager()
{
}

HRESULT monsterManager::init()
{
	IMAGEMANAGER->addFrameImage("피콜로총알", "피콜로공격(수정).bmp", 15, 15, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("프리져총알", "프리져총알.bmp", 30, 23, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("monster1", "몬스터1.bmp", 0, 0, 174, 88, 2, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("monster2", "몬스터2.bmp", 0, 0, 150, 80, 2, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("브로리", "브로리.bmp", 0, 0, 154, 219, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("프리져", "프리져(기본).bmp", 0, 0, 500, 142, 4, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("뚱마인부우", "뚱마인부우(몬스터3).bmp", 0, 0, 680, 179, 4, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("뚱마인부우총알", "드롭총알.bmp", 0, 0, 40, 62, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("브로리등장", "브로리등장.bmp", 0, 0, 1530, 204, 10, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("보스총알", "보스총알.bmp", 0, 0, 160, 150, 1, 1, true, RGB(255, 0, 255));

	
	_bullet = new Bullet;
	_bullet->init("피콜로총알", 100 );
	_bullet2 = new Bullet;
	_bullet2->init("프리져총알", 3000);
	_bullet3 = new Bullet;
	_bullet3->init("뚱마인부우총알", 100);
	_bullet4 = new Bullet;
	_bullet4->init("보스총알", 100);
	_angle = DO * 240;
	return S_OK; 
}

void monsterManager::release()
{
}

void monsterManager::update()
{
	bossCount++;
	bossCount2++;
	//cout << bossCount << endl;
	if (bossCount < 200 ) {
		bossBool = false;
	}
	if (bossCount > 200 ) {
		bossBool = true;
	}
	if (bossCount % 400 == 0) {
		bossCount = 0;
	}
	clip();

	for (_vimonster = _vmonster.begin(); _vimonster != _vmonster.end(); ++_vimonster)
	{
		(*_vimonster)->update();
	}

	

	_bullet->update();
	_bullet2->update();
	_bullet3->update();
	_bullet4->update();
	monsterBulletFire();

	if (_player->getState() != 5) {
		player_guardCount = 0;
	}

	if (!_player->get_IsDead()) {

		
		if (!_player->getIs_clocking()) {
			collision();
		}
	}
}

void monsterManager::render()
{
	for (_vimonster = _vmonster.begin(); _vimonster != _vmonster.end(); ++_vimonster)
	{
		(*_vimonster)->render();
	}
	
	_bullet->render();
	_bullet2->render();
	_bullet3->render();
	_bullet4->render();
}



void monsterManager::monsterBulletFire()
{
	
	for (_vimonster = _vmonster.begin(); _vimonster != _vmonster.end(); ++_vimonster)
	{

		if ((*_vimonster)->bulletCountFire())
		{
			RECT rc = (*_vimonster)->getRect();
			if ((*_vimonster)->getMonsterIndex() == 1) {
				_bullet->bulletFire(rc.left,
					rc.top + 30,
					getAngle(rc.left,
						rc.top + 30,
						_player->getXPosition() + _player->get_playerImage()->getFrameWidth() / 2,
						_player->getYPosition() + _player->get_playerImage()->getFrameHeight() / 2), 12.0f, false,false);
			}

			if ((*_vimonster)->getMonsterIndex() == 2) {
				_bullet2->bulletFire(rc.left,
					rc.top + 30,
					DO*180, 10.0f, false,false);
				
			}


			if ((*_vimonster)->getMonsterIndex() == 3) {
				
				if (bossCount > 3) {
					_bullet2->bulletFire(rc.left,
						rc.top + 30,
						_angle, 10.0f, false,false);

					_angle += 1;
					bossCount = 0;
				}
				
			}




			if ((*_vimonster)->getMonsterIndex() == 5) {

				
				_bullet3->bulletFire((rc.left+ rc.right)/2,
						rc.bottom ,
						DO*270, 12.0f, false, false);

				for (int i = 0; i < 5; i++) {
					_bullet2->bulletFire(rc.left,
						rc.top + 30,
						DO * 200*i, 10.0f, false, false);
				}
			}


			//보스 총알

			if ((*_vimonster)->getMonsterIndex() == 4) {
				int HP = (*_vimonster)->getHP();
				if (500 >= HP && HP > 300)
				{
					for (int i = 0; i < 20; i++) {
						_bullet2->bulletFire((rc.left + rc.right) / 2,
							(rc.top + rc.bottom) / 2,
							_angle + i, 10.0f, false, false);
						_angle += 0.5;
					}
					}




				if (300 >= HP && HP > 150) {

				_bullet4->bulletFire(rc.left,
					rc.top +20,
					DO*180, 10.0f, false, false);
				
			}




				   if (150 >= HP && HP > 0) {
							if (bossCount2 > 100) {

								_bullet2->setStartMove();
								bossCount2 = 0;
							}


							for (int i = 0; i < 20; i++) {
								_bullet2->bulletFire((rc.left + rc.right) / 2,
									(rc.top + rc.bottom) / 2,
									_angle + i, 10.0f, false, true);
								_angle += 0.5;
							}
							
						}



			}
			//cout << _player->get_playerImage()->getFrameWidth() / 2 << "," << _player->get_playerImage()->getFrameHeight() / 2 << endl;

		}
	}
}

void monsterManager::setMinion()
{


	for (int i = 0; i < 50; i++) //50
	{

		piccolo* monster1;
		monster1 = new piccolo;

	

		int Ypoint = RND->getFromIntTo(170, WINSIZEY - 100);
		
		monster1->init("monster1", PointMake(WINSIZEX / 2 + i * 300, Ypoint));
		_vmonster.push_back(monster1);
	}

	for (int i = 0; i < 30; i++)  //30
	{
		mainboo* monster2;
		monster2 = new mainboo;
		mainboo* monster2b;
		monster2b = new mainboo;

		monster2->init("monster2", PointMake(WINSIZEX + 3000 + i * 200, 100)); //3000
		monster2->setMove(false);
		monster2b->init("monster2", PointMake(WINSIZEX + 3000 + i * 200, 700)); //3000
		monster2->setMove(true);
		_vmonster.push_back(monster2);
		_vmonster.push_back(monster2b);
	
	}

	for (int i = 0; i < 8; i++)  //8
	{

	

		bigmainboo* monster3;
		monster3 = new bigmainboo;
		monster3->init("뚱마인부우", PointMake(WINSIZEX+ 10000 + i * 400, 100)); //10000
		_vmonster.push_back(monster3);
	}
	

	Freezer* middleBoss;
	middleBoss = new Freezer;
	middleBoss ->init("프리져", PointMake(WINSIZEX+ 18000, WINSIZEY/2)); //17000
	//WINSIZEX +7000
	_vmonster.push_back(middleBoss);


}

void monsterManager::setBoss()
{
	
		Boss* _boss;
		_boss = new Boss;
		_boss->init("브로리등장", PointMake(WINSIZEX+100, WINSIZEY / 2));
		_vmonster.push_back(_boss);
	
}

void monsterManager::removemonster(int arrNum)
{
	_vmonster.erase(_vmonster.begin() + arrNum);
}

void monsterManager::collision()
{

	for (int i = 0; i < _bullet->getVBullet().size(); i++)
	{
		RECT temp;
		RECT rc = _bullet->getVBullet()[i]->rc;
		

		if (IntersectRect(&temp, &rc, &_player->getRect()))
		{
			if (_player->getState() == 5) {
				player_guardCount++;
			}
			if (player_guardCount > 2) {
				_player->set_IsDead(true);
			}

			if (_player->getState() != 5 && _player->getState() != 8 && _player->getState() != 7) {
				_player->set_IsDead(true);
			}
			_player->setMinLife();
			_bullet->removeBullet(i);
			break;
		}


	}
	for (int i = 0; i < _bullet2->getVBullet().size(); i++)
	{
		RECT temp;
		RECT rc2 = _bullet2->getVBullet()[i]->rc;
		if (IntersectRect(&temp, &rc2, &_player->getRect()))
		{
			if (_player->getState() == 5) {
				player_guardCount++;
			}
			if (player_guardCount > 2) {
				_player->set_IsDead(true);
			}

			if (_player->getState() != 5 && _player->getState() != 8 && _player->getState() != 7) {
				_player->set_IsDead(true);
			}
			_player->setMinLife();
			_bullet2->removeBullet(i);
			break;
		}

	}


	for (int i = 0; i < _bullet3->getVBullet().size(); i++)
	{
		RECT temp;
		RECT rc2 = _bullet3->getVBullet()[i]->rc;
		if (IntersectRect(&temp, &rc2, &_player->getRect()))
		{
			if (_player->getState() == 5) {
				player_guardCount++;
			}
			if (player_guardCount > 2) {
				_player->set_IsDead(true);
			}

			if (_player->getState() != 5 && _player->getState() != 8 && _player->getState() != 7) {
				_player->set_IsDead(true);
			}
			_player->setMinLife();
			_bullet3->removeBullet(i);
			break;
		}

	}


	for (int i = 0; i < _bullet4->getVBullet().size(); i++)
	{
		RECT temp;
		RECT rc2 = _bullet4->getVBullet()[i]->rc;
		if (IntersectRect(&temp, &rc2, &_player->getRect()))
		{
			if (_player->getState() == 5) {
				player_guardCount++;
			}
			if (player_guardCount > 2) {
				_player->set_IsDead(true);
			}

			if (_player->getState() != 5 && _player->getState() != 8 && _player->getState() != 7) {
				_player->set_IsDead(true);
			}
			_player->setMinLife();
			_bullet4->removeBullet(i);
			break;
		}

	}



}

void monsterManager::clip()
{
	for (int i = 0;i < _vmonster.size(); i++)
	{
		if (_vmonster.size() <= 0)continue;

		//RECT winsize = RectMake(0, 0, WINSIZEX, WINSIZEY);
		//RECT temp;
		//if(!IntersectRect(&temp,&winsize,&_vmonster[i]->getRect()) )
		if (_vmonster[i]->getRect().right < 0 
			|| _vmonster[i]->getRect().top > WINSIZEY
			|| _vmonster[i]->getRect().bottom < 0
			)
		{
			removemonster(i);
		}
	}
}


