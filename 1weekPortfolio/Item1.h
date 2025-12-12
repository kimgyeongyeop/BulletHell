#pragma once
#include "Item.h"
class Item1 : public Item
{
public:
	Item1();
	~Item1();

	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual RECT getRect() { return _rc; }
	virtual bool ItemCountRespone();
	virtual int getType() { return _type; }
};

