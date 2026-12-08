#include"DialogSystem.h"
#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include"GameLifeCycleMain.h"
#include"ShopSystem.h"
void CreateDialogBox(Dialog log)
{
	IMAGE downgui;//创建对话框的ui
	loadimage(&downgui, "res/downgui.png");//加载ui
	IMAGE Box(576,124);//对话框对象
	SetWorkingImage(&Box);//把操作对象设置为对话框
	setbkcolor(0x576c72);//字体的背景颜色设置
	putimage(0, 0, 576, 124, &downgui, 0, 0);
	
	putimage(18, 15, 80, 100, &log.head, 0, 0);
	
	outtextxy(120, 40, log.text);
	SetWorkingImage();
	putimage(0, 576, 576, 124, &Box, 0, 0);
	ExMessage next;
	
	bool stop=false;
	while (!stop)
	{
		peekmessage(&next, EX_MOUSE);
		if(next.message==WM_LBUTTONDOWN)
		{
			stop = true;
		}
	}
	putimage(0, 576, 576, 124, &downgui, 0, 0);
	
}



void MerchantConversation(CHero*hero)
{
	Dialog M1;
	Dialog M2;
	
	M1.text = "请问要买东西吗";
	M2.text = "我今天只卖钥匙";
	loadimage(&M1.head, "res/npc1.png");
	loadimage(&M2.head, "res/npc1.png");
	CreateDialogBox(M1);
	CreateDialogBox(M2);
	Goods yellowkey = { "yellow key",10,false };
	Goods bluekey = { "blue key",10,false };
	Goods redkey = { "red key",10,false };
	createShopMenu(yellowkey,bluekey,redkey,hero);




}



void fakePrincessConversation()
{
	Dialog fakePrincess[3];
	fakePrincess[0].text = "嗯。。。。。";
	fakePrincess[1].text = "谢谢你英雄，为了感谢你。。。。";
	fakePrincess[2].text = "你就永远长眠在这里吧";
	loadimage(&fakePrincess[0].head, "res/fake prisncess face1.png");
	loadimage(&fakePrincess[1].head, "res/fake prisncess face1.png");
	loadimage(&fakePrincess[2].head, "res/fake prisncess face2.png");
		for (int i = 0;i < 3;i++)
		{
			CreateDialogBox(fakePrincess[i]);
	    }
	

}



void JackConversation()
{  
	Dialog jack[4];
	jack[0].text = "你最好小心一点";
	jack[1].text = "这里的魔王十分狡猾";
	jack[2].text = "其拥有一把剧毒的魔剑，十分厉害";
	jack[3].text = "没人见过魔王的样子，也许你应该上楼去看看";
	for (int i = 0;i < 4;i++)
	{
		loadimage(&jack[i].head, "res/jack face.png");


	}

	for (int i = 0;i < 4;i++)
	{
		CreateDialogBox(jack[i]);
	}






}