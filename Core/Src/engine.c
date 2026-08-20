#include "engine.h"
#include "operations.h"
#include "stm32f4xx_hal.h"
#include "main.h"
extern unsigned int address;
//char Counter1=0;
unsigned char Result[9];
unsigned char Status=0;
unsigned char  A=0;
char CardSelectPinStatus=0;
char Counter1=0;
extern unsigned char Card[4];
extern unsigned int Operation,PinNo,PinDir,PinStatus; //Detection of Operation
unsigned char Pin;
unsigned int i=1;
unsigned int SelectStatus1=0,SelectStatus2=0,SelectStatus3=0,SelectStatus4=0,SelectStatus5=0,SelectStatus6=0;

/*===========================to find which number of card is selected=================*/
unsigned short int Card_select(void)
{
	CardSelectPinStatus=HAL_GPIO_ReadPin(GPIOE,Card_Select_1_Pin);
	if(CardSelectPinStatus==0)
	{
		Counter1=Counter1+1;
	}
	CardSelectPinStatus=HAL_GPIO_ReadPin(GPIOE,Card_Select_2_Pin);
	if(CardSelectPinStatus==0)
	{
		Counter1=Counter1+2;
	}
	CardSelectPinStatus=HAL_GPIO_ReadPin(GPIOE,Card_Select_3_Pin);
	if(CardSelectPinStatus==0)
	{
		Counter1=Counter1+4;
	}
	CardSelectPinStatus=HAL_GPIO_ReadPin(GPIOE,Card_Select_4_Pin);

	if(CardSelectPinStatus==0)
	{
		Counter1=Counter1+8;
	}

	CardSelectPinStatus=HAL_GPIO_ReadPin(GPIOE,Card_Select_5_Pin);
	if(CardSelectPinStatus==0)
	{
		Counter1=Counter1+16;
	}
	CardSelectPinStatus=HAL_GPIO_ReadPin(GPIOC,Card_Select_6_Pin);

	if(CardSelectPinStatus==0)
	{
		Counter1=Counter1+32;
	}
	Card[3]= Counter1;

	Counter1=0;
	return(Counter1);


}
/*================================================================================*/

/*------------------------Line selection (S0,S1,S2,S2,A,B)------------------  */
void Select_line(unsigned int address)
{
	SelectStatus1 = (address &  0x0001);
	SelectStatus2 = (address &  0x0002) >> 1;
	SelectStatus3 = (address &  0x0004) >> 2;
	SelectStatus4 = (address &  0x0008) >> 3;
	SelectStatus5 = (address &  0x0010) >> 4;
	SelectStatus6 = (address &  0x0020) >> 5;

	if(SelectStatus1==1)
	{
		HAL_GPIO_WritePin(GPIOF, S0_Pin, 1);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF, S0_Pin, 0);
	}
	if(SelectStatus2==1)
	{
		HAL_GPIO_WritePin(GPIOF, S1_Pin, 1);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF, S1_Pin, 0);
	}
	if(SelectStatus3==1)
	{
		HAL_GPIO_WritePin(GPIOF, S2_Pin, 1);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF, S2_Pin, 0);
	}
	if(SelectStatus4==1)
	{
		HAL_GPIO_WritePin(GPIOF, S3_Pin, 1);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF, S3_Pin, 0);
	}
	if(SelectStatus5==1)
	{
		HAL_GPIO_WritePin(GPIOF, B_Pin, 1);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF, B_Pin, 0);
	}
	if(SelectStatus6==1)
	{
		HAL_GPIO_WritePin(GPIOF, A_Pin, 1);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOF, A_Pin, 0);
	}

	for(int i=0;i<=300;i++)
	{

	}
}
/*----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------*/
void diode_test()
{
	Control_line(1);
	Select_line(1);
	Read_pin();
}
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
unsigned char Read_pin()
{

	Pin= HAL_GPIO_ReadPin(GPIOF, GPIO_PIN_0);
	return Pin;

}
/*--------------------------------------------------------------------------*/
void led_test()
{
	Control_line(0);
	HAL_Delay(1000);
	Control_line(65);
	HAL_Delay(1000);
}
/*--------------------------------------------------------------------------*/

