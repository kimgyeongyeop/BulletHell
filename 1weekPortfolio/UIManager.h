#pragma once
#include"gameNode.h"


class UIManager : public gameNode
{

private:
	int _heart;
	int _skill1;
	int _skill2;
	int _skill3;
	image* _UIheart;
	image* _UIenergy;
	image* _UIone;
	image* _UIcloaking;
	image* _UI0;
	image* _UI1;
	image* _UI2;
public:
	UIManager();
	~UIManager();

	 HRESULT init();
	 void release();
	 void update();
	 void render();

	 void setheart(int num) { _heart = num; }
	 void setskill1(int num) { _skill1 = num; }
	 void setskill2(int num) { _skill2 = num; }
	 void setskill3(int num) { _skill3 = num; }
};

