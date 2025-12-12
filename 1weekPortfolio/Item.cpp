#include "stdafx.h"
#include "Item.h"


Item::Item()
{
}


Item::~Item()
{
}

HRESULT Item::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	return S_OK;
}

void Item::release()
{
}

void Item::update()
{
}

void Item::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item::move()
{
}

bool Item::ItemCountRespone()
{
	return false;
}
