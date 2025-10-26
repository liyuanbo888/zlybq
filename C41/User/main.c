/**************************************************************************************
作者：			bilibili UP主[大睡觉家_BigSleeper]
日期：			2022/7/22
视频链接：	视频没发还不知道,来我主页找吧[doge],标题"普中51单片机还原C4"
注意事项：	1.不要使能6T(双倍速)模式
					2.本程序所适用的晶振为11.0592MHz，若音调不合适，可修改Timer.c的第4行
					
其他：本程序部分模块参考了UP主[江科大自化协]的51单片机入门代码
			
			
键位：		1		2		3		空
				4		5		6		空
				7		8		9		取消
				空	0		空	确定
				
拆除方法：按住任意一个独立按键不动即可
***************************************************************************************/

#include <STC89C5xRC.H>
#include "Segm_LED.h"		//数码管
#include "Delay.h"			//延时
#include "Key.h"				//按键
#include "Timer.h"			//定时器
#include "BEEP.h"				//蜂鸣器
#include "Matrix_LED.h"	//矩阵LED
#include "LCD1602.h"		//LCD
#include "Matrix_Key.h"	//矩阵按键
#include "DS1302.h"			//DS1302

/**********************************用户修改区域*****************************************/
#define 			Key_touch_beep 		1		//按键提示音
#define 			Auto_confirm   		1		//自动确认
#define 			countdown_minute 	1		//倒计时分钟（0-59）
#define 			countdown_second 	30	//倒计时秒钟（0-59）
#define  			len_pd 						7		//密码长度
unsigned char Password[len_pd] = {'7','3','5','5','6','0','8'};
/**************************************************************************************/

//定义播放标志
unsigned char flag=0;

//定义中间变量
unsigned char 		second = 60,minute = 1;

unsigned char 		KeyNum,password_flag = 0;
unsigned char 		Count = 0;
unsigned char 		dismantle_time = 0;
unsigned char 		Temp_Password[len_pd];

