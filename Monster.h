#ifndef _MONSTER_H
#define  _MONSTER_H_
//#include"RedMonster.h"
class CMonster
{
public:
	CMonster(const CMonster&other);
	CMonster(char *path);
	~CMonster() ;
	void SetHp(int hp);//
	char* CMonster::intToWchar(int xNum);
		char* GetName()
		{
			return m_Name;
		}
		int GetHp()
		{
			return m_Hp;
		}
		int GetExp()
		{
			return m_Exp;
		}
		int GetAtt()
		{
			return m_Att;
		}
		int GetDef()
		{
			return m_Def;
		}
	//virtual void SetHp(int hp) = 0;//
protected:
	char m_Name[20];
	int m_Hp;
	int m_Exp;
	int m_Att;
	int m_Def;
	int PosX;
	int PosY;
	
};
#endif