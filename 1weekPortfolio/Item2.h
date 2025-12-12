#pragma once
#include "Item.h"
class Item2 : public Item
{
public:
	Item2();
	~Item2();
	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual RECT getRect() { return _rc; }
	virtual bool ItemCountRespone();
	virtual int getType() { return _type; }
};