void main()
{
	unsigned int i,j;
	
	for(i=0;i<len_pd;i++)
	{
		Temp_Password[i] = '*';	//密码清零
	}
	
	LCD_Init();
	LCD_ShowString(1,1,"C4 No Password");
	LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	//更新显示
	
	while(1)
	{
		KeyNum=MatrixKey();
		if(KeyNum)
		{
			#if Key_touch_beep
			//按键提示音
			for(i=0;i<300;i++)
			{
				BEEP=!BEEP;
				Delay_us(15);
			}
			#endif
			
			if(KeyNum==10)//S10代表0
			{
				KeyNum=0;
			}
			
			if(KeyNum<=10)	//如果S1~S10按键按下，输入密码
			{
				if(Count<len_pd)	//如果输入次数小于6
				{
					Temp_Password[Count] = KeyNum+48;	//密码左移一位
					Count++;	//计次加一
				}
				LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	//更新显示
			}
			
			#if Auto_confirm
			if(KeyNum==16|| Count==len_pd)	//如果S16按键按下，或者输入数字达到六位，确认
			#else
			if(KeyNum==16)
			#endif
			{
				password_flag = 1;//密码正确判断标志位
				for(i=0;i<len_pd;i++)
				{
					if(Temp_Password[i] != Password[i])	//如果密码不等于正确密码
					{
						password_flag = 0;
					}
				}
				if(password_flag == 1)
				{
					LCD_ShowString(1,1,"Protect Bomb    ");	//显示OK
					for(i=0;i<len_pd;i++)
					{
						Temp_Password[i] = '*';	//密码清零
					}
					Count=0;		//计次清零
					LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	//更新显示
					password_flag = 0;	//密码判定标志清零
					
					/***********************************进入引爆倒计时**********************************/
					DS1302_Init();
					time0_init();
					//倒计时计算公式：
					//分钟 = 59-DS1302_Time[4]
					//秒钟 = 59-DS1302_Time[5]
					DS1302_Time[4] = 59-countdown_minute;	//分钟
					DS1302_Time[5] = 59-countdown_second;	//秒钟
					DS1302_SetTime();
					LCD_ShowString(1,1,"Protect Bomb    ");	
					LCD_ShowNum(2,1,59-DS1302_Time[4],2);
					LCD_ShowChar(2,3,':');
					LCD_ShowNum(2,4,59-DS1302_Time[5],2);
					while(1)
					{
						Delay_ms(20);
						DS1302_ReadTime();
						LCD_ShowNum(2,1,59-DS1302_Time[4],2);
						LCD_ShowNum(2,4,59-DS1302_Time[5],2);

						if(second != 59-DS1302_Time[5])	//如果时间流逝一秒
						{
							minute = 59-DS1302_Time[4];
							second = 59-DS1302_Time[5];
							if(KEY1==0||KEY2==0||KEY3==0||KEY4==0)//如果正在拆除炸弹
							{
								dismantle_time++;
								//显示拆除进度
								LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	
								LCD_ShowCharlist(2,17-len_pd,Password,dismantle_time);
								/*---------------------炸弹被拆除---------------------*/
								if(dismantle_time == len_pd)
								{
									LCD_ShowCharlist(2,17-len_pd,Password,len_pd);	//更新显示
									flag = 1;
									Delay_ms(200);
									flag = 0;
									for(j=0;j<3;j++)
									{
										Delay_ms(80);
										flag = 1;
										Delay_ms(50);
										flag = 0;
									}
									LCD_ShowString(1,1,"The bomb has    ");
									LCD_ShowString(2,1,"been defused    ");
									while(1)
									{
										KeyNum=MatrixKey();
										if(KeyNum)
										{
											ISP_CONTR = 0x20;//复位单片机
										}
									}
								}
								/*----------------------------------------------------*/
							}
							else//若没有拆除炸弹或拆除中止，则清零累计时间
							{
								dismantle_time=0;
							}

							
							//进入最后5秒，警报加速
							if(second<=5&&minute==0)
							{
								while(1)
								{
									if(second != 59-DS1302_Time[5])	//如果时间流逝一秒
									{
										minute = 59-DS1302_Time[4];
										second = 59-DS1302_Time[5];
										if(KEY1==0||KEY2==0||KEY3==0||KEY4==0)//判断是否开始拆除炸弹
										{
											dismantle_time++;
											/*---------------------炸弹被拆除---------------------*/
											if(dismantle_time == len_pd)
											{
												LCD_ShowCharlist(2,17-len_pd,Password,len_pd);	//更新显示
												flag = 1;
												Delay_ms(300);
												flag = 0;
												for(j=0;j<3;j++)
												{
													Delay_ms(80);
													flag = 1;
													Delay_ms(50);
													flag = 0;
												}
												LCD_ShowString(1,1,"The bomb has    ");
												LCD_ShowString(2,1,"been defused    ");
												while(1)
												{
													KeyNum=MatrixKey();
													if(KeyNum)
													{
														ISP_CONTR = 0x20;//复位单片机
													}
												}
											}
											/*----------------------------------------------------*/
										}
										else//若没有拆除炸弹或拆除中止，则清零累计时间
										{
											dismantle_time=0;
										}
									}
									
		
									/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!引爆!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/
									if(second==0&&minute==0)
									{
										LCD_Fill(0);
										P2=0x00;
										flag = 1;
										for(j=0;j<1000;j++)
										{
											SegmLED_Show();
										}
										ISP_CONTR = 0x20;
									}
									/*!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/
									flag = 1;
									Delay_ms(100);
									flag = 0;
									
									//Delay_ms(20);
									DS1302_ReadTime();
									LCD_ShowNum(2,1,59-DS1302_Time[4],2);
									LCD_ShowNum(2,4,59-DS1302_Time[5],2);
									LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);			//更新显示
									LCD_ShowCharlist(2,17-len_pd,Password,dismantle_time);	//显示拆除进度
								}
							}
							else
							{
								flag = 1;
								Delay_ms(100);
								flag = 0;
								Delay_ms(100);
								flag = 1;
								Delay_ms(100);
								flag = 0;
								Delay_ms(100);
							}
						}
						
					}
					
					/***************************************************************************/
				}
				else				//密码错误
				{
					LCD_ShowString(2,1,"ERROR");//显示ERROR
					for(i=0;i<len_pd;i++)
					{
						Temp_Password[i] = '*';	//密码清零
					}
					Count=0;									//计次清零
					LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	//更新显示
				}
			}
			
			if(KeyNum==15)	//如果S15按键按下，取消
			{
				for(i=0;i<len_pd;i++)
				{
					Temp_Password[i] = '*';	//密码清零
				}
				Count=0;									//计次清零
				LCD_ShowString(2,1,"     ");//清除"ERROR"
				LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	//更新显示
			}
		}
	}
}