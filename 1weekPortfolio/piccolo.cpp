#include "stdafx.h"
#include "piccolo.h"


piccolo::piccolo()
{
}


piccolo::~piccolo()
{
}

HRESULT piccolo::init()
{
	return S_OK;
}

HRESULT piccolo::init(const char * imageName, POINT position)
{
	_monsterindex = 1;
	_currentFrameX = _currentFrameY = 0;
	_count = _fireCount = 0;

	_imageName = IMAGEMANAGER->findImage(imageName);

	

	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_speed = 5;
	_angle = DO * 0;
	_moveCount = 0;
	_HP = 3;
	return S_OK;

}

void piccolo::release()
{

}

void piccolo::update()
{
	_count++;

	if (_count % 30 == 0)
	{
		
		if (_currentFrameX >= _imageName->getMaxFrameX()) 
		{
			
			_currentFrameX = -1;
			
		}
		/*if (_currentFrameX >= _imageName->getMaxFrameX()) {
			bulletGo = true;
		}
		else {
			bulletGo = false;
		}*/
		
		_currentFrameX++;
		_imageName->setFrameX(_currentFrameX);
		
		_count = 0;
	}
	move();
	bulletCountFire();
}

void piccolo::render()
{
	draw();
}

void piccolo::move()
{
	
	_rc.left -= cosf(_angle) * _speed;
	_rc.top -= -sinf(_angle) * _speed;
	_rc.right -= cosf(_angle) * _speed;
	_rc.bottom -= -sinf(_angle) * _speed;
	
	if (_rc.left < WINSIZEX) {
		
		a++;
		if (a == 1) {
			_angle = DO*-50;
		}
		_moveCount++;
		
		

		if (_moveCount < 60) {
			_angle += 0.03;

		}
		if (_moveCount < 120 && _moveCount>60) {

			_angle -= 0.03;

		}
		if (_moveCount > 120)
			_moveCount = 0;
	}
}

void piccolo::draw()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

bool piccolo::bulletCountFire()
{
	

	if (WINSIZEX > _rc.left && WINSIZEX / 2 + 100 < _rc.right) {
		if (_currentFrameX == _imageName->getMaxFrameX())
		{
			if (WINSIZEX > _rc.left) {
				_fireCount++;
				if (_fireCount % 20 == 0)
				{
					return true;
					_fireCount = 0;

				}

			}
		}
	}
	return false;
}
