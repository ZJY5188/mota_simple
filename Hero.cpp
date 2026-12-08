#include"Hero.h"
#include<conio.h>
#include"Monster.h"
#include"DialogSystem.h"
//#include"RedMonster.h"
void CHero::HeroInit(char name[20], CGameMap& gamemap)
{
	strcpy(m_Name, name);
	m_Lv = 1;
	 m_Hp= m_MaxHp = m_Lv * 100;
	 floor = 1;
	m_Att = m_Lv * 10;
	m_Def = m_Lv * 10;
	m_Exp =0;
	m_BlueKey = 0;
	m_RedKey = 0;
	m_YellowKey = 0;
	floor = 1;
	m_Gold = 0;
	isMoving = 1;

	////初始化玩家坐标
	for (int i = 0; i < 18; i++)
	{
		for (int j = 0; j < 18; j++)
		{
			if (9 == gamemap.GetMap()[i][j])
			{
				m_PosX = i;
				m_PosY = j;
				return;
			}
		}
	}
	

}



void CHero::HeroSwitchFloor(CGameMap& gamemap)
{
	for (int i = 0; i < 18; i++)
	{
		for (int j = 0; j < 18; j++)
		{
			if (9 == gamemap.GetMap()[i][j])
			{
				m_PosX = i;
				m_PosY = j;
				return;
			}
		}
	}




}

void CHero::HeroMove(CGameMap&gamemap, ExMessage msg)
{
	
	int OffSetX = 0, OffSetY = 0;
	  if (isMoving) {
		  
		  switch (msg.vkcode)
		  {
		  case 's':
		  case 'S':
			  OffSetY = 1;
			  faceDirection = 0;
			  faceDirection2 = 0;Sleep(50);
			  break;
		  case 'w':
		  case 'W':
			  OffSetY = -1;
			  faceDirection = 3;
			  faceDirection2 = 0;Sleep(50);
			  break;
		  case 'd':
		  case 'D':
			  OffSetX = 1;
			  faceDirection = 2;
			  faceDirection2 = 2;Sleep(50);
			  break;
		  case 'a':
		  case 'A':
			  OffSetX = -1;
			  faceDirection = 0;
			  faceDirection2 = 2;Sleep(50);
			  break;
		  case 'r':
		  case 'R':
		  default:
			  Sleep(50);
			  break;

		  }
		  }
		if (0 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			//修改地图的数据
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			//修改玩家的坐标
			m_PosX += OffSetX;
			m_PosY += OffSetY;
		}
		else if (2 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{

			//修改地图的数据
			
			
			
			//修改玩家自己的层数;
			isUpFloor = true;//可以修改层数的开关打开
			Sleep(200);
			switch (floor+1)
			{
			case 1:outtextxy(32 * 1, 32 * 19, "    当前层数：1     ");break;
			case 2:outtextxy(32 * 1, 32 * 19, "    当前层数：2      ");break;
			case 3:outtextxy(32 * 1, 32 * 19, "    当前层数：3      ");break;
			case 4:outtextxy(32 * 1, 32 * 19, "    当前层数：4      ");break;
			case 5:outtextxy(32 * 1, 32 * 19, "    当前层数：5      ");break;//显示楼层
			}


		}
		else if (3 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			
			isDownFloor = true;
			Sleep(200);
			switch (floor-1)
			{

			case 1:outtextxy(32 * 1, 32 * 19, "    当前层数：1     ");break;
			case 2:outtextxy(32 * 1, 32 * 19, "    当前层数：2      ");break;
			case 3:outtextxy(32 * 1, 32 * 19, "    当前层数：3      ");break;
			case 4:outtextxy(32 * 1, 32 * 19, "    当前层数：4      ");break;
			case 5:outtextxy(32 * 1, 32 * 19, "    当前层数：5      ");break;//显示楼层
			}




		}



		else if (4 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			|| 5 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			|| 6 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			|| 7 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			|| 43== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			|| 44== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			|| 45== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			||47== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			||48== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			||49== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			||46== gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]
			)
		{
			// 实现战斗的逻辑
			char path[40] = {};
			sprintf(path, "monsters/%d.monster", gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY]);
			if (HeroFight(path,gamemap))
			{
				IMAGE dead;
				loadimage(&dead, "res/img.jpg");
				putimage(32 * (m_PosX+OffSetX), 32 * (m_PosY+OffSetY), 32, 32, &dead, 32 * 9, 32 * 14);
				Sleep(100);
				outtextxy(32 * 1, 32 * 19, "                                                                      " );
				outtextxy(32 * 19, 32 * 8, "                                                       ");
				//修改地图的数据
				gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
				gamemap.GetMap()[m_PosX][m_PosY] = 0;
				//修改玩家的坐标
				m_PosX += OffSetX;
				m_PosY += OffSetY;
			}

		}



		else if (14 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			//修改玩家的坐标
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			m_RedKey += 1;
		}
		else if (15 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			//修改玩家的坐标
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			m_BlueKey += 1;
			/*char *m=intToWchar(m_BlueKey);
			outtextxy(32 * 18 + 32 * 3, 32 * 2, *m);*/
		}
		else if (16 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			//修改玩家的坐标
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			m_YellowKey += 1;
		}
		else if (24 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			if ((m_Hp + 100) > m_MaxHp)
				m_Hp = m_MaxHp;
			else
			{
				m_Hp += 100;
			}
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			m_PosX += OffSetX;
			m_PosY += OffSetY;

		}
		else if (25 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			if ((m_Exp + 20) >= 100)
			{
				m_Lv += 1;
				m_Exp = 0;
				m_Att += 10;
				m_Def += 10;
			}
			else
			{
				m_Exp += 20;
			}

		}
		else if (26 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			m_Def += 2;
		}
		else if (27 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			m_Att += 5;
			m_Def += 2;
		}
		else if (28 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
			gamemap.GetMap()[m_PosX][m_PosY] = 0;
			m_PosX += OffSetX;
			m_PosY += OffSetY;
			m_Att += 1;
			m_Def += 4;
		}
		else if (34 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			if (0 != m_RedKey)
			{
				gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
				gamemap.GetMap()[m_PosX][m_PosY] = 0;
				//修改玩家的坐标
				m_PosX += OffSetX;
				m_PosY += OffSetY;
				m_RedKey -= 1;
			}

		}
		else if (35 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			if (0 != m_BlueKey)
			{
				gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
				gamemap.GetMap()[m_PosX][m_PosY] = 0;
				//修改玩家的坐标
				m_PosX += OffSetX;
				m_PosY += OffSetY;
				m_BlueKey -= 1;
			}

		}
		else if (36 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			if (0 != m_YellowKey)
			{
				gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY] = 9;
				gamemap.GetMap()[m_PosX][m_PosY] = 0;
				//修改玩家的坐标
				m_PosX += OffSetX;
				m_PosY += OffSetY;
				m_YellowKey -= 1;
			}

		}


		else if (38 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			isMoving = 0;
			MerchantConversation(this);
			isMoving = 1;


		}


		else if (40 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			isMoving = 0;
			JackConversation();
			isMoving = 1;

			}

		else if (41 == gamemap.GetMap()[m_PosX + OffSetX][m_PosY + OffSetY])
		{
			isMoving = 0;
			fakePrincessConversation();
			setDead(gamemap);
			outtextxy(32 * 1, 32 * 19, "你被？的毒剑杀死了");



		}



	}



