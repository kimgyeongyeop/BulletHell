#include "stdafx.h"
#include "ItemManager.h"

 

ItemManager::ItemManager()
{
}



ItemManager::~ItemManager()
{
}

HRESULT ItemManager::init()
{
	IMAGEMANAGER->addFrameImage("하트(아이템)", "하트(아이템).bmp", 0, 0, 70, 70, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("에너지파(아이템)", "에너지파(아이템).bmp", 0, 0, 45, 30, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("원기옥(아이템)", "원기옥(아이템).bmp", 0, 0, 40, 40, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("유체화(아이템)", "유체화(아이템).bmp", 0, 0, 30, 30, 1, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("부하1(아이템)", "부하1(아이템).bmp", 0, 0, 100, 70, 2, 1, true, RGB(255, 0, 255));
	IMAGEMANAGER->addFrameImage("부하2(아이템)", "부하2(아이템).bmp", 0, 0, 100, 70, 2, 1, true, RGB(255, 0, 255));
	return S_OK;
}

void ItemManager::release()
{
}

void ItemManager::update()
{
	for (_viItem = _vItem.begin(); _viItem != _vItem.end(); ++_viItem)
	{
		(*_viItem)->update();
	}
}

void ItemManager::render()
{
	for (_viItem = _vItem.begin(); _viItem != _vItem.end(); ++_viItem)
	{
		(*_viItem)->render();
	}

}

void ItemManager::monsterBulletFire()
{
}

void ItemManager::setItem()
{
	for (int i = 0; i < 3;i++) {
		Item1* Iheart;
		Iheart = new Item1;
		Item2* Ienergy;
		Ienergy = new Item2;
		Item3* Ione;
		Ione = new Item3;
		Item4* cloaking;
		cloaking = new Item4;
		Item5* Ifriend1;
		Ifriend1 = new Item5;
		Item6* Ifriend2;
		Ifriend2 = new Item6;

		Iheart->init("하트(아이템)", PointMake(WINSIZEX/2+200, -1500-i*3000));
		Ienergy->init("에너지파(아이템)", PointMake(WINSIZEX / 2-100, -600 - i * 5000));
		Ione->init("원기옥(아이템)", PointMake(WINSIZEX / 2-300, -600-i*5000));
		cloaking->init("유체화(아이템)", PointMake(WINSIZEX / 2+100, -500-i*4000));
		Ifriend1->init("부하1(아이템)", PointMake(WINSIZEX / 2-20, -400 - i * 4000));
		Ifriend2->init("부하2(아이템)", PointMake(WINSIZEX / 2+50, -300 - i * 2000));
		_vItem.push_back(Iheart);
		_vItem.push_back(Ienergy);
		_vItem.push_back(Ione);
		_vItem.push_back(cloaking);
		_vItem.push_back(Ifriend1);
		_vItem.push_back(Ifriend2);
	}
}

void ItemManager::removeItem(int arrNum)
{
	_vItem.erase(_vItem.begin() + arrNum);
}
