#include"GameMap.h"
#include"Hero.h"
#include<stdlib.h>
#include<stdio.h>
#include<graphics.h>
//#include <iostream>
#include<conio.h>
#include<memory>
using namespace std;
//#include"Hero.h"


void CGameMap::SaveCurrentMap(CHero hero)
{
	char path[30] = {};
	sprintf(path, "mapSave/%d.map", hero.floor);
	SaveMap(path);

};

void CGameMap::SaveMap(char* path)
{
	FILE* pFile = fopen(path, "wb");
	fwrite(m_Map, sizeof(m_Map), 1, pFile);
	fclose(pFile);
}

void CGameMap::loadMap(char* path)
{
	FILE* pFile = fopen(path, "rb");
	fread(m_Map, sizeof(m_Map), 1, pFile);
	fclose(pFile);


}
void  CGameMap::InitMap(char *path)
{
	//loadimage(&img, "res/img.jpg");
	//读取地图数据中的文件
	FILE *pFile = fopen(path, "rb");
	fread(m_Map, sizeof(m_Map), 1, pFile);
	fclose(pFile);

	
}

void CGameMap::DrawMap(CHero hero)
{
	
	
	loadimage(&img, "res/img.jpg");
	for (int i = 0; i < 18; i++)
	{
		for (int j = 0; j < 18; j++)
		{
			switch (m_Map[i][j])
			{
			case 0:////背景墙
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 8, 32 * 16);
				break;
			case 1:///阻隔墙
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 0, 32 * 16);
				break;
			case 2:///上台阶
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 3, 32 * 16);
				break;
			case 3:///下台阶
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 2, 32 * 16);
				break;
			case 4:
				///怪物蓝小球
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 1, 32 * 0);
				break;
			case 5:
				////怪物红小球
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * (2), 32 * 0);
				break;
			case 6:
				////怪物蝙蝠
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 6, 32 * 0);
				break;
			case 7://///僵尸
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 0, 32 * 1);
				break;
			case 9:///英雄
				putimage
				(32 * i, 32 * j, 32, 32, &img, 32 * 6+hero.faceDirection*32,
					32 * 6+hero.faceDirection2*32);
				break;

			case 14:////红钥匙
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 5, 32 * 14);
				break;
			case 15:////蓝钥匙
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 4, 32 * 14);
				break;
			case 16:////黄钥匙
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 3, 32 * 14);
				break;
			case 24://红药水
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 3, 32 * 13);
				break;
			case 25://蓝药水
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 4, 32 * 13);
				break;
			case 26:///黄药水
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 5, 32 * 13);
				break;
			case 27:///刀
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 6, 32 * 12);
				break;
			case 28:///盾
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 6, 32 * 13);
				break;

			case 34:///红色的门
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 8, 32 * 15);
				break;
			case 35:///蓝色的门
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 7, 32 * 15);
				break;
			case 36:///黄色的门
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 6, 32 * 15);
				break;
			case 37:///商店
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 9, 32 * 11);
				break;
			case 38://商人1
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 8, 32 * 10);
				break;
			case 39://商人2
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 9, 32 * 10);
				break;
			case 40://小偷
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 7, 32 * 10);
				break;
			case 41://公主
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 7, 32 * 9);
				break;
			case 42://老头
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 8, 32 * 9);
				break;
			case 43://魔王
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 8, 32 * 5);
				break;
			case 44://巫师
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 2, 32 * 3);
				break;
			case 45://石头人
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 4, 32 * 3);break;
			case 46://黑暗骑士
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 3, 32 * 5);break;
			case 47://骑士
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 2, 32 * 4);break;
			case 48://骑士队长
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 4, 32 * 4);break;
			case 49://大史莱姆
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 8, 32 * 2);break;
			case 50://另一种墙
				putimage(32 * i, 32 * j, 32, 32, &img, 32 * 1, 32 * 16);
				break;
			default:
				break;
			}
		}
	}
	
	//char *m = hero->intToWchar(hero->GetBlueKey());
	
	/*wchar_t *wide = new wchar_t[10];
	int len = MultiByteToWideChar(0, 0, hp, -1, NULL, 0);
	MultiByteToWideChar(0, 0, hp, -1, wide, len);
*/
	//char *e = hero->intToWchar(hero->GetExp());
	
	outtextxy(32 * 19, 32, "名字：");
	outtextxy(32 * 21, 32, hero.GetName());
	outtextxy(19 * 32, 32 * 2, "血量：");
	outtextxy(32 * 21, 32 * 2, hero.intToWchar(hero.GetHp()));
	// *hp = hero->intToWchar(hero->GetHp());
	//outtextxy(32 * 23, 32 * 2, hp);
	outtextxy(32 * 19, 32 * 3, "等级：");
	outtextxy(32*21, 32 * 3, hero.intToWchar(hero.GetLv()));
	outtextxy(32 * 19, 32 * 4, "经验值：");
	outtextxy(32 * 21, 32 * 4, hero.intToWchar(hero.GetExp()));
	outtextxy(32 * 19, 32 * 5, "攻击力：");
	outtextxy(32 * 21, 32 * 5, hero.intToWchar(hero.GetAtt()));
	outtextxy(32 * 19, 32 * 6, "防御力：");
	outtextxy(32 * 21, 32 * 6,hero.intToWchar(hero.GetDef()));

	
	//hp = hero->intToWchar(hero->GetBlueKey());
	outtextxy(18 * 32 + 32, 32 * 7, "蓝钥匙：");
	outtextxy(32 * 21, 32 * 7, hero.intToWchar(hero.GetBlueKey()));
	outtextxy(18 * 32 + 32, 32 * 8, "红钥匙：");
	outtextxy(32 * 21, 32 * 8, hero.intToWchar(hero.GetRedKey()));
	outtextxy(18 * 32 + 32, 32 * 9, "黄钥匙：");
	outtextxy(32 * 21, 32 * 9, hero.intToWchar(hero.GetYellowKey()));
	outtextxy(18 * 32 + 32, 32 * 10, "金币：");
	outtextxy(32 * 21, 32 * 10, hero.intToWchar(hero.GetGold()));

}