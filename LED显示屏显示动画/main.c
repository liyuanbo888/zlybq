#include <REGX52.H>
#include "Delay.H"
#include "MatrixLED.H"

unsigned char Animation[]={
	0x88,0x04,0x40,0x00,0x88,0x04,0x40,0x10,
	0x88,0xE4,0x40,0x10,0xF9,0x14,0x41,0x90,
  0x89,0xE4,0x42,0x50,0x89,0x04,0x42,0x50,
	0x88,0xE5,0x52,0x40,0x88,0x02,0x21,0x90,
};

unsigned char i,Offset=1,Count=0;

void main()
{
//	MatrixLED_Init();
//	MatrixLED_ShowRow(0,0xAA);
//	while(1)
//  {
//		for(i=0;i<8;i++)
//		{
//			MatrixLED_ShowRow(i,Animation[i]);
//		}
//		Count++;
//		if(Count>10)
//		{
//			Offset++;
//			if(Offset>40)
//			{
//				Offset=0;
//			}
//	  }
//	}
	  MatrixLED_ShowRow(0,Animation[0]);
		MatrixLED_ShowRow(1,Animation[1]);
  	MatrixLED_ShowRow(2,Animation[2]);
		MatrixLED_ShowRow(3,Animation[3]);
//		MatrixLED_ShowRow(4,Animation[4]);
//		MatrixLED_ShowRow(5,Animation[5]);
//		MatrixLED_ShowRow(6,Animation[6]);
//  	MatrixLED_ShowRow(7,Animation[7]);
}