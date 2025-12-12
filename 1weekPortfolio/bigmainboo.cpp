#include "stdafx.h"
#include "bigmainboo.h"


bigmainboo::bigmainboo()
{
}


bigmainboo::~bigmainboo()
{
}

HRESULT bigmainboo::init()
{

	return S_OK;
}

HRESULT bigmainboo::init(const char * imageName, POINT position)
{
	_monsterindex = 5;
	_currentFrameX = _currentFrameY = 0;
	_count = _fireCount = 0;

	_imageName = IMAGEMANAGER->findImage(imageName);



	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 5;
	_HP = 5;
	
	return S_OK;
}

void bigmainboo::release()
{
}

void bigmainboo::update()
{
	_count++;

	if (_count % 10 == 0)
	{

		if (_currentFrameX >= _imageName->getMaxFrameX())
		{
			if (_count % 8 == 0) {
				
			}
			
			_currentFrameX = -1;

			 


			

		}


		_currentFrameX++;
		_imageName->setFrameX(_currentFrameX);

		_count = 0;
	}


	move();
}

void bigmainboo::render()
{
	draw();
}

void bigmainboo::move()
{

	_rc.left -= cosf(_angle) * _speed;
	_rc.top -= -sinf(_angle) * _speed;
	_rc.right -= cosf(_angle) * _speed;
	_rc.bottom -= -sinf(_angle) * _speed;

	
}

void bigmainboo::draw()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

bool bigmainboo::bulletCountFire()
{
	/*if (WINSIZEX > _rc.left) {
		_fireCount++;
		if (_fireCount % 30 == 0)
		{

			_fireCount = 0;
*/
	
	if (_currentFrameX == _imageName->getMaxFrameX())
{
	if (WINSIZEX > _rc.left) {
		_fireCount++;
		if (_fireCount % 10 == 0)
		{
			return true;
			_fireCount = 0;

		}
	
	}
}
return false;
}