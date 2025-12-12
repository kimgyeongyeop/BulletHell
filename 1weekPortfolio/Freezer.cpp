#include "stdafx.h"
#include "Freezer.h"


Freezer::Freezer()
{
}


Freezer::~Freezer()
{
}

HRESULT Freezer::init()
{
	return S_OK;
}

HRESULT Freezer::init(const char * imageName, POINT position)
{
	_monsterindex = 3;
	_currentFrameX = _currentFrameY = 0;
	_count = _fireCount = 0;

	_imageName = IMAGEMANAGER->findImage(imageName);



	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 7;
	_HP = 1; //60
	return S_OK;
}

void Freezer::release()
{
}

void Freezer::update()
{
	_count++;

	if (_count % 10 == 0)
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

void Freezer::render()
{
	draw();
}

void Freezer::move()
{
	_rc.left -= cosf(_angle) * _speed;
	_rc.top -= -sinf(_angle) * _speed;
	_rc.right -= cosf(_angle) * _speed;
	_rc.bottom -= -sinf(_angle) * _speed;
	if (_rc.left < WINSIZEX / 2+200) {
		_speed = 0;
	}
}

void Freezer::draw()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

bool Freezer::bulletCountFire()
{
	//_fireCount++;
	if (WINSIZEX > _rc.left) {
		

			return true;

		}
	
	
}



