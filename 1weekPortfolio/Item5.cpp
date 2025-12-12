#include "stdafx.h"
#include "Item5.h"


Item5::Item5()
{
}


Item5::~Item5()
{
}

HRESULT Item5::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	_type = 5;
	_framecount = 0;
	return S_OK;
}

void Item5::release()
{
}

void Item5::update()
{
	_framecount++;
	if(_framecount%15==0){
	if (_currentFrameX >= _imageName->getMaxFrameX())
	{

		_currentFrameX = -1;
	}
	
	_currentFrameX++;
	_imageName->setFrameX(_currentFrameX);

	_framecount = 0;
	}

	
	move();
}

void Item5::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item5::move()
{
	_rc.top += _speed;
	_rc.bottom += _speed;
}

bool Item5::ItemCountRespone()
{
	return false;
}
