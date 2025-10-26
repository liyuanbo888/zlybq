#include <STC89C5xRC.H>
#include "Segm_LED.h"		
#include "Delay.h"
#include "Key.h"
#include "Timer.h"
#include "BEEP.h"
#include "Matrix_LED.h"
#include "LCD1602.h"
#include "Matrix_Key.h"
#include "DS1302.h"

#define 			Key_touch_beep 		1
#define 			Auto_confirm   		1	
#define 			countdown_minute 	1	
#define 			countdown_second 	30
#define  			len_pd 						7	
unsigned char Password[len_pd] = {'7','3','5','5','6','0','8'};

unsigned char flag=0;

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
		Temp_Password[i] = '*';
	}
	
	LCD_Init();
	LCD_ShowString(1,1,"C4 No Password");
	LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);
	
	while(1)
	{
		KeyNum=MatrixKey();
		if(KeyNum)
		{
			#if Key_touch_beep
			for(i=0;i<300;i++)
			{
				BEEP=!BEEP;
				Delay_us(15);
			}
			#endif
			
			if(KeyNum==10)
			{
				KeyNum=0;
			}
			
			if(KeyNum<=10)
			{
				if(Count<len_pd)
				{
					Temp_Password[Count] = KeyNum+48;
					Count++;
				}
				LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);
			}
			
			#if Auto_confirm
			if(KeyNum==16|| Count==len_pd)
			#else
			if(KeyNum==16)
			#endif
			{
				password_flag = 1;
				for(i=0;i<len_pd;i++)
				{
					if(Temp_Password[i] != Password[i])
					{
						password_flag = 0;
					}
				}
				if(password_flag == 1)
				{
					LCD_ShowString(1,1,"Protect Bomb    ");
					for(i=0;i<len_pd;i++)
					{
						Temp_Password[i] = '*';
					}
					Count=0;
					LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);
					password_flag = 0;
					DS1302_Init();
					time0_init();
					DS1302_Time[4] = 59-countdown_minute;
					DS1302_Time[5] = 59-countdown_second;
					//Set_DS1302_Time();
					LCD_ShowString(1,1,"Protect Bomb    ");	
					LCD_ShowNum(2,1,59-DS1302_Time[4],2);
					LCD_ShowChar(2,3,':');
					LCD_ShowNum(2,4,59-DS1302_Time[5],2);
					Read_DS1302_Time();
					while(1)
					{
						Delay_ms(20);
						
						Show_DS1302_SetTime();
						LCD_ShowNum(2,1,59-DS1302_Time[4],2);
						LCD_ShowNum(2,4,59-DS1302_Time[5],2);

						if(second != 59-DS1302_Time[5])	
						{
							minute = 59-DS1302_Time[4];
							second = 59-DS1302_Time[5];
							if(KEY1==0||KEY2==0||KEY3==0||KEY4==0)
							{
								dismantle_time++;
								LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	
								LCD_ShowCharlist(2,17-len_pd,Password,dismantle_time);
								if(dismantle_time == len_pd)
								{
									LCD_ShowCharlist(2,17-len_pd,Password,len_pd);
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
											ISP_CONTR = 0x20;
										}
									}
								}
							}
							else
							{
								dismantle_time=0;
							}

							if(second<=5&&minute==0)
							{
								while(1)
								{
									if(second != 59-DS1302_Time[5])
									{
										minute = 59-DS1302_Time[4];
										second = 59-DS1302_Time[5];
										if(KEY1==0||KEY2==0||KEY3==0||KEY4==0)
										{
											dismantle_time++;

											if(dismantle_time == len_pd)
											{
												LCD_ShowCharlist(2,17-len_pd,Password,len_pd);	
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
														ISP_CONTR = 0x20;
													}
												}
											}

										}
										else
										{
											dismantle_time=0;
										}
									}
									
									if(second==0&&minute==0)
									{
										LCD_Fill(0);
										P1=0x00;
										flag = 1;
										for(j=0;j<1000;j++)
										{
											SegmLED_Show();
										}
										ISP_CONTR = 0x20;
									}

									flag = 1;
									Delay_ms(100);
									flag = 0;
									
									DS1302_ReadTime();
									LCD_ShowNum(2,1,59-DS1302_Time[4],2);
									LCD_ShowNum(2,4,59-DS1302_Time[5],2);
									LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);
									LCD_ShowCharlist(2,17-len_pd,Password,dismantle_time);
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
					

				}
				else		
				{
					LCD_ShowString(2,1,"ERROR");
					for(i=0;i<len_pd;i++)
					{
						Temp_Password[i] = '*';
					}
					Count=0;
					LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);	
				}
			}
			
			if(KeyNum==15)
			{
				for(i=0;i<len_pd;i++)
				{
					Temp_Password[i] = '*';
				}
				Count=0;
				LCD_ShowString(2,1,"     ");
				LCD_ShowCharlist(2,17-len_pd,Temp_Password,len_pd);
			}
		}
	}
}