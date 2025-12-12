#include "stdafx.h"
#include "UIManager.h"


UIManager::UIManager()
{
}


UIManager::~UIManager()
{
}

HRESULT UIManager::init()
{
	
	
	_UIheart=IMAGEMANAGER->addFrameImage("목숨(UI)", "목숨(UI).bmp", 36, 31, 1, 1, true, RGB(255, 0, 255));
	_UIenergy = IMAGEMANAGER->addFrameImage("에너지파(UI)", "에너지파(UI).bmp", 30, 30, 1, 1, true, RGB(255, 0, 255));
	_UIone = IMAGEMANAGER->addFrameImage("원기옥(UI)", "원기옥(UI).bmp", 30, 30, 1, 1, true, RGB(255, 0, 255));
	_UI0 = IMAGEMANAGER->addFrameImage("00", "0.bmp", 40, 30, 1, 1, true, RGB(255, 0, 255));
	_UI1 = IMAGEMANAGER->addFrameImage("11", "1.bmp", 32, 30, 1, 1, true, RGB(255, 0, 255));
	_UI2 = IMAGEMANAGER->addFrameImage("22", "2.bmp", 40, 30, 1, 1, true, RGB(255, 0, 255));
	_UIcloaking = IMAGEMANAGER->addFrameImage("유체화(UI)", "유체화(아이템).bmp", 30, 30, 1, 1, true, RGB(255, 0, 255));
	return S_OK;
}

void UIManager::release()
{
}

void UIManager::update()
{
	
	

}

void UIManager::render()
{
	//목숨에 따른 이미지
	switch (_heart)
	{
	case 1:
		_UIheart->frameRender(getMemDC(), 0, 0, _UIheart->getFrameX(), _UIheart->getFrameY());
		break;
	case 2:
		_UIheart->frameRender(getMemDC(), 0, 0, _UIheart->getFrameX(), _UIheart->getFrameY());
		_UIheart->frameRender(getMemDC(), 40, 0, _UIheart->getFrameX(), _UIheart->getFrameY());
		break;
	case 3:
		_UIheart->frameRender(getMemDC(), 0, 0, _UIheart->getFrameX(), _UIheart->getFrameY());
		_UIheart->frameRender(getMemDC(), 40, 0, _UIheart->getFrameX(), _UIheart->getFrameY());
		_UIheart->frameRender(getMemDC(), 80, 0, _UIheart->getFrameX(), _UIheart->getFrameY());
		break;
	}

	switch (_skill1)
	{
	case 0:
		_UIenergy->frameRender(getMemDC(), 0, WINSIZEY - 30, _UIenergy->getFrameX(), _UIenergy->getFrameY());
		_UI0->frameRender(getMemDC(), 35, WINSIZEY - 30, _UI0->getFrameX(), _UI0->getFrameY());
		break;
	case 1:
		_UIenergy->frameRender(getMemDC(), 0, WINSIZEY - 30, _UIenergy->getFrameX(), _UIenergy->getFrameY());
		_UI1->frameRender(getMemDC(), 35, WINSIZEY - 30, _UI1->getFrameX(), _UI1->getFrameY());
		break;
	case 2:
		_UIenergy->frameRender(getMemDC(), 0, WINSIZEY - 30, _UIenergy->getFrameX(), _UIenergy->getFrameY());
		_UI2->frameRender(getMemDC(), 35, WINSIZEY - 30, _UI2->getFrameX(), _UI2->getFrameY());
	}

	switch (_skill2)
	{
	case 0:
		_UIone->frameRender(getMemDC(), 100, WINSIZEY - 30, _UIone->getFrameX(), _UIone->getFrameY());
		_UI0->frameRender(getMemDC(), 135, WINSIZEY - 30, _UI0->getFrameX(), _UI0->getFrameY());
		break;
	case 1:
		_UIone->frameRender(getMemDC(), 100, WINSIZEY - 30, _UIone->getFrameX(), _UIone->getFrameY());
		_UI1->frameRender(getMemDC(), 135, WINSIZEY - 30, _UI1->getFrameX(), _UI1->getFrameY());
		break;
	case 2:
		_UIone->frameRender(getMemDC(), 100, WINSIZEY - 30, _UIone->getFrameX(), _UIone->getFrameY());
		_UI2->frameRender(getMemDC(), 135, WINSIZEY - 30, _UI2->getFrameX(), _UI2->getFrameY());
	
	}

	switch (_skill3)
	{
	case 0:
		_UIcloaking->frameRender(getMemDC(), 200, WINSIZEY - 30, _UIcloaking->getFrameX(), _UIcloaking->getFrameY());
		_UI0->frameRender(getMemDC(), 235, WINSIZEY - 30, _UI0->getFrameX(), _UI0->getFrameY());
		break;
	case 1:
		_UIcloaking->frameRender(getMemDC(), 200, WINSIZEY - 30, _UIcloaking->getFrameX(), _UIcloaking->getFrameY());
		_UI1->frameRender(getMemDC(), 235, WINSIZEY - 30, _UI1->getFrameX(), _UI1->getFrameY());
		break;
	case 2:
		_UIcloaking->frameRender(getMemDC(), 200, WINSIZEY - 30, _UIcloaking->getFrameX(), _UIcloaking->getFrameY());
		_UI2->frameRender(getMemDC(), 235, WINSIZEY - 30, _UI2->getFrameX(), _UI2->getFrameY());

	}

}
