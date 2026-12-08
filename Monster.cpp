#include"Monster.h"
#include<iostream>
using namespace std;
CMonster::CMonster(const CMonster& other)
{
	this->m_Att = other.m_Att;
	strcpy(this->m_Name, other.m_Name);
	this->m_Hp = other.m_Hp;
	this->m_Def = other.m_Def;
	this->PosX = other.PosX;
	this->PosY = other.PosY;
	this->m_Exp = other.m_Hp;//拷贝构造函数

}



CMonster::CMonster(char* path)
{

	FILE *pFile = fopen(path, "rb");
	fread(this, sizeof(CMonster), 1, pFile);
	fclose(pFile);//通过path读取二进制文件，得到文件中一个CMonster类对象的信息
}
CMonster::~CMonster()
{

}

void CMonster::SetHp(int hp)
{
	m_Hp = hp;
}

char* CMonster::intToWchar(int xNum)
{
	static char str[20] = "";
	sprintf(str, "%d", xNum);
	/*
	static wchar_t *wide = new wchar_t[10];
	int len = MultiByteToWideChar(0, 0, str, -1, NULL, 0);
	MultiByteToWideChar(0, 0, str, -1, wide, len);*/
	/*return wide;*/
	return str;
}