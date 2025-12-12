#include "stdafx.h"
#include "monster.h"


monster::monster()
{
}


monster::~monster()
{
}

HRESULT monster::init()
{
	return S_OK;
}

HRESULT monster::init(const char * imageName, POINT position)
{
	_currentFrameX = _currentFrameY = 0;
	_count = _fireCount = 0;

	_imageName = IMAGEMANAGER->findImage(imageName);

	_rndFireCount = RND->getFromIntTo(1, 1000);

	_rc = RectMakeCenter(position.x, position.y,
		_imageName->getFrameWidth(), _imageName->getFrameHeight());
	_HP = 5;
	return S_OK;
}

void monster::release()
{
}

void monster::update()
{
}

void monster::render()
{
	draw();
}

void monster::move()
{
}

void monster::draw()
{
	_imageName->frameRender(getMemDC(), _rc.left, _rc.top, _currentFrameX, _currentFrameY);
}

bool monster::bulletCountFire()
{
	return false;
}


