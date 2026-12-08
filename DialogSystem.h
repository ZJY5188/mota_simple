#pragma once
#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include"GameLifeCycleMain.h"


struct Dialog
{
	IMAGE head;//对话框的图像
	 char*text;//对话框的文本内容
};




void MerchantConversation(CHero*hero);//商人的对话事件，内部已经封装好了对话内容，并且将触发购买物品的系统
void CreateDialogBox(Dialog log);//创建对话框的方法，传入结构体Dialog
void fakePrincessConversation();//fake公主的对话内容
void JackConversation();