#include"GameLifeCycleMain.h"
#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include<memory>
#include"menuSystem.h"
using namespace std;

void NewGameRun() {

	bool quit = false;
	bool back = false;
	cleardevice();//清空之前的菜单界面
	ExMessage msg;
	Mapdata mapdata;
	CGameMap map;
	IMAGE gui;
	loadimage(&gui, "res/gui.png");
	putimage(576, 0, 174, 700, &gui, 0, 0);
	loadimage(&gui, "res/downgui.png");
	putimage(0, 576, 576, 124, &gui, 0, 0);


	for (int i = 1;i <= 5;i++)
	{
		//读取mapdata中的二维数组
		switch (i)
		{
		case 1:map.InitMap(mapdata.map1);map.SaveMap("mapSave/1.map");break;
		case 2:map.InitMap(mapdata.map2);map.SaveMap("mapSave/2.map");break;
		case 3:map.InitMap(mapdata.map3);map.SaveMap("mapSave/3.map");break;
		case 4:map.InitMap(mapdata.map4);map.SaveMap("mapSave/4.map");break;
		case 5:map.InitMap(mapdata.map5);map.SaveMap("mapSave/5.map");break;
		}
		
	}//初始化地图文件并保存
	map.loadMap("mapSave/1.map");
	CHero hero;
	hero.HeroInit("Njupter", map);
	

	//outtextxy(32 * 21, 32 * 2, L"012");
	while (!quit)
	{   
		
		map.DrawMap(hero);
		hero.levelup();//检测经验并决定是否实现英雄等级与数值提升
		Sleep(50);//改善性能开销
		if (peekmessage(&msg, EX_KEY))
		{
			if (msg.message == WM_KEYDOWN)
			{
				hero.HeroMove(map, msg);
			}

			if (msg.vkcode == 27)
			{
				map.SaveCurrentMap(hero);
				hero.SavaHeroData("HeroData/heroIntData" );
				hero.isMoving = 0;
				CreateOnGameMenu(back,quit);
				
				if (back == true&&hero.GetHp()>0) { hero.isMoving = 1; back = false; }
					//这里应该插入选项界面是否返回主菜单or退出游戏or继续游戏
				

			}//按esc键会自动保存当前的地图数据
		}


	
		if (hero.isUpFloor||hero.isDownFloor)
		{
			
			switch (hero.floor)
			{
			case 1:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) { hero.floor++;
				map.loadMap("mapSave/2.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/1.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;
				
			case 2:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/3.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/1.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;
			case 3:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/4.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/2.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;

			case 4:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/5.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/3.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;

			case 5:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/5.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/4.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;
				


			
            
            
			}
		}
		
		flushmessage();//清空消息缓冲区

		}
	flushmessage(EX_MOUSE);
	cleardevice();

	}




//下面开始为加载游戏的循环代码

void LoadGame()
{
	bool quit=false;
	bool back = false;


	cleardevice();//清空之前的菜单界面
	ExMessage msg;
	Mapdata mapdata;
	CGameMap map;
	CHero hero;
	IMAGE gui;
	loadimage(&gui, "res/gui.png");
	putimage(576, 0, 174, 700, &gui, 0, 0);
	loadimage(&gui, "res/downgui.png");
	putimage(0, 576, 576, 124, &gui, 0, 0);

	
	hero.LoadHeroData("HeroData/heroIntData");
	hero.setName("Njupter");
	char path[30] = {};
	sprintf(path, "mapSave/%d.map", hero.floor);
	map.loadMap(path);
	hero.HeroSwitchFloor(map);//初始化hero在已经加载的地图中的坐标
	while (!quit)
	{
		
		map.DrawMap(hero);//核心绘图实现
		hero.levelup();//
		Sleep(50);//改善性能开销
		if (peekmessage(&msg, EX_KEY))
		{

			if (msg.message == WM_KEYDOWN)
			{
				hero.HeroMove(map, msg);
			}

			if (msg.vkcode == 27)
			{
				char path[14];
				sprintf(path, "mapSave/%d.map", hero.floor);
				map.SaveMap(path);
				hero.SavaHeroData("HeroData/heroIntData");
				hero.isMoving = 0;
				CreateOnGameMenu(back, quit);
				
				if (back == true) { hero.isMoving = 1; back = false; }
				//这里插入选项界面是否返回主菜单or退出游戏or继续游戏
			}//按esc键会自动保存当前的地图数据




		}

		if (hero.isUpFloor || hero.isDownFloor)
		{

			switch (hero.floor)
			{
			case 1:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/2.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/1.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;

			case 2:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/3.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/1.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;
			case 3:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/4.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/2.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;

			case 4:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/5.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/3.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;

			case 5:map.SaveCurrentMap(hero);
				if (hero.isUpFloor) {
					hero.floor++;
					map.loadMap("mapSave/5.map"); hero.HeroSwitchFloor(map);hero.isUpFloor = false;
				}
				if (hero.isDownFloor) {
					hero.floor--;
					map.loadMap("mapSave/4.map");hero.HeroSwitchFloor(map);hero.isDownFloor = false;
				}break;

			}
		}

		
    }
	flushmessage(EX_MOUSE);
	cleardevice();

}


























	
	
	

