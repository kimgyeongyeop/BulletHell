#include "stdafx.h"
#include "Item1.h"


Item1::Item1()
{
}


Item1::~Item1()
{
}

HRESULT Item1::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	_type = 1;
	return S_OK;
}

void Item1::release()
{
}

void Item1::update()
{
	move();
}

void Item1::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item1::move()
{
	_rc.top += _speed;
	_rc.bottom += _speed;
}

bool Item1::ItemCountRespone()
{
	return false;
}