bool CHero::HeroFight(char *path, CGameMap& gamemap)
{
	CMonster redmonster(path);
	//这个指针指向那个new的对象啊

	while (true)
	{
		outtextxy(32 * 1, 32 * 19, m_Name);
		outtextxy(32 * 3, 32 * 19, "PK");
		outtextxy(32 * 4, 32 * 19, redmonster.GetName());
		//outtextxy(32 * 22, 32 * 8, redmonster.intToWchar(redmonster.GetDef()));
		//outtextxy(32 * 22 + 32 * 15, redmonster.intToWchar(redmonster.GetDef()));
		//outtextxy(32 * 19, 32 * 8, "Bog攻击了：" + redmonster.intToWchar(redmonster.GetDef()));
		//cout << m_Name << "攻击了" << monster.GetName() << "," << monster.GetName() << "失去了" << m_Att - monster.GetDef() << endl;
		////////////英雄攻击
		if (redmonster.GetHp() - (m_Att - redmonster.GetDef()) <= 0)
		{
			m_Exp += redmonster.GetExp();
			
			redmonster.SetHp(0);
			
			
			outtextxy(32 * 1, 32 * 20, "怪物死亡：");
			Sleep(500);
			outtextxy(32 * 1, 32 * 20, "                                                                       ");
			

			return true;
		}
		else
		{   
			redmonster.SetHp(redmonster.GetHp() - (m_Att - redmonster.GetDef()));
			outtextxy(32 * 1, 32 * 20, "怪物被攻击：");
			Sleep(500);
			outtextxy(32 * 1, 32 * 20, "                                                                      ");
		}

		/////怪物攻击/////////
		if (m_Hp - (redmonster.GetAtt() - m_Def) <= 0)
		{
			setDead(gamemap);//调用设置角色死亡的函数，使角色消失
			outtextxy(32 * 1, 32 * 20, "英雄死亡：");
			Sleep(500);
			outtextxy(32 * 1, 32 *20, "                                             ");
			return false;
		}


		if (redmonster.GetDef() >= m_Att && redmonster.GetAtt() <= m_Def)
		{
			
			outtextxy(32 * 1, 32 * 20, "双方无法战斗：");
			return false;


		}
		else
		{
			if (redmonster.GetAtt() - m_Def > 0)
			{
				m_Hp -= redmonster.GetAtt() - m_Def;
				outtextxy(32 * 1, 32 * 20, "英雄被攻击丢失血量");
				outtextxy(32 * 22, 32 * 2, "                                                        ");
				//char *hp = intToWchar(redmonster.GetAtt() - m_Def);
				outtextxy(32 * 9, 32 * 20, intToWchar(redmonster.GetAtt() - m_Def));


				Sleep(1000);
				outtextxy(32 * 1, 32 * 20, "                                                                                     ")
					;
			}

			if (redmonster.GetAtt() - m_Def <= 0)
			{
				outtextxy(32 * 1, 32 * 20, "对方未击穿你的护甲");
				Sleep(300);
				outtextxy(32 * 22, 32 * 2, "                                                                                  ");
				outtextxy(32 * 1, 32 * 20, "                                                                                     ")
					;



			}




		}
	}
	

	return true;
}
void CHero::Heal(int x)
{

	m_Hp += x;

}



