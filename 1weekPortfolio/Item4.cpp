#include "stdafx.h"
#include "Item4.h"


Item4::Item4()
{
}


Item4::~Item4()
{
}

HRESULT Item4::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	_type = 4;
	return S_OK;
}

void Item4::release()
{
}

void Item4::update()
{
	move();
}

void Item4::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item4::move()
{
	_rc.top += _speed;
	_rc.bottom += _speed;
}

bool Item4::ItemCountRespone()
{
	return false;
}
