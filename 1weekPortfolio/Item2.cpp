 #include "stdafx.h"
#include "Item2.h"


Item2::Item2()
{
}


Item2::~Item2()
{
}

HRESULT Item2::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	_type = 2;
	return S_OK;
}

void Item2::release()
{
}

void Item2::update()
{
	move();
}

void Item2::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item2::move()
{
	_rc.top += _speed;
	_rc.bottom += _speed;
}

bool Item2::ItemCountRespone()
{
	return false;
}
