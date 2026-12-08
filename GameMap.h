
#ifndef _GAMEMAP_H_
#define _GAMEMAP_H_
#include<stdlib.h>
#include<stdio.h>
#include<graphics.h>
#include<memory>
using namespace std;
class CHero;
class CGameMap
{
public:
	void InitMap(char *path);
	
	void InitMap(int m[18][18])
	{
		for (int i = 0;i < 18;i++)
		{
			for(int j=0;j<18;j++)
			m_Map[i][j] = m[i][j];
		}
	}//


	void loadMap(char* path);
	void SaveMap(char* path);
	void SaveCurrentMap(CHero hero);

	void DrawMap(CHero hero);
	int(*GetMap())[18]
	{
		return m_Map;
	}
private:
	int m_Map[18][18];
	IMAGE img;


};

#endif