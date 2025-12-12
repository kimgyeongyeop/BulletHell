#include "stdafx.h"
#include "Item3.h"


Item3::Item3()
{
}


Item3::~Item3()
{
}

HRESULT Item3::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	_type = 3;
	return S_OK;
}

void Item3::release()
{
}

void Item3::update()
{
	move();
}

void Item3::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item3::move()
{
	_rc.top += _speed;
	_rc.bottom += _speed;
}

bool Item3::ItemCountRespone()
{
	return false;
}
