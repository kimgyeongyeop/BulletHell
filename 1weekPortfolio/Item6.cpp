#include "stdafx.h"
#include "Item6.h"


Item6::Item6()
{
}


Item6::~Item6()
{
}

HRESULT Item6::init(const char * imageName, POINT position)
{
	_imageName = IMAGEMANAGER->findImage(imageName);
	_currentFrameX = _currentFrameY = 0;
	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_angle = 0;
	_speed = 3;
	_framecount = 0;
	_type = 6;
	return S_OK;
}

void Item6::release()
{
}

void Item6::update()
{
	_framecount++;
	if (_framecount % 15 == 0) {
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

void Item6::render()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

void Item6::move()
{
	_rc.top += _speed;
	_rc.bottom += _speed;
}

bool Item6::ItemCountRespone()
{
	return false;
}
