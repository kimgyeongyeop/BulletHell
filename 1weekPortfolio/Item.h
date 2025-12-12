#pragma once
#include "gameNode.h"

class Item : public gameNode
{
protected:
	int _type;
	int _index;
	image* _imageName;
	float _speed;
	float _angle;
	RECT _rc;

	int _currentFrameX;		
	int _currentFrameY;

public:
	Item();
	virtual ~Item();

	virtual HRESULT init(const char* imageName, POINT position);
	virtual void release();
	virtual void update();
	virtual void render();
	virtual void move();
	virtual RECT getRect() { return _rc; }
	virtual bool ItemCountRespone();
	virtual int getType() { return _type; }
};

