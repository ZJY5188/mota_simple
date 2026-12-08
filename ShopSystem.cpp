#include"ShopSystem.h"
#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include"GameLifeCycleMain.h"
#include"menuSystem.h"


void createShopMenu(Goods g1, Goods g2, Goods g3, CHero* hero)
{
	IMAGE Key;

	loadimage(&Key, "res/key.png");
	IMAGE downgui;
	loadimage(&downgui, "res/downgui.png");
	IMAGE Box(576, 124);
	SetWorkingImage(&Box);
	putimage(0, 0, 576, 124, &downgui, 0, 0);
	putimage(40, 25, 64, 64, &Key, 0, 0);
	putimage(40 + 160, 25, 64, 64, &Key, 56, 0);
	putimage(40 + 320, 25, 64, 64, &Key, 114, 0);
	
	SetWorkingImage();
	putimage(0, 576, 576, 124, &Box, 0, 0);
	CheckBox good1 = { 32,90 + 576,64,20,false,"$10" };
	CheckBox good2 = { 194,90 + 576,64,20,false,"$10" };
	CheckBox good3 = { 354,90 + 576,64,20,false,"$10" };//这里的10指代显示的价格，应该与Goods 中的物品价格对应
	CheckBox quit = { 480,  50 + 576,  64  ,32,false,"quit" };
	drawCheckBox(good1);
	drawCheckBox(good2);
	drawCheckBox(good3);
	drawCheckBox(quit);
	ExMessage msg;
	peekmessage(&msg, EX_MOUSE, true);
	bool stop = false;
	while (!stop)
	{
		peekmessage(&msg, EX_MOUSE, true);
		if (isCheckBoxClicked(good1, msg))
		{
			if (hero->GetGold() >= g1.price)
			{
				hero->addGold(-g1.price);
				hero->addYellowKey(1);
			}
		}
		if (isCheckBoxClicked(good2, msg))
		{

			if (hero->GetGold() >= g2.price)
			{
				hero->addGold(-g2.price);
				hero->addBlueKey(1);
			}



		}

		if (isCheckBoxClicked(good3, msg))
		{

			if (hero->GetGold() >= g3.price)
			{
				hero->addGold(-g3.price);
				hero->addRedKey(1);
			}

		}

		if (isCheckBoxClicked(quit, msg))
		{
			stop = true;
		}


	}
	putimage(0, 576, 576, 124, &downgui, 0, 0);
		
	
}