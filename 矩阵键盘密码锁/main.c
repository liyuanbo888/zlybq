#include <REGX52.H>
#include "Delay。H"
#include "LCD1602.H"
#include "MatrixKey.H"

unsigned char KeyNum;
unsigned int PassWord,Count;

void main()
{
	LCD_Init();
	LCD_ShowString(1,1,"PassWord:");
	while(1)
	{
		KeyNum=MatrixKey();
		if(KeyNum)
		{
			if(KeyNum<=10)	//如果S1~S10按键按下，输入密码
			{
				if(Count<4)	//如果输入次数小于4
				{
					PassWord*=10;				//密码左移一位
					PassWord+=KeyNum%10;		//获取一位密码
					Count++;	//计次加一
				}
				LCD_ShowNum(2,1,PassWord,4);	//更新显示
			}
			if(KeyNum==11)	//如果S11按键按下，确认
			{
				if(PassWord==2345)	//如果密码等于正确密码
				{
					LCD_ShowString(1,14,"OK ");	//显示OK
					PassWord=0;		//密码清零
					Count=0;		//计次清零
					LCD_ShowNum(2,1,PassWord,4);	//更新显示
				}
				else				//否则
				{
					LCD_ShowString(1,14,"ERR");	//显示ERR
					PassWord=0;		//密码清零
					Count=0;		//计次清零
					LCD_ShowNum(2,1,PassWord,4);	//更新显示
				}
			}
			if(KeyNum==12)	//如果S12按键按下，取消
			{
				PassWord=0;		//密码清零
				Count=0;		//计次清零
				LCD_ShowNum(2,1,PassWord,4);	//更新显示
			}
		}
	}
}