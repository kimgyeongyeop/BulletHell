#include "stdafx.h"
#include "playGround.h"


playGround::playGround()
{
}


playGround::~playGround()
{
}

//초기화는 여기다 해라!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
HRESULT playGround::init()
{
	gameNode::init(true);
	IMAGEMANAGER->addImage("스코어", "스코어.bmp", 200, 42, true, RGB(255, 0, 255));
	IMAGEMANAGER->addImage("배경", "background.bmp", WINSIZEX, WINSIZEY, true, RGB(255, 0, 255));
	IMAGEMANAGER->addImage("시작배경", "시작배경.bmp", WINSIZEX, WINSIZEY, true, RGB(255, 0, 255));
	IMAGEMANAGER->addImage("시작버튼2", "s2.bmp", 422, 152, true, RGB(255, 0, 255));
	_StartButton = IMAGEMANAGER->addImage("시작버튼1", "s1.bmp", 422, 152, true, RGB(255, 0, 255));
	_backgoroundloopX = _backgoroundloopY = 0;
	
	_player = new Player;
	_player->init();
	_ui = new UIManager;
	_ui->init();
	_monsterMG = new monsterManager;
	_monsterMG->init();

	_ItemMG = new ItemManager;
	_ItemMG->init();
	
	_scoreui = new ScoreManager;
	_scoreui->init();

	_scoreui->setPlayerManagerMemoryAddressLink(_player);



	_player->setMemoryAddressLink(_monsterMG);
	_monsterMG->setPlayerMemoryAddressLink(_player);
	_monsterMG->setMinion();
	_ItemMG->setItem();
	_gameStart = false;
	return S_OK;
}

//메모리 해제는 여기다 해라!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
void playGround::release()
{
	gameNode::release();

	
}

//연산은 여기다 해라!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
void playGround::update()
{
	gameNode::update();


	if (_gameStart) {
		_player->update();
		_monsterMG->update();
		_ItemMG->update();
		_ui->update();

		if (_monsterMG->getVmonster().size() == 0) {
			_monsterMG->setBoss();
		}
		//생성할 때 getObject();
		//bullet = new Bullet;
		//bullet = BULLETPOOL->getObject();

		//없앨 때 returnObject(객체);
		//BULLETPOOL->returnObject(bullet);


		_backgoroundloopX += 5;

		ItemCollison();
		_ui->setheart(_player->getLife());
		_ui->setskill1(_player->getSkill1());
		_ui->setskill2(_player->getSkill2());
		_ui->setskill3(_player->getSkill3());




		_scoreui->update();
	}

	if (!_gameStart) {
		startRC =RectMake(0, WINSIZEY - 180, _StartButton->getWidth(), _StartButton->getHeight());

		if (PtInRect(&startRC, _ptMouse))
		{
			_StartButton = IMAGEMANAGER->findImage("시작버튼2");
			if (KEYMANAGER->isStayKeyDown(VK_LBUTTON)) {

				_StartButton = IMAGEMANAGER->findImage("시작버튼2");

			}
			

			if (KEYMANAGER->isOnceKeyUp(VK_LBUTTON)) {
				_gameStart = true;
			}
		}
		else {
			_StartButton = IMAGEMANAGER->findImage("시작버튼1");

		}
	}


}

//여기다 그려라!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
void playGround::render()
{
	PatBlt(getMemDC(), 0, 0, WINSIZEX, WINSIZEY, WHITENESS);
	//==================================================


	if (_gameStart) {

		RECT rc = RectMake(0, 0, WINSIZEX, WINSIZEY);
		IMAGEMANAGER->findImage("배경")->loopRender(
			getMemDC(),
			&rc,
			_backgoroundloopX,
			_backgoroundloopY
		);
		_player->render();
		_monsterMG->render();
		_ItemMG->render();
		IMAGEMANAGER->render("스코어", getMemDC(), 0, 40);
		_ui->render();
		_scoreui->render();
	}





	if (!_gameStart) {
		IMAGEMANAGER->render("시작배경", getMemDC(), 0, 0);
		_StartButton->render(getMemDC(), 0, WINSIZEY - 180);
		//Rectangle(getMemDC(), startRC);
	
	}

	//===================================================
	//딱 말했다
	_backBuffer->render(getHDC(), 0, 0);
}





void playGround::ItemCollison()
{
	for (int i = 0; i < _ItemMG->getVItem().size(); i++)
	{
		RECT temp;
		RECT temprect = _ItemMG->getVItem()[i]->getRect();
		if (IntersectRect(&temp, &temprect, &_player->getRect())){
			if (_ItemMG->getVItem()[i]->getType() == 1) {
				_player->setPlusLife();
			}
			if (_ItemMG->getVItem()[i]->getType() == 2) {
				_player->setlimitskill1();
			}

			if (_ItemMG->getVItem()[i]->getType() == 3) {
				_player->setlimitskill2();
			}
			if (_ItemMG->getVItem()[i]->getType() == 4) {
				_player->setlimitskill3();
			}
			if (_ItemMG->getVItem()[i]->getType() == 5) {

				_player->setfriend1(true);
			}
			if (_ItemMG->getVItem()[i]->getType() == 6) {

				_player->setfriend2(true);
			}
			_ItemMG->removeItem(i);

		}

	}
}
