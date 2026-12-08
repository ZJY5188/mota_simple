
#ifndef _HERO_H_
#define _HERO_H_
#include"GameMap.h"
class CHero
{
public:
	void HeroInit(char name[20], CGameMap &gamemap);//在地图中寻找9所对应的位置，并把玩家的逻辑坐标设为那个位置
	void HeroMove(CGameMap& gamemap,ExMessage msg);//实现对玩家坐标的修改，同时触发事件，修改渲染实现人物图像位移
	bool HeroFight(char *path, CGameMap& gamemap);//与怪对战的具体实现
	void HeroSwitchFloor(CGameMap& gamemap);//与HeroInit方法一样，只不过不再初始化玩家的数据
	void Heal(int x);//设置治疗接口
	void Hurt(int x);//设置受伤接口给事件或物品调用
	boolean Teleport(int posx, int posy, CGameMap& gamemap);
	boolean Teleport(int posx, int posy,int floor, CGameMap& gamemap);//同时也会判断是否传送成功，只会传到空区域//已废弃使用
	void addDefence(int defence);//增加防御力
	void addAttack(int attack);//增加防御力
	void addExp(int exp);//增加经验
	void addGold(int gold);//增加金钱
	void levelup();//升级强化
	void setDead(CGameMap& gamemap);//直接设置死亡，从地图上消失
	void SavaHeroData(char* path);//保存英雄的数据
	void LoadHeroData(char* path);//加载英雄的数据
	void setName(char* name);//设置英雄的名字
	void addBlueKey(int blue);//怎加蓝钥匙
	void addRedKey(int red);//怎加红钥匙
	void addYellowKey(int yellow);//增加黄钥匙
	void addGreenKey(int green);//增加绿钥匙//尚未用到

	char *intToWchar(int xNum);//将数值转化为文本形式;
	int GetGold()
	{

		return m_Gold;
	}
	char* GetName()
	{
		return m_Name;
	}
	int GetRedKey(){
		return m_RedKey;
	}
	int GetBlueKey()
	{
		return m_BlueKey;
	}
	int GetYellowKey()
	{
		return m_YellowKey;
	}
	int GetHp()
	{
		return m_Hp;
	}
	int GetLv()
	{
		return m_Lv;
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
	//以下为public变量，用于控制角色的一些行为，调用
	int faceDirection=0;
	int faceDirection2=0;//两个用于切换玩家朝向的变量，用于动态渲染玩家图像，详见HeroMove方法
	int floor=1;//玩家的所处楼层数据，与所在楼层绑定
	bool isUpFloor = false;
	bool isDownFloor = false;                     //判断是否切换楼层的变量，存储在hero里，作为切换楼层的开关，可以被Teleport方法无视
	int isMoving = 1;//控制玩家是否可以移动，默认为1，死亡时修改为0
	bool isInteracting=false;//控制交互的按钮

private:
	char m_Name[20];
	unsigned int m_Lv;
	int m_RedKey;
	int m_YellowKey;
	int m_BlueKey;
	int m_MaxHp;
	int m_Hp;
	int m_Exp;
	int m_Att;
	int m_Def;
	int m_PosX;
	int m_PosY;
	int m_Gold;
};

#endif