void CHero::Hurt(int x)
{

	m_Hp -= x;



}


void CHero::addDefence(int defence)
{

	m_Def += defence;
}
void CHero::addAttack(int attack)
{

	m_Att += attack;


}


void CHero::addExp(int exp)
{

	m_Exp += exp;

}

void CHero::addGold(int gold)
{
	m_Gold += gold;

}

void CHero::addRedKey(int red)
{

	m_RedKey += red;
}

void CHero::addBlueKey(int blue)
{

	m_BlueKey += blue;

}

void CHero::addYellowKey(int yellow)
{

	m_YellowKey += yellow;
}


void CHero::levelup()
{    
	if (m_Exp != 0 && m_Exp >= 80)
	{
		m_Lv++;
		m_Att +=  10;
		m_Def +=  10;
		m_Exp = 0;
		m_Gold += 20;
	 }
	

}




boolean CHero::Teleport(int x,int y, CGameMap& gamemap)
{
	if (gamemap.GetMap()[x][y] == 0)
	{
		m_PosX = x;
		m_PosY = y;

		return true;
	}
	else return false;

}
boolean CHero::Teleport(int x, int y, int floor, CGameMap& gamemap)
{  
	char path[10] = {};
	sprintf(path, "%d.map", floor);

	FILE *file = fopen(path,"rb");
	int tempMap[18][18];
	fread(tempMap, sizeof(tempMap), 1, file);
	fclose(file);

	if (tempMap[x][y] == 0)
	{
		m_PosX = x;
		m_PosY = y;

		CHero::floor = floor;
		return true;
	}


	return false;




}


void CHero::setName(char name[20])
{

	strcpy(m_Name, name);
}





void CHero::setDead(CGameMap& gamemap)
{
	m_Hp = 0;
	isMoving = 0;//无法让玩家继续移动
	gamemap.GetMap()[m_PosX][m_PosY] = 0;
}



char* CHero::intToWchar(int xNum)
{
	static char str[4] = "";
	sprintf(str, "%d", xNum);
	/*
	static wchar_t *wide = new wchar_t[10];
	int len = MultiByteToWideChar(0, 0, str, -1, NULL, 0);
	MultiByteToWideChar(0, 0, str, -1, wide, len);*/
	/*return wide;*/
	return str;
}


void CHero::SavaHeroData(char* Path)
{   
	int a[14];
	a[0] = m_Lv;
	a[1] = m_BlueKey;
	a[2] = m_PosX;
	a[3] = m_Hp;
	a[4] = m_RedKey;
	a[5] = m_YellowKey;
	a[6] = m_Exp;
	a[7] = m_Gold;
	a[8] = m_Att;
	a[9] = m_Def;
	a[10] = floor;
	a[11] = faceDirection;
	a[12] = faceDirection2;
	a[13] = isMoving;
	FILE *file = fopen(Path, "wb");
	fwrite(a,sizeof(a),1,file);                    //如何实现序列化存储hero的数据是个难题
	fclose(file);


}



void CHero::LoadHeroData(char* path)
{
	int a[14];

	FILE* file = fopen(path, "rb");
	fread(a, sizeof(a), 1, file);
	  m_Lv=a[0];
	  m_BlueKey = a[1];
      m_PosX = a[2];
	 m_Hp = a[3];
	 m_RedKey = a[4];
	 m_YellowKey = a[5];
	 m_Exp = a[6];
	 m_Gold = a[7];
	 m_Att = a[8];
	 m_Def = a[9];
	 floor = a[10];
	 faceDirection = a[11];
	 faceDirection2 = a[12];
	 isMoving = a[13];
	 fclose(file);

}