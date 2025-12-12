#include "stdafx.h"
#include "mainboo.h"


mainboo::mainboo()
{
}


mainboo::~mainboo()
{
}

HRESULT mainboo::init()
{

	return S_OK;
}

HRESULT mainboo::init(const char * imageName, POINT position)
{
	_monsterindex = 2;
	_currentFrameX = _currentFrameY = 0;
	_count = _fireCount = 0;

	_imageName = IMAGEMANAGER->findImage(imageName);



	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 8;
	_HP = 5;
	return S_OK;
}

void mainboo::release()
{
}

void mainboo::update()
{
	_count++;

	if (_count % 70 == 0)
	{

		if (_currentFrameX >= _imageName->getMaxFrameX())
		{

			_currentFrameX = -1;

		}
		

		_currentFrameX++;
		_imageName->setFrameX(_currentFrameX);

		_count = 0;
	}
	move();
	bulletCountFire();
}

void mainboo::render()
{
	draw();
}

void mainboo::move()
{

	_rc.left -= cosf(_angle) * _speed;
	_rc.top -= -sinf(_angle) * _speed;
	_rc.right -= cosf(_angle) * _speed;
	_rc.bottom -= -sinf(_angle) * _speed;
	
	if (_movecheak) {
		if (WINSIZEX > _rc.right) {
			_angle += 0.01f;
		}
		if (WINSIZEX /2 > _rc.right){
		
		}
	}
	if (!_movecheak) {
		if (WINSIZEX > _rc.right) {
			_angle -= 0.01f;
		}
		if (WINSIZEX / 2 > _rc.right){
			
		}

	}
	
}

void mainboo::draw()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

bool mainboo::bulletCountFire()
{
	if (_currentFrameX == _imageName->getMaxFrameX())
	{
		if (WINSIZEX > _rc.left) {
			_fireCount++;
			if (_fireCount % 70 == 0)
			{
				return true;
				_fireCount = 0;

			}

		}
	}
	return false;
}
