//#include <REGX52.H>
//#include "LCD1602.H"
//#include "Key.H"

//unsigned char KeyNum,MODE,TimeSetSelect,TimeSetFlashFlag;

//unsigned char TimeData[7]={50, 58, 23, 11, 9, 4, 25};

//void TimeSet(void)
//{
//	if(KeyNum==2)
//	{
//		TimeSetSelect++;
//		TimeSetSelect%=6;
//	}
//	if(KeyNum==3)
//	{	
//		TimeData[TimeSetSelect]++;
//		if(TimeData[2]>99){TimeData[2]=0;}//年越界判断
//		if(TimeData[4]>12){TimeData[4]=1;}//月越界判断
//		if( TimeData[3]==1 || TimeData[3]==3 || TimeData[3]==5 || TimeData[3]==7 || 
//			TimeData[3]==8 || TimeData[3]==10 || TimeData[3]==12)//日越界判断
//		{
//			if(TimeData[3]>31){TimeData[4]=1;}//大月
//		}
//		else if(TimeData[3]==4 || TimeData[3]==6 || TimeData[3]==9 || TimeData[3]==11)
//		{
//			if(TimeData[3]>30){TimeData[4]=1;}//小月
//		}
//		else if(TimeData[4]==2)
//		{
//			if(TimeData[2]%4==0)
//			{
//				if(TimeData[2]>29){TimeData[2]=1;}//闰年2月
//			}
//			else
//			{
//				if(TimeData[2]>28){TimeData[2]=1;}//平年2月
//			}
//		}
//		if(TimeData[3]>23){TimeData[3]=0;}//时越界判断
//		if(TimeData[4]>59){TimeData[4]=0;}//分越界判断
//		if(TimeData[5]>59){TimeData[5]=0;}//秒越界判断
//	}
//	if(KeyNum==4)
//	{	
//		TimeData[TimeSetSelect]--;
//		if(TimeData[2]<0){TimeData[2]=99;}//年越界判断
//		if(TimeData[4]<1){TimeData[4]=12;}//月越界判断
//		if( TimeData[4]==1 || TimeData[4]==3 || TimeData[4]==5 || TimeData[4]==7 || 
//			TimeData[4]==8 || TimeData[4]==10 || TimeData[4]==12)//日越界判断
//		{
//			if(TimeData[2]<1){TimeData[2]=31;}//大月
//			if(TimeData[2]>31){TimeData[2]=1;}
//		}
//		else if(TimeData[4]==4 || TimeData[4]==6 || TimeData[4]==9 || TimeData[4]==11)
//		{
//			if(TimeData[2]<1){TimeData[2]=30;}//小月
//			if(TimeData[2]>30){TimeData[2]=1;}
//		}
//		else if(TimeData[4]==2)
//		{
//			if(TimeData[2]%4==0)
//			{
//				if(TimeData[2]<1){TimeData[2]=29;}//闰年2月
//				if(TimeData[2]>29){TimeData[2]=1;}
//			}
//			else
//			{
//				if(TimeData[2]<1){TimeData[2]=28;}//平年2月
//				if(TimeData[2]>28){TimeData[2]=1;}
//			}
//		}
//		if(TimeData[3]<0){TimeData[3]=23;}//时越界判断
//		if(TimeData[4]<0){TimeData[4]=59;}//分越界判断
//		if(TimeData[5]<0){TimeData[5]=59;}//秒越界判断
//	}
//	if(TimeSetSelect==0&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar(7,0,' ');
//	}
//	else
//  {
//		DisplayOneStr(5,0,TimeData[6]);
//	}
//	if(TimeSetSelect==1&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar(10,0,' ');
//	}
//	else
//  {
//		DisplayOneStr(8,0,TimeData[4]);
//	}
//	if(TimeSetSelect==2&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar(13,0,' ');
//	}
//	else
//  {
//		DisplayOneStr(11,0,TimeData[3]);
//	}
//	if(TimeSetSelect==3&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar (8,1,' ');	
//	}
//	else
//  {
//		DisplayOneStr(14,0,TimeData[5]);
//	}
//	if(TimeSetSelect==4&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar(11,1,' ');
//	}
//	else
//  {
//		DisplayOneStr(6,1,TimeData[2]); 
//	}
//	if(TimeSetSelect==5&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar(11,1,' ');
//	}
//	else
//  {
//		DisplayOneStr(9,1,TimeData[1]);
//	}
//	if(TimeSetSelect==6&&TimeSetFlashFlag==1)
//  {
//		DisplayOneChar(11,1,' ');
//	}
//	else
//  {
//		DisplayOneStr(12,1,TimeData[0]);
//	}
//}