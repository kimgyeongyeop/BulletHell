#pragma once
#include "gameNode.h"
#include "Item1.h"
#include "Item2.h"
#include "Item3.h"
#include "Item4.h"
#include "Item5.h"
#include "Item6.h"
#include <vector>
class ItemManager : public gameNode
{

private:
	vector<Item*>           _vItem;
	vector<Item*>::iterator _viItem;

public:
	ItemManager();
	~ItemManager();

	HRESULT init();
	void release();
	void update();
	void render();
	void monsterBulletFire();
	void setItem();
	void removeItem(int arrNum);

	vector<Item*> getVItem() { return _vItem; }
	vector<Item*>::iterator getViItem() { return _viItem; }
};

