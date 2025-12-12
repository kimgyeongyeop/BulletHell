#pragma once
#include "Item.h"
class Item6 : public Item
{
private:
	int _framecount;
public:
	Item6();
	~Item6();
	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual RECT getRect() { return _rc; }
	virtual bool ItemCountRespone();
	virtual int getType() { return _type; }
};