/*==========================Check board=====================================*/
void card_read()
{
	unsigned char i;
	A=0;

		/*------------------------------------for  1- 8 signal pins-----------------------*/
	for(i=1;i<=8;i++)
	{

		Select_line(i-1);
		Status =Read_pin();
		A=A|Status<<(i-1);
	}
	Result[0]= A ;
	A=0;
		/*------------------------------------for  9- 16 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+8);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[1]= A ;
		A=0;
		/*------------------------------------for  17- 24 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+16);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[2]= A ;
		A=0;
		/*------------------------------------for  25- 32 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+24);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[3]= A ;
		A=0;
		/*------------------------------------for  33- 40 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+32);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[4]= A ;
		A=0;
		/*------------------------------------for  41- 48 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+40);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[5]= A ;
		A=0;
		/*------------------------------------for  49- 56 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+48);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[6]= A ;
		A=0;
		/*------------------------------------for  57- 64 signal pins-----------------------*/
		for(i=1;i<=8;i++)
		{
			Select_line(i-1+56);
			Status =Read_pin();
			A=A|Status<<(i-1);
		}
		Result[7]= A ;
		A=0;
}
/*===============================================================================*/
void Control_line(unsigned int address)
{
	//PinStatus=1;
	switch(address)
	{
	case 0:
		// Set all control pins LOW on their respective ports
		HAL_GPIO_WritePin(GPIOE, Control_1_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_2_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_3_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_4_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_5_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_6_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_7_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_8_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, Control_9_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_10_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_11_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_12_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_13_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_14_Pin, 0);
		HAL_GPIO_WritePin(GPIOE, Control_15_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_16_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_17_Pin, 0);
		HAL_GPIO_WritePin(GPIOA, Control_18_Pin, 0);
		HAL_GPIO_WritePin(GPIOA, Control_19_Pin, 0);
		HAL_GPIO_WritePin(GPIOA, Control_20_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, Control_21_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, Control_22_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_23_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_24_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_25_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_26_Pin, 0);
		HAL_GPIO_WritePin(GPIOF, Control_27_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_28_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, Control_29_Pin, 0);
		HAL_GPIO_WritePin(GPIOB, Control_30_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_31_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_32_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_33_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_34_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_35_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_36_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_37_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_38_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_39_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_40_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_41_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_42_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_43_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_44_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_45_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_46_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_47_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_48_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_49_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_50_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_51_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_52_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_53_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_54_Pin, 0);
		HAL_GPIO_WritePin(GPIOC, Control_55_Pin, 0);
		HAL_GPIO_WritePin(GPIOA, Control_56_Pin, 0);
		HAL_GPIO_WritePin(GPIOA, Control_57_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_58_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_59_Pin, 0);
		HAL_GPIO_WritePin(GPIOG, Control_60_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_61_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_62_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_63_Pin, 0);
		HAL_GPIO_WritePin(GPIOD, Control_64_Pin, 0);
		break;
	case 1:
		if(PinStatus==1)    // check pin status for set pin high or low
		{
			HAL_GPIO_WritePin(GPIOE, Control_1_Pin, 1); //Set pin High
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_1_Pin, 0); // set pin low
		}
		break;
	case 2:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_2_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_2_Pin, 0);
		}
		break;

	case 3:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_3_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_3_Pin, 0);
		}
		break;
	case 4:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_4_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_4_Pin, 0);
		}
		break;
	case 5:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_5_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_5_Pin, 0);
		}
		break;
	case 6:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_6_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_6_Pin, 0);
		}
		break;

	case 7:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_7_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_7_Pin, 0);
		}
		break;
	case 8:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_8_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_8_Pin, 0);
		}
		break;
	case 9:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOB, Control_9_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, Control_9_Pin, 0);
		}
		break;
	case 10:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_10_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_10_Pin, 0);
		}
		break;
	case 11:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_11_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_11_Pin, 0);
		}
		break;
	case 12:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_12_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_12_Pin, 0);
		}
		break;
	case 13:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_13_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_13_Pin, 0);
		}
		break;
	case 14:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_14_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_14_Pin, 0);
		}
		break;
	case 15:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOE, Control_15_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOE, Control_15_Pin, 0);
		}
		break;
	case 16:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_16_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_16_Pin, 0);
		}
		break;
	case 17:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_17_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_17_Pin, 0);
		}
		break;
	case 18:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOA, Control_18_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOA, Control_18_Pin, 0);
		}
		break;
	case 19:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOA, Control_19_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOA, Control_19_Pin, 0);
		}
		break;
	case 20:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOA, Control_20_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOA, Control_20_Pin, 0);
		}
		break;
	case 21:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOB, Control_21_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, Control_21_Pin, 0);
		}
		break;
	case 22:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOB, Control_22_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, Control_22_Pin, 0);
		}
		break;
	case 23:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_23_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_23_Pin, 0);
		}
		break;
	case 24:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_24_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_24_Pin, 0);
		}
		break;
	case 25:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_25_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_25_Pin, 0);
		}
		break;
	case 26:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_26_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_26_Pin, 0);
		}
		break;
	case 27:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOF, Control_27_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOF, Control_27_Pin, 0);
		}
		break;
	case 28:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_28_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_28_Pin, 0);
		}
		break;
	case 29:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOB, Control_29_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, Control_29_Pin, 0);
		}
		break;
	case 30:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOB, Control_30_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOB, Control_30_Pin, 0);
		}
		break;
	case 31:
		if(PinStatus==1)    // check pin status for set pin high or low
		{
			HAL_GPIO_WritePin(GPIOD, Control_31_Pin, 1); //Set pin High
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_31_Pin, 0); // set pin low
		}
		break;
	case 32:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_32_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_32_Pin, 0);
		}
		break;

	case 33:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_33_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_33_Pin, 0);
		}
		break;
	case 34:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_34_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_34_Pin, 0);
		}
		break;
	case 35:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_35_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_35_Pin, 0);
		}
		break;
	case 36:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_36_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_36_Pin, 0);
		}
		break;

	case 37:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_37_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_37_Pin, 0);
		}
		break;
	case 38:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_38_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_38_Pin, 0);
		}
		break;
	case 39:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_39_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_39_Pin, 0);
		}
		break;
	case 40:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_40_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_40_Pin, 0);
		}
		break;
	case 41:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_41_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_41_Pin, 0);
		}
		break;
	case 42:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_42_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_42_Pin, 0);
		}
		break;
	case 43:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_43_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_43_Pin, 0);
		}
		break;
	case 44:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_44_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_44_Pin, 0);
		}
		break;
	case 45:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_45_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_45_Pin, 0);
		}
		break;
	case 46:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_46_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_46_Pin, 0);
		}
		break;
	case 47:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_47_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_47_Pin, 0);
		}
		break;
	case 48:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_48_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_48_Pin, 0);
		}
		break;
	case 49:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_49_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_49_Pin, 0);
		}
		break;
	case 50:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_50_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_50_Pin, 0);
		}
		break;
	case 51:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_51_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_51_Pin, 0);
		}
		break;
	case 52:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_52_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_52_Pin, 0);
		}
		break;
	case 53:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_53_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_53_Pin, 0);
		}
		break;
	case 54:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_54_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_54_Pin, 0);
		}
		break;
	case 55:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOC, Control_55_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, Control_55_Pin, 0);
		}
		break;
	case 56:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOA, Control_56_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOA, Control_56_Pin, 0);
		}
		break;
	case 57:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOA, Control_57_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOA, Control_57_Pin, 0);
		}
		break;
	case 58:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_58_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_58_Pin, 0);
		}
		break;
	case 59:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_59_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_59_Pin, 0);
		}
		break;
	case 60:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOG, Control_60_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOG, Control_60_Pin, 0);
		}
		break;
	case 61:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_61_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_61_Pin, 0);
		}
		break;

	case 62:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_62_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_62_Pin, 0);
		}
		break;

	case 63:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_63_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_63_Pin, 0);
		}
		break;
	case 64:
		if(PinStatus==1)
		{
			HAL_GPIO_WritePin(GPIOD, Control_64_Pin, 1);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOD, Control_64_Pin, 0);
		}
		break;


	case 65:
		// Set all control pins HIGH on their respective ports
		HAL_GPIO_WritePin(GPIOE, Control_1_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_2_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_3_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_4_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_5_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_6_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_7_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_8_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, Control_9_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_10_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_11_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_12_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_13_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_14_Pin, 1);
		HAL_GPIO_WritePin(GPIOE, Control_15_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_16_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_17_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, Control_18_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, Control_19_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, Control_20_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, Control_21_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, Control_22_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_23_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_24_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_25_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_26_Pin, 1);
		HAL_GPIO_WritePin(GPIOF, Control_27_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_28_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, Control_29_Pin, 1);
		HAL_GPIO_WritePin(GPIOB, Control_30_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_31_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_32_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_33_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_34_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_35_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_36_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_37_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_38_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_39_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_40_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_41_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_42_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_43_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_44_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_45_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_46_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_47_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_48_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_49_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_50_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_51_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_52_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_53_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_54_Pin, 1);
		HAL_GPIO_WritePin(GPIOC, Control_55_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, Control_56_Pin, 1);
		HAL_GPIO_WritePin(GPIOA, Control_57_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_58_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_59_Pin, 1);
		HAL_GPIO_WritePin(GPIOG, Control_60_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_61_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_62_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_63_Pin, 1);
		HAL_GPIO_WritePin(GPIOD, Control_64_Pin, 1);
		break;


	}

}
