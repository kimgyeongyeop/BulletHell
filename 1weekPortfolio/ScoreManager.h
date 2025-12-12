#pragma once
#include "gameNode.h"
#include "Player.h"
#include <vector>

class Player;

class ScoreManager
{
private:
	Player* _pm;
	image* ins ;
	
	vector<int> _playerScore;
public:
	HRESULT init();
	vector<int> changeVectorFromInt(int num, vector<int> count);
	ScoreManager() {};
	~ScoreManager() {};
	void settingNumber(vector<int> _playerScore, float xPosition, float yPosition);
	void update();
	void render();
	void setPlayerManagerMemoryAddressLink(Player* pm) { _pm = pm; }
};

