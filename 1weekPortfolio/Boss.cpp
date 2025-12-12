#include "stdafx.h"
#include "Boss.h"


Boss::Boss()
{
}


Boss::~Boss()
{
}

HRESULT Boss::init()
{
	return S_OK;
}

HRESULT Boss::init(const char * imageName, POINT position)
{
	_monsterindex = 4;
	_currentFrameX = _currentFrameY = 0;
	_count = _fireCount = 0;

	_imageName = IMAGEMANAGER->findImage(imageName);
	Yspeed = 3;
	Xspeed = 1;
	_speed = 8;
	_HP = 500;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	return S_OK;
}

void Boss::release()
{
}

void Boss::update()
{
	cout << _HP << endl;
	_count++;
	_fireCount++;

	if (500 >= _HP && _HP > 300) {
		if (_count % 10 == 0)
		{
			
			if (_currentFrameX >= _imageName->getMaxFrameX())
			{
				_imageName = IMAGEMANAGER->addFrameImage("브로리", "브로리.bmp", 0, 0, 154, 219, 1, 1, true, RGB(255, 0, 255));
				_currentFrameX = _imageName->getMaxFrameX() -1;
		
			//	_imageName = IMAGEMANAGER->addFrameImage("브로리발악", "브로리발악.bmp", 0, 0, 1376, 221, 8, 1, true, RGB(255, 0, 255));
			}


			_currentFrameX++;
			_imageName->setFrameX(_currentFrameX);

			_count = 0;
		}
	}


	if (300 >= _HP && _HP > 150) {
		_imageName = IMAGEMANAGER->addFrameImage("브로리공격", "브로리공격.bmp", 0, 0, 1026, 194, 6, 1, true, RGB(255, 0, 255));
		if (_count % 10 == 0)
		{

			if (_currentFrameX >= _imageName->getMaxFrameX())
			{

				_currentFrameX = - 1;

			}


			_currentFrameX++;
			_imageName->setFrameX(_currentFrameX);

			_count = 0;
		}
	}

	if (150 >= _HP && _HP > 0) {
		_imageName = IMAGEMANAGER->addFrameImage("브로리발악", "브로리발악.bmp", 0, 0, 1376, 221, 8, 1, true, RGB(255, 0, 255));
		if (_count % 10 == 0)
		{

			if (_currentFrameX >= _imageName->getMaxFrameX())
			{

				_currentFrameX = _imageName->getMaxFrameX() -1;

			}


			_currentFrameX++;
			_imageName->setFrameX(_currentFrameX);

			_count = 0;
		}


	}

	move();
	bulletCountFire();
}

void Boss::render()
{
	draw();
}

void Boss::move()
{
	if (500 >= _HP && _HP > 300) {
		if (WINSIZEX / 2 + 100 < _rc.left) {
			_rc.left -= cosf(_angle) * _speed;
			_rc.top -= -sinf(_angle) * _speed;
			_rc.right -= cosf(_angle) * _speed;
			_rc.bottom -= -sinf(_angle) * _speed;
		}
	}

	if (300 >= _HP && _HP > 150) {
		
		
		_rc.top -=  _speed;
		_rc.bottom -= _speed;

		if (_rc.top <= 0) {
			_speed*=-1;
		}
		if (_rc.bottom >= WINSIZEY) {
			_speed*=-1;
		}


	}

	if (150 >= _HP && _HP > 0) {

		_rc = RectMakeCenter(WINSIZEX/2+100, WINSIZEY / 2,
			_imageName->getFrameWidth(), _imageName->getFrameHeight());
		_rc.left -= cosf(_angle) * _speed;
		_rc.top -= -sinf(_angle) * _speed;
		_rc.right -= cosf(_angle)* _speed;
		_rc.bottom -= -sinf(_angle) * _speed;
		_angle += 10;
		if (0 >= _rc.top) {
			_speed *= -1;
		}
		if (WINSIZEY <= _rc.bottom) {
			_speed *= -1;
		}
		if (0 >= _rc.left) {
			_speed *= -1;
		}
		if (WINSIZEX >= _rc.right) {
			_speed *= -1;
		}



	}
}

void Boss::draw()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

bool Boss::bulletCountFire()
{
	if (500 >= _HP && _HP > 300) {
		if (_fireCount % 30 == 0)
		{
			return true;
			_fireCount = 0;
		}
	}

	if (300 >= _HP && _HP > 150) {
		if (_currentFrameX == _imageName->getMaxFrameX() - 1) {
			if (_fireCount % 10 == 0)
			{

				return true;
				_fireCount = 0;
			}
		}
	}

	if (150 >= _HP && _HP > 0) {
		if (_currentFrameX == _imageName->getMaxFrameX())
		{
			if (_fireCount % 20 == 0)
			{
				return true;
				_fireCount = 0;
			}
		}
	}


	return false;
}
