
#include<conio.h>
#include"menuSystem.h"





int main()
{
	
	initgraph(750, 700);
	bool start=false, quit=false, contiune=false;
	ExMessage mousemsg;
	peekmessage(&mousemsg,EX_MOUSE,true);
	setbkcolor(0x576c72);
	CreateMainMenu(start, contiune, quit, mousemsg);
	closegraph();
	return 0;
	
}