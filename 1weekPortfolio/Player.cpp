#include "stdafx.h"
#include "Player.h"
#include "monsterManager.h"

Player::Player()
{
}


Player::~Player()
{
}

HRESULT Player::init()
{

	IMAGEMANAGER->addFrameImage("폭발", "폭발.bmp", 301, 60, 7, 1, true, RGB(255, 0, 255));

	BULLETPOOL->Init(10000);
	//이미지(상태)
	limitskill1 = 2;
	limitskill2 = 2;
	limitskill3 = 2;
		
	_playerX = 100;
	_playerY = WINSIZEY / 2;
	_player2X = 0;
	_player2Y = 0;
	_player3X = 0;
	_player3Y = 0;
	IMAGEMANAGER->addFrameImage("친구2(에너지파)", "친구2(에너지파).bmp", _player3X, _player3Y, 100, 90,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("친구1(에너지파)", "친구1(에너지파).bmp", _player2X, _player2Y, 100, 110,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("친구2(공격)", "친구2(공격).bmp", _player3X, _player3Y, 52, 82,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("친구2(기본)", "친구2(기본).bmp", _player3X, _player3Y, 52, 82,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("친구1(공격)", "친구1(공격).bmp", _player2X, _player2Y, 67, 90,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("친구1(기본)", "친구1(기본).bmp", _player2X, _player2Y, 67, 90,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("IDLE", "IDLE(수정)1.bmp", _playerX, _playerY, 70, 100,
		1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("FRONT", "앞(수정).bmp", _playerX, _playerY, 170, 110,
		2, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("BACK", "뒤(수정).bmp", _playerX, _playerY, 154, 100,
		2, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("UP", "위(수정).bmp", _playerX, _playerY, 219, 100,
		3, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("DOWN", "아래(수정).bmp", _playerX, _playerY, 224, 130,
		4, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("ATK", "공격.bmp", _playerX, _playerY, 186, 100,
		2, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("ENERGY", "에너지파.bmp", _playerX, _playerY, 742, 130,
		7, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("ONEGIOK", "원기옥(수정).bmp", _playerX, _playerY, 891, 115,
		9, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("GUARD", "막기(수정).bmp", _playerX, _playerY, 201, 100,
		3, 1, true, RGB(255, 0, 255));
	playerimg = IMAGEMANAGER->findImage("IDLE");
	playerimg1 = IMAGEMANAGER->findImage("친구1(기본)");

	playerimg2 = IMAGEMANAGER->findImage("친구2(기본)");


	IMAGEMANAGER->addFrameImage("총알", "플레이어공격.bmp", 29, 16, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("원기옥", "ㅇㄱㅇ.bmp", 650, 650, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("친구총알", "친구총알.bmp", 33, 9, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("파4", "파4.bmp", 1200, 300, 1, 1, true, RGB(255, 0, 255));
	// 총알 생성

	_pb = new Bullet;
	_pb->init("총알", 1000);
	_fb = new Bullet;
	_fb->init("친구총알", 100);
	_pa4 = new Bullet;
	_pa4->init("파4", 100);

	_skill2 = new Bullet;
	_skill2->init("원기옥", 100);

	_pacount =_count = _index = 0;

	
	//limitskill1 = limitskill2 = 0;
	player_life = 3;
	_fadeOut = 0;
	_speed = 7;
	return S_OK;
}

void Player::release()
{
}

void Player::update()
{
	energyPa();
	//플레이어 컨트롤
	playerControll();
	//플레이어 이미지상태
	playerState();
	//총알 업뎃
	_pb->update();
	_fb->update();
	_pa4->update();
	_skill2->update();
	collision();
	_rc = RectMakeCenter(_playerX + playerimg->getFrameWidth() / 2,
		_playerY + playerimg->getFrameHeight() / 2,
		playerimg->getFrameWidth(),
		playerimg->getFrameHeight());

	if (_Isfriend1) {
		_player2X = _playerX;
		_player2Y = _playerY - 100;
	}
	if (_Isfriend2) {
		_player3X = _playerX;
		_player3Y = _playerY + 120;
	}

	limitSkill();


	if (_IsClocking) {
		_ClockingCount++;
		clocking();
		if (_ClockingCount > 300) {

			_IsClocking = false;
		}


	}
	if (!_IsClocking) {
		if (!_IsDead) {
			_fadeOut = 0;
		}
		_speed = 7;
		_ClockingCount = 0;
	}

	if (_IsDead) {
		touchPlayerEffect();
	}
	
}

void Player::render()
{
	//playerimg->frameRender(getMemDC(), _playerX, _playerY, playerimg->getFrameX(), playerimg->getFrameY());
	playerimg->alphaFrameRender(getMemDC(), _playerX, _playerY, playerimg->getFrameX(), playerimg->getFrameY(), _fadeOut);
	_pa4->render();
	_pb->render();
	_fb->render();
	_skill2->render();
	if (_Isfriend1) {
		playerimg1->frameRender(getMemDC(), _player2X, _player2Y, playerimg1->getFrameX(), playerimg1->getFrameY());
	}
	if (_Isfriend2) {
		playerimg2->frameRender(getMemDC(), _player3X, _player3Y, playerimg2->getFrameX(), playerimg2->getFrameY());
	}
	//몬스터 죽이고 폭발다되면 폭발을 지워줌
	for (int i = 0; i < _vexplosin.size(); i++)
	{
		_vexplosin[i]->_explosion->frameRender(getMemDC(), _vexplosin[i]->_explosion->getX(), _vexplosin[i]->_explosion->getY(), _vexplosin[i]->frameX, 0);
		_vexplosin[i]->_timeCount++;
		if (_vexplosin[i]->frameX < _vexplosin[i]->_explosion->getMaxFrameX()&&_vexplosin[i]->_timeCount%5==0)
		{
			_vexplosin[i]->frameX++;
		}
		else if (_vexplosin[i]->frameX == _vexplosin[i]->_explosion->getMaxFrameX())
		{
			_vexplosin.erase(_vexplosin.begin() + i);
		}
	
	}
	
	//Rectangle(getMemDC(), _rc);
}


void Player::playerControll()
{

	_bulletIntervel++;

	//왼쪽이동
	/*if (_playerState != 5) {
		_guardCount = 0;
	}*/
	

		if (KEYMANAGER->isStayKeyDown(VK_LEFT) && _playerX > 0)
		{

		
			_playerX -= _speed;
			if(_playerState != ONEGIOK){
			if (_playerState != ENERGY) {
				if (_playerState != ATK)
					_playerState = BACK;
			}
			}
		}
		if (KEYMANAGER->isOnceKeyUp(VK_LEFT))
		{
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					_playerState = IDLE;
				}
			}
		}


		//오른쪽 이동
		if (KEYMANAGER->isStayKeyDown(VK_RIGHT) && _playerX + playerimg->getFrameWidth() < WINSIZEX)
		{
			_playerX += _speed;
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					if (_playerState != ATK)
						_playerState = FRONT;
				}
			}

		}
		if (KEYMANAGER->isOnceKeyUp(VK_RIGHT))
		{
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					if (_playerState != ATK)
						_playerState = IDLE;
				}
			}
		}
		// 위로
		if (KEYMANAGER->isStayKeyDown(VK_UP) && _playerY > 0)
		{
			_playerY -= _speed;
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					if (_playerState != ATK)
						_playerState = UP;
				}
			}
		}
		if (KEYMANAGER->isOnceKeyUp(VK_UP))
		{
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					if (_playerState != ATK)
						_playerState = IDLE;
				}
			}
		}
		//밑으로
		if (KEYMANAGER->isStayKeyDown(VK_DOWN) && _playerY + playerimg->getFrameHeight() < WINSIZEY)
		{
			_playerY += _speed;
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					if (_playerState != ATK)
						_playerState = DOWN;
				}
			}
		}


		if (KEYMANAGER->isOnceKeyUp(VK_DOWN))
		{
			if (_playerState != ONEGIOK) {
				if (_playerState != ENERGY) {
					if (_playerState != ATK)
						_playerState = IDLE;
				}
			}
		}

	

	// 공격
	if (KEYMANAGER->isStayKeyDown(VK_SPACE)) {
		playerimg1 = IMAGEMANAGER->findImage("친구1(공격)");
		playerimg2 = IMAGEMANAGER->findImage("친구2(공격)");
		if (_playerState != ONEGIOK) {
			if (_playerState != ENERGY) {
				_playerState = ATK;
				if (_bulletIntervel > 10) {
					_pb->bulletFire(_playerX + playerimg->getFrameWidth() + 5,
						_playerY + 30, 0, 10, false, false);
					_pb->bulletFire(_playerX + playerimg->getFrameWidth() + 5,
						_playerY + 30, DO * 10, 10, false, false);
					_pb->bulletFire(_playerX + playerimg->getFrameWidth() + 5,
						_playerY + 30, DO * 350, 10, false, false);

					if (_Isfriend1) {
						_fb->bulletFire(_player2X + playerimg1->getFrameWidth() + 5,
							_player2Y + 30, 0, 15, false, false);
					}

					if (_Isfriend2) {
						_fb->bulletFire(_player3X + playerimg2->getFrameWidth() + 5,
							_player3Y + 30, 0, 15, false, false);
					}


					_bulletIntervel = 0;
				}
			}
		}
	}
	else {
		if (_playerState != ENERGY) {
			playerimg1 = IMAGEMANAGER->findImage("친구1(기본)");
			playerimg2 = IMAGEMANAGER->findImage("친구2(기본)");
		}
	}
	if (KEYMANAGER->isOnceKeyUp(VK_SPACE))
	{
		if (_playerState != ONEGIOK) {
			if (_playerState != ENERGY) {
				_playerState = IDLE;
			}
		}
	}
	//에너지파
	if (!_IsClocking) {

		if (limitskill1) {
			if (KEYMANAGER->isOnceKeyDown('Z'))
			{
				if (_playerState != ONEGIOK) {
					_Ispa = true;

					_playerState = ENERGY;
				}
				limitskill1--;
			}

		}

		//원기옥
		if (limitskill2) {
			if (KEYMANAGER->isOnceKeyDown('X'))
			{
				if (_playerState != ENERGY) {
					_skill2->bulletFire(_playerX + playerimg->getFrameWidth() / 2,
						_playerY - 350, 320, 10, false,false);
					_playerState = ONEGIOK;
				}
				limitskill2--;
			}
		}

		//유체화
		if (limitskill3) {
			if (KEYMANAGER->isOnceKeyDown('V'))
			{

				_IsClocking = true;

				limitskill3--;
			}
		}

		
		
			if (KEYMANAGER->isStayKeyDown('C'))
			{
				
				if (_playerState != ENERGY) {
					if (_playerState != ONEGIOK) {
						if (_playerState != ATK) {
							
								_playerState = GUARD;
							
						}
					}
				}
			}
		
			if (KEYMANAGER->isOnceKeyUp('C')) {
				if (_playerState != ENERGY) {
					if (_playerState != ONEGIOK) {
						if (_playerState != ATK) {
							_playerState = IDLE;

						}
					}
				}

			}
		
	}
}

void Player::playerState()
{
	//_pacount++;
	_count++;
	switch (_playerState)
	{
	case IDLE :
		playerimg= IMAGEMANAGER->findImage("IDLE");
		break;

	case FRONT:
		playerimg= IMAGEMANAGER->findImage("FRONT");

		break;

	case BACK:
		playerimg = IMAGEMANAGER->findImage("BACK");
		playerimg->setFrameX(2);
		break;

	case UP:
		playerimg = IMAGEMANAGER->findImage("UP");
		playerimg->setFrameX(3);
		break;
	case DOWN:
		playerimg = IMAGEMANAGER->findImage("DOWN");
		playerimg->setFrameX(4);
		break;
	case GUARD:
		playerimg = IMAGEMANAGER->findImage("GUARD");
		playerimg->setFrameX(3);
		break;

	case ATK:
		playerimg = IMAGEMANAGER->findImage("ATK");
		playerimg->setFrameX(2);

		break;

	case ENERGY:
		_pacount++;

	
		playerimg = IMAGEMANAGER->findImage("ENERGY");
		
		if (_pacount > 280) {
			_playerState = IDLE;
			//limitskill1--;
			_pacount = 0;
			_index = 0;
			if (_Isfriend1) {
				playerimg1 = IMAGEMANAGER->findImage("친구1(기본)");
			}
			if (_Isfriend2) {
				playerimg2 = IMAGEMANAGER->findImage("친구2(기본)");
			}
		}
		if (_count > 15)
		{
			if (_index < 6)
			{    

				
				_index++;
			}
			else
			{
				

				_index = 6;
				
			}

			_count = 0;
		}


		playerimg->setFrameX(_index);

		break;

	case ONEGIOK:
		playerimg = IMAGEMANAGER->findImage("ONEGIOK");
		if (_index >= 9) {
			_playerState = IDLE;
			_index = 0;
			
		}
		playerimg->setFrameX(_index);


		if (_count > 5) {
			_index++;
			_count = 0;
		}
		break;

		
	
	
	}
}

void Player::energyPa()
{

	if (_Ispa) {

		if (_pacount == 83) {
			if (_Isfriend1) {
				playerimg1 = IMAGEMANAGER->findImage("친구1(에너지파)");
				_pa4->bulletFire(_player2X + playerimg1->getFrameWidth() + 630,
					_player2Y + 30, 0, 0, true,false);
			}
			if (_Isfriend2) {
				playerimg2 = IMAGEMANAGER->findImage("친구2(에너지파)");
				_pa4->bulletFire(_player3X + playerimg2->getFrameWidth() + 630,
					_player3Y + 30, 0, 0, true,false);
			}

			_pa4->bulletFire(_playerX + playerimg->getFrameWidth() + 630,
				_playerY + 30, 0, 0, true, false);
			
			_Ispa = false;
		}
	}
}

void Player::collision()
{
	
	for (int i = 0;i < _pb->getVBullet().size(); i++)
	{
		RECT temp;
		RECT bullet = _pb->getVBullet()[i]->rc;

		for (int j = 0; j < _monsterMG->getVmonster().size(); j++)
		{
			monster* mon = _monsterMG->getVmonster()[j];
			RECT monRc = mon->getRect();
			if (IntersectRect(&temp, &bullet, &monRc))
			{
				mon->setMinHP();
				if (mon->getHP() == 0) 
				{
					Explosion *ins = new Explosion;
					ins->_timeCount = 0;
					ins->_explosion = IMAGEMANAGER->findImage("폭발");
					ins->_explosion->setX(monRc.left);
					ins->_explosion->setY(monRc.top);
					ins->frameX = 0;
					_vexplosin.push_back(ins);

					int type = _monsterMG->getVmonster()[j]->getMonsterIndex();
					if (type == 1) {
						_score += 100;
					}
					else if (type == 2) {
						_score += 300;
					}
					else if (type == 3) {
						_score += 2000;
					}
					else if (type == 4) {
						_score += 10000;
					}
					else if (type == 5) {
						_score += 500;
					}


					_monsterMG->removemonster(j);
					
				}
				_pb->removeBullet(i);
				break;

			}
		}

	}

	for (int i = 0;i < _fb->getVBullet().size(); i++)
	{
		RECT temp;
		RECT bullet = _fb->getVBullet()[i]->rc;

		for (int j = 0; j < _monsterMG->getVmonster().size(); j++)
		{
			monster* mon = _monsterMG->getVmonster()[j];
			RECT monRc = mon->getRect();
			if (IntersectRect(&temp, &bullet, &monRc))
			{
				mon->setMinHP();
				if (mon->getHP() == 0)
				{
					Explosion *ins = new Explosion;
					ins->_timeCount = 0;
					ins->_explosion = IMAGEMANAGER->findImage("폭발");
					ins->_explosion->setX(monRc.left);
					ins->_explosion->setY(monRc.top);
					ins->frameX = 0;
					_vexplosin.push_back(ins);
					int type = _monsterMG->getVmonster()[j]->getMonsterIndex();
						if (type==1) {
							_score += 100;
					    }
						else if (type == 2) {
							_score += 300;
						}
						else if (type == 3) {
							_score += 2000;
						}
						else if (type == 4) {
							_score += 10000;
						}
						else if (type == 5) {
							_score += 500;
						}


					_monsterMG->removemonster(j);
				
					


				}
				_fb->removeBullet(i);
				break;

			}
		}

	}

	for (int i = 0;i < _pa4->getVBullet().size(); i++)
	{
		RECT temp;
		//RECT bullet = _pa4->getVBullet()[i]->rc;

		for (int j = 0; j < _monsterMG->getVmonster().size(); j++)
		{
			monster* mon = _monsterMG->getVmonster()[j];
			RECT monRc = mon->getRect();
			if (IntersectRect(&temp, &_pa4->getVBullet()[i]->rc, &monRc))
			{
				
				if (mon->getRect().bottom > _pa4->getVBullet()[i]->rc.top + 100 &&
					mon->getRect().top < _pa4->getVBullet()[i]->rc.bottom - 100)
				{

					_skill1Damagecount++;
					
					if (_skill1Damagecount > 1) {
						mon->setMinHP();
						_skill1Damagecount = 0;
					}
					
					if (mon->getHP() == 0) {
						Explosion *ins = new Explosion;
						ins->_timeCount = 0;
						ins->_explosion = IMAGEMANAGER->findImage("폭발");
						ins->_explosion->setX(monRc.left);
						ins->_explosion->setY(monRc.top);
						ins->frameX = 0;
						_vexplosin.push_back(ins);
						
						int type = _monsterMG->getVmonster()[j]->getMonsterIndex();
						if (type == 1) {
							_score += 100;
						}
						else if (type == 2) {
							_score += 300;
						}
						else if (type == 3) {
							_score += 2000;
						}
						else if (type == 4) {
							_score += 10000;
						}
						else if (type == 5) {
							_score += 500;
						}

						_monsterMG->removemonster(j);

						
					}
				}
				
				break;

			}
		}

	}



	//for (int i = 0; i < _monsterMG->getVmonster().size(); i++)
	//{
	//	for (int j = 0; j < _pb->getVBullet().size(); j++)
	//	{
	//		RECT temp;
	//		RECT temprect = _pb->getVBullet()[j]->rc;

	//		if (IntersectRect(&temp, &temprect, &_monsterMG->getVmonster()[i]->getRect()))
	//		{

	//			_monsterMG->getVmonster()[i]->setMinHP();
	//			if (_monsterMG->getVmonster()[i]->getHP() == 0) {

	//				Explosion *ins = new Explosion;
	//				ins->_timeCount = 0;
	//				ins->_explosion = IMAGEMANAGER->findImage("폭발");
	//				ins->_explosion->setX(_monsterMG->getVmonster()[i]->getRect().left);
	//				ins->_explosion->setY(_monsterMG->getVmonster()[i]->getRect().top);
	//				ins->frameX = 0;
	//				_vexplosin.push_back(ins);

	//				_monsterMG->removemonster(i);
	//			}
	//			_pb->removeBullet(j);
	//			break;
	//		}

	//	}
	//}
	//	//
		





	/*for (int i = 0; i < _monsterMG->getVmonster().size(); i++)
	{
		for (int j = 0; j < _fb->getVBullet().size(); j++)
		{
			if (_fb->getVBullet().size() <= 0)continue;
			RECT temp;
			RECT temprect = _fb->getVBullet()[j]->rc;
			
			if (IntersectRect(&temp, &temprect, &_monsterMG->getVmonster()[i]->getRect()))
			{
				_monsterMG->getVmonster()[i]->setMinHP();
				if (_monsterMG->getVmonster()[i]->getHP() == 0) {

					Explosion *ins = new Explosion;
					ins->_timeCount = 0;
					ins->_explosion = IMAGEMANAGER->findImage("폭발");
					ins->_explosion->setX(_monsterMG->getVmonster()[i]->getRect().left);
					ins->_explosion->setY(_monsterMG->getVmonster()[i]->getRect().top);
					ins->frameX = 0;
					_vexplosin.push_back(ins);

					_monsterMG->removemonster(i);
					continue;
				}
				_fb->removeBullet(j);

				break;
			}

		}


	}
*/



	//for (int i = 0; i < _monsterMG->getVmonster().size(); i++)
	//{
	//	for (int k = 0; k < _pa4->getVBullet().size(); k++)
	//	{
	//		if (_pa4->getVBullet().size() <= 0)continue;
	//		RECT temp2;
	//		RECT temprect2 = _pa4->getVBullet()[k]->rc;
	//		if (IntersectRect(&temp2, &temprect2, &_monsterMG->getVmonster()[i]->getRect()))
	//		{

	//			if (_monsterMG->getVmonster()[i]->getRect().bottom > temprect2.top + 100 &&
	//				_monsterMG->getVmonster()[i]->getRect().top < temprect2.bottom - 100) {
	//				Explosion *ins = new Explosion;
	//				ins->_timeCount = 0;
	//				ins->_explosion = IMAGEMANAGER->findImage("폭발");
	//				ins->_explosion->setX(_monsterMG->getVmonster()[i]->getRect().left);
	//				ins->_explosion->setY(_monsterMG->getVmonster()[i]->getRect().top);
	//				ins->frameX = 0;
	//				_vexplosin.push_back(ins);
	//				_monsterMG->removemonster(i);
	//				continue;

	//			}
	//		}
	//	}

	//}
		
	

	for (int i = 0; i < _monsterMG->getVmonster().size(); i++)
	{
		for (int q = 0; q < _skill2->getVBullet().size(); q++)
		{
			if (_skill2->getVBullet().size() <= 0)continue;
			RECT temp3;
			RECT temprect3 = _skill2->getVBullet()[q]->rc;
			if (_monsterMG->getVmonster().size() <= 0)continue;
			float startX = (_monsterMG->getVmonster()[i]->getRect().right +
				_monsterMG->getVmonster()[i]->getRect().left) / 2;
			float startY = (_monsterMG->getVmonster()[i]->getRect().top +
				_monsterMG->getVmonster()[i]->getRect().bottom) / 2;
			float endX = (temprect3.left + temprect3.right) / 2;
			float endY = (temprect3.top + temprect3.bottom) / 2;
			float monsterRadius = (_monsterMG->getVmonster()[i]->getRect().bottom -
				_monsterMG->getVmonster()[i]->getRect().top) / 2;
			if (_monsterMG->getVmonster().size() <= 0)continue;
			if (IntersectRect(&temp3, &temprect3, &_monsterMG->getVmonster()[i]->getRect()))
			{

				if (getDistance(startX, startY, endX, endY) < 325 + monsterRadius) {

					_skill1Damagecount++;

					if (_skill1Damagecount > 1) {
						_monsterMG->getVmonster()[i]->setMinHP();
						_skill1Damagecount = 0;
					}


					if (_monsterMG->getVmonster()[i]->getHP() == 0) {
						Explosion *ins = new Explosion;
						ins->_timeCount = 0;
						ins->_explosion = IMAGEMANAGER->findImage("폭발");
						ins->_explosion->setX(_monsterMG->getVmonster()[i]->getRect().left);
						ins->_explosion->setY(_monsterMG->getVmonster()[i]->getRect().top);
						ins->frameX = 0;
						_vexplosin.push_back(ins);

						int type = _monsterMG->getVmonster()[i]->getMonsterIndex();
						if (type == 1) {
							_score += 100;
						}
						else if (type == 2) {
							_score += 300;
						}
						else if (type == 3) {
							_score += 2000;
						}
						else if (type == 4) {
							_score += 10000;
						}
						else if (type == 5) {
							_score += 500;
						}


						_monsterMG->removemonster(i);

						continue;
					}
				}
			}

		}
	}
		//
		
		//

	


	
}

void Player::clocking()
{
	if (_playerState != 8) {
		if (_fadeOut >= 140) _fadeOut = 140;
		_fadeOut += 5;
		_speed = 13;
	}
}

void Player::touchPlayerEffect()
{
	_DeadCount++;

	if (_fadeOut >= 255) _fadeOut = 0;
	if (_DeadCount < 5) {
		_fadeOut += 20;
		_playerX = 100;
		_playerY = WINSIZEY / 2;
	}
	_fadeOut += 20;
	if (_DeadCount > 100) {
		
		_IsDead = false;
		_DeadCount = 0;
	}

}

void Player::limitSkill()
{
	if (limitskill1 > 2) {
		limitskill1 = 2;
	}
	if (limitskill2 >= 2) {
		limitskill2 = 2;
	}
	if (limitskill3 >= 2) {
		limitskill3 = 2;
	}

	if (player_life >= 3) {
		player_life = 3;
	}

	if (player_life <= 0) {
		player_life = 0;
	}
}

