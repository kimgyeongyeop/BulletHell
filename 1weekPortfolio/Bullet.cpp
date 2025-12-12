#include "stdafx.h"
#include "Bullet.h"


Bullet::Bullet()
{
}


Bullet::~Bullet()
{
}

HRESULT Bullet::init(const char * imageName, int bulletMax)
{
	_imageName = imageName;
	_bulletMax = bulletMax;
	_pacount = 0;

	return S_OK;
}

void Bullet::release()
{
}

void Bullet::update()
{
	bulletMove();
	

	for (_viBullet = _vBullet.begin(); _viBullet != _vBullet.end(); ++_viBullet)
	{
		if ((*_viBullet)->Bosscheck)
		(*_viBullet)->angle += 0.1f;

	}


}

void Bullet::render()
{
	for (_viBullet = _vBullet.begin(); _viBullet != _vBullet.end(); ++_viBullet)
	{
		(*_viBullet)->bulletImage->frameRender(getMemDC(), (*_viBullet)->rc.left, (*_viBullet)->rc.top);
	}

	/*char str[128];
	sprintf_s(str, "%d", _pacount);
	TextOut(getMemDC(), 50, 50, str, strlen(str));*/
}

void Bullet::bulletFire(float x, float y, float angle, float speed, bool cheak, bool boss)
{
	if (_bulletMax < _vBullet.size()) return;
	
	_myBullet = BULLETPOOL->getObject();
	_myBullet->bulletImage = IMAGEMANAGER->findImage(_imageName);
	_myBullet->x = _myBullet->fireX = x;
	_myBullet->y = _myBullet->fireY = y;
	_myBullet->angle = angle;
	_myBullet->speed = speed;
	_myBullet->check = cheak;
	_myBullet->rc = RectMakeCenter(_myBullet->x, _myBullet->y,
		_myBullet->bulletImage->getWidth(),
		_myBullet->bulletImage->getHeight());
	
	if(_myBullet->check)
		_myBullet->_starttime = 0;
	//_pacount = 0;

	if (boss) {
		_myBullet->setCheck(boss);
	}
	else
	{
		_myBullet->Bosscheck = false;
	}
	_vBullet.push_back(_myBullet);
}

void Bullet::bulletMove()
{

	for (_viBullet = _vBullet.begin(); _viBullet != _vBullet.end();)
	{
		(*_viBullet)->x += cosf((*_viBullet)->angle) * (*_viBullet)->speed;
		(*_viBullet)->y += -sinf((*_viBullet)->angle) * (*_viBullet)->speed;

		(*_viBullet)->rc = RectMakeCenter((*_viBullet)->x, (*_viBullet)->y,
			(*_viBullet)->bulletImage->getWidth(),
			(*_viBullet)->bulletImage->getHeight());

		_pacount++;
		
		if ((*_viBullet)->check) 
		{
			if (KEYMANAGER->isStayKeyDown(VK_LEFT) &&750 < (*_viBullet)->x)
			{
				(*_viBullet)->x -= 7;
			}
			if (KEYMANAGER->isStayKeyDown(VK_RIGHT) && WINSIZEX+5 > (*_viBullet)->x-(*_viBullet)->bulletImage->getWidth()/2)
			{
				(*_viBullet)->x += 7;
			}
			if (KEYMANAGER->isStayKeyDown(VK_DOWN) && (*_viBullet)->y < WINSIZEY-90)
			{
				(*_viBullet)->y += 7;
			}
			if (KEYMANAGER->isStayKeyDown(VK_UP) && (*_viBullet)->y > 30)
			{
				(*_viBullet)->y -= 7;
			}

			if ((*_viBullet)->_starttime>= 150)
			{
					//(*_viBullet)->x
					//BULLETPOOL->returnObject((*_viBullet));
					_viBullet = _vBullet.erase(_viBullet);

					_pacount = 0;
				
			}
			else 
			{
				(*_viBullet)->_starttime++;
				++_viBullet;
			}
		}
		else 
		{
			if ((*_viBullet)->x - (*_viBullet)->bulletImage->getWidth() > WINSIZEX ||
				(*_viBullet)->x + (*_viBullet)->bulletImage->getWidth() < 0 ||
				(*_viBullet)->y + (*_viBullet)->bulletImage->getHeight() < 0 ||
				(*_viBullet)->y - (*_viBullet)->bulletImage->getHeight() > WINSIZEY
				)
			{
				BULLETPOOL->returnObject((*_viBullet));
				_viBullet = _vBullet.erase(_viBullet);

			}
			else ++_viBullet;
		}
	
		
	
		
	}


}

void Bullet::removeBullet(int arrNum)
{
	_vBullet.erase(_vBullet.begin() + arrNum);
}

void Bullet::setStartMove()
{

	for (_viBullet = _vBullet.begin(); _viBullet != _vBullet.end(); ++_viBullet)
	{
		
		(*_viBullet)->Bosscheck = false;

	}

}
