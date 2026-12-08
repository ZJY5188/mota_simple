#pragma once
#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include"GameLifeCycleMain.h"

struct Goods
{   
	char* name;
	int price;
	bool isbought;
};//商品结构体的基本信息要素


void createShopMenu(Goods g1,Goods g2,Goods g3,CHero *hero);//创建商店界面的方法，位置为底部ui处










