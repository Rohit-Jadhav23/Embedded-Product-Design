/*
 * operations.c
 *
 *  Created on: 24-Feb-2026
 *      Author: Rohit Jadhav
 */

#include "main.h"
#include "operations.h"
#include "stm32f4xx_hal.h"
#include "engine.h"
extern uint32_t CanMailbox;
extern CAN_HandleTypeDef hcan1;
extern CAN_RxHeaderTypeDef RxHeader; //CAN Bus Transmit Header
extern CAN_TxHeaderTypeDef TxHeader; //CAN Bus Receive Header
extern unsigned char Pin;
extern unsigned char Result[9];
extern unsigned char Card[4];
extern unsigned int Operation,PinNo,PinDir,PinStatus; //Detection of Operation

// void single_read()//0x01
// {
// 	uint8_t CanSend[] = {0x01,0x01,0x00,0x00};
// 	Control_line(PinNo);
// 	Select_line(PinNo-1);
// 	Read_pin();
// 	CanSend[3]=Pin;
// 	HAL_CAN_AddTxMessage(&hcan1,&TxHeader,CanSend,&CanMailbox);
// }
extern int ActiveVirtualCard; // Pull in the tracker

void single_read()//0x01
{
    uint8_t CanSend[] = {0x01, 0x01, 0x00, 0x00};
    Control_line(PinNo);
    Select_line(PinNo-1);
    Read_pin();
    CanSend[3] = Pin;
    
    // Inject the spoofed ID
    TxHeader.StdId = 0x200 + ActiveVirtualCard; 
    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, CanSend, &CanMailbox);
}

void multiple_read()//0x03 
{
    card_read(); // Reads your physical 64 pins
    
    // Inject the spoofed ID
    TxHeader.StdId = 0x200 + ActiveVirtualCard;
    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, Result, &CanMailbox);
}

void single_write()//0x02
{
	uint8_t CanSend[] = {0x02,PinNo,0x00,0x00};
	//PinNo=1;
	Control_line(PinNo);
     // Inject the spoofed ID
    TxHeader.StdId = 0x200 + ActiveVirtualCard;
	HAL_CAN_AddTxMessage(&hcan1,&TxHeader,CanSend,&CanMailbox);

}

// void multiple_read()//0x03 
// {
// 	card_read();
// 	HAL_CAN_AddTxMessage(&hcan1,&TxHeader,Result,&CanMailbox);
// }

void card_status()//0x04
{
	// Card_select();
     // Inject the spoofed ID
    TxHeader.StdId = 0x200 + ActiveVirtualCard;
    Card[3] = ActiveVirtualCard; // Update the card number to the active virtual card
	HAL_CAN_AddTxMessage(&hcan1,&TxHeader,Card,&CanMailbox);
	//Card[3]=0;
}

void reinit()//0x05
{
	uint8_t CanSend[] = {0x05,0x00,0x00,0x00};
	Control_line(0);
     // Inject the spoofed ID
    TxHeader.StdId = 0x200 + ActiveVirtualCard;
	HAL_CAN_AddTxMessage(&hcan1,&TxHeader,CanSend,&CanMailbox);

}
