#pragma once
#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include"GameLifeCycleMain.h"

struct CheckBox {
    int x, y;           // 位置
    int length; 
    int width;// 大小
    bool isChecked=false;     // 是否选中
    const char* text;   // 文本
};


void drawCheckBox(CheckBox& cb);
bool isCheckBoxClicked(CheckBox& cb, ExMessage msg);//判断选项框有没有被单击
bool isCheckBoxSelected(CheckBox& cb, ExMessage msg);//判断选项框有没有被鼠标选中，即鼠标是否在所选区域内
void CreateMainMenu(bool &start,bool &contiune,bool &quit,ExMessage msg);//创建主菜单的方法内部调用
void CreateOnGameMenu(bool& backtoGame, bool& quit);//创建游戏按esc后的选项菜单
void CreateReferrence();//创建怪物图鉴



