#include<conio.h>////_getch()
#include"Hero.h"
#include"Map.h"
#include"GameMap.h"
#include"GameLifeCycleMain.h"
#include"menuSystem.h"


void drawCheckBox(CheckBox& cb) {
    // 绘制外框
    rectangle(cb.x, cb.y, cb.x + cb.length, cb.y + cb.width);

    // 绘制文本
    outtextxy(cb.x + (cb.length-textwidth(cb.text))/2, cb.y + (cb.width - textheight(cb.text)) / 2, cb.text);
}

bool isCheckBoxClicked(CheckBox& cb, ExMessage msg) {
    return msg.x >= cb.x && msg.x <= cb.x + cb.length &&
        msg.y >= cb.y && msg.y <= cb.y + cb.width &&
        msg.message == WM_LBUTTONDOWN;
}//检测有没有被点击

bool isCheckBoxSelected(CheckBox& cb, ExMessage msg)
{

    return msg.x >= cb.x && msg.x <= cb.x + cb.length &&
        msg.y >= cb.y && msg.y <= cb.y + cb.width;
}//检测鼠标有没有悬浮在选项框上



void CreateMainMenu(bool& start,bool& contiune,bool &quit,ExMessage msg)
{
    IMAGE menu;
    loadimage(&menu, "res/menu.png");
    bool referrence=false;
    
    start = false;contiune = false;quit = false;//为了安全先初始化;
    CheckBox NewGameBox;
    NewGameBox.x = 300;
    NewGameBox.y = 250;
    NewGameBox.length = 160;
    NewGameBox.width = 32;
    NewGameBox.text = "New Game";
    CheckBox ContiuneGameBox = { 300,314,160,32,false,"Continue Game" };
    CheckBox QuitGameBox = { 300,452,160,32,false,"Quit Game" };//初始化选项框结构体
    CheckBox monsterReferrenceBox{ 300,378,160,32,false ,"Referrence" };
    bool isStopMenu = false;
    while (!isStopMenu) {
        peekmessage(&msg,EX_MOUSE,true);
        putimage(0, 0, 750, 700, &menu, 0, 0);
        if (isCheckBoxSelected(NewGameBox, msg))
        {

           //no yet
            
        }
        start = isCheckBoxClicked(NewGameBox, msg);
        contiune = isCheckBoxClicked(ContiuneGameBox, msg);
        quit = isCheckBoxClicked(QuitGameBox, msg);//判断对应选项框有没有被单击，触发不同的逻辑
        referrence = isCheckBoxClicked(monsterReferrenceBox, msg);
        msg.x = 0;//不太优雅的重置了msg中的信息
        if (start == true )
        {
            cleardevice();
            NewGameRun();
            flushmessage(EX_MOUSE);
            start = false;//重置之前的选择，回到主菜单
            
        }
        if (contiune)
        {
            cleardevice();
            LoadGame();
            contiune = false;
            flushmessage(EX_MOUSE);
        }
        if (quit) {

            cleardevice();
            isStopMenu = true;


         }

        if (referrence)
        {
            cleardevice;

            CreateReferrence();
            referrence = false;




        }


    }

    cleardevice();
    






}

void CreateOnGameMenu(bool& backtoGame, bool& quit)
{
    IMAGE OnGameMenu(300,250);
    SetWorkingImage(&OnGameMenu);
    line(0, 0, 300, 0);
    line(0, 0, 0, 300);
    line(300, 300, 300, 0);
    line(300, 300, 0, 300);
    setlinecolor(YELLOW);
    setfillcolor(708090);
    CheckBox backBox = { 50+225,50+150,200,50,false,"Back to Game" };
    CheckBox QuitToMenuBox = { 50+225,132+150,200,50,false,"Quit to Menu" };
    bool isStopOnGameMenu = false;
    
    SetWorkingImage();
    putimage(225,150,300,300,&OnGameMenu,0,0);
    ExMessage msg;
        while (!isStopOnGameMenu)
    {
        peekmessage(&msg, EX_MOUSE);
        drawCheckBox(backBox);
        drawCheckBox(QuitToMenuBox);
        backtoGame = isCheckBoxClicked(backBox, msg);
        quit = isCheckBoxClicked(QuitToMenuBox, msg);
        if (backtoGame == true )
        {    
            
             flushmessage();
            isStopOnGameMenu = true;


        }

        if (quit == true)
        {
            
            flushmessage();
            isStopOnGameMenu = true;
            


        }



    }

 }


void CreateReferrence()
{
    cleardevice();
    ExMessage msg;
    bool isStop = false;
    IMAGE Ref;
    loadimage(&Ref, "res/referrence.png");
    putimage(0, 0, 750, 700, &Ref, 32, 32);
    while (!isStop)
    {
        peekmessage(&msg, EX_KEY);
        if (msg.vkcode == 27)
        {

            isStop = true;

        }



     }
    flushmessage;
    cleardevice;

}
