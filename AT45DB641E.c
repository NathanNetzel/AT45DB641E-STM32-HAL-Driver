/*
 * AT45.c
 *
 * Created on: Jul 29, 2025
 * Author: Nathan Netzel
 *
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2025 Nathan Netzel
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the conditions of the MIT License.
 */


#include <AT45DB641E.h>


/* Private SPI Handler */



/**
 * @brief  Read the AT45 ID register and verify its value
 * @note   Compares returned ID with expected manufacturer and device IDs
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_ID_Verify(AT45_HW_InitTypeDef *AT45_Handler){

	uint8_t SPITransmitData_AT45;
	uint8_t AT45_REMS_Reg_Return[4];

	SPITransmitData_AT45 = AT45_READ_DEVICE_ID;

	enableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, &SPITransmitData_AT45, 1, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	if(HAL_SPI_Receive(AT45_Handler->SPIhandler, AT45_REMS_Reg_Return, 3, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);

	if ( (AT45_REMS_Reg_Return[0] == AT45_Manufacturer_ID) && (AT45_REMS_Reg_Return[1] == AT45_Device_ID_1) && (AT45_REMS_Reg_Return[2] == AT45_Device_ID_2))
		return AT45_NO_ERROR;
	else
		return AT45_ID_VERIFY_ERROR;
}

/**
 * @brief  Read AT45 status register
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @param  AT45_Status Pointer to the variable where status will be stored
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Status(AT45_HW_InitTypeDef *AT45_Handler, uint8_t *AT45_Status)
{
	uint8_t SPITransmitData_AT45 = AT45_READ_STATUS;

	enableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, &SPITransmitData_AT45, 1, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	if(HAL_SPI_Receive(AT45_Handler->SPIhandler, AT45_Status, 2, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}

	disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	return AT45_NO_ERROR;
}

/**
 * @brief  Configure page size to 256 bytes
 * @note   Sends the 4-byte command to switch page size mode.
 *         Waits for internal processing and verifies the change via status register.
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Set_Page_Size_256(AT45_HW_InitTypeDef *AT45_Handler)
{
	uint8_t SPITransmitData_AT45[5] = {AT45_SIZE_256_0, AT45_SIZE_256_1, AT45_SIZE_256_2, AT45_SIZE_256_3};
	uint8_t AT45_Status_Return[3];

	enableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, SPITransmitData_AT45, 4, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);

	HAL_Delay(35);

	AT45_Status(AT45_Handler, AT45_Status_Return);

	if( (AT45_Status_Return[0] & AT45_STATUS_PAGE_SIZE) != 1)
		return AT45_ERROR;

	return AT45_NO_ERROR;
}

/**
 * @brief  Perform a full chip erase operation on AT45
 * @param  AT45_Handler Pointer to the MX25_HW_InitTypeDef structure
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Chip_Erase(AT45_HW_InitTypeDef *AT45_Handler)
{

	uint8_t SPITransmitData_AT45[5] = {AT45_CHIP_ERASE_0, AT45_CHIP_ERASE_1, AT45_CHIP_ERASE_2, AT45_CHIP_ERASE_3};

	enableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, SPITransmitData_AT45, 4, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);

	return AT45_NO_ERROR;
}


/**
 * @brief  Program a page of up to 256 bytes on AT45
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @param  AT45_Adress Pointer to target address (will be incremented)
 * @param  AT45_Data Pointer to data buffer
 * @param  Data_Size Size in bytes (must be <= 256)
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Page_Program(AT45_HW_InitTypeDef *AT45_Handler, uint32_t *AT45_Adress, uint8_t *AT45_Data, uint32_t Data_Size)
{

	if(Data_Size > 256) return AT45_HAL_ERROR; // Excedeu o limite de 256 byts por page

	if(Data_Size == 256 && (((*AT45_Adress)& 0xFF) != 0x00)) return AT45_HAL_ERROR; // Para programar uma page completa, o endereço lsb deve ser sempre 0

	uint8_t SPITransmitData_AT45[4];
	SPITransmitData_AT45[0] = AT45_PAGE_PROGRAM;
	SPITransmitData_AT45[1] = (((*AT45_Adress) >> 16) & 0x7F); //com dummy 0
	SPITransmitData_AT45[2] = (((*AT45_Adress) >> 8) & 0xFF);
	SPITransmitData_AT45[3] = ((*AT45_Adress)& 0xFF);

	enableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, SPITransmitData_AT45, 4, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, AT45_Data, Data_Size, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);

	*AT45_Adress += Data_Size;

	return AT45_NO_ERROR;
}

/**
 * @brief  Read data from memory starting at specified address
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @param  AT45_Adress Address to read from
 * @param  AT45_Data Pointer to destination buffer
 * @param  AT45_Number_Bytes Number of bytes to read
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Read_Data(AT45_HW_InitTypeDef *AT45_Handler, uint32_t AT45_Adress, uint8_t *AT45_Data, uint32_t AT45_Number_Bytes)
{

	uint8_t SPITransmitData_AT45[4];
	uint8_t SPITransmitDummyData_AT45[4] = {0x00, 0x00, 0x00, 0x00};
	SPITransmitData_AT45[0] = AT45_READ_BYTES;
	SPITransmitData_AT45[1] = (((AT45_Adress) >> 16) & 0x7F); // com dummy 0
	SPITransmitData_AT45[2] = (((AT45_Adress) >> 8) & 0xFF);
	SPITransmitData_AT45[3] = ((AT45_Adress)& 0xFF);

	enableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, SPITransmitData_AT45, 4, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	// REQUIRED 4 DUMMY BYTES
	if(HAL_SPI_Transmit(AT45_Handler->SPIhandler, SPITransmitDummyData_AT45, 4, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
			disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
			return AT45_HAL_ERROR;
	}
	if(HAL_SPI_Receive(AT45_Handler->SPIhandler, AT45_Data, AT45_Number_Bytes, AT45_Handler->SPI_Timeout) != HAL_OK)
	{
		disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);
		return AT45_HAL_ERROR;
	}
	disableCS_AT45(AT45_Handler->CS_GPIOport, AT45_Handler->CS_GPIOpin);

	return AT45_NO_ERROR;
}

/**
 * @brief  Enables chip select (active low)
 * @param  CS_GPIOport GPIO port of chip select pin
 * @param  CS_GPIOpin GPIO pin number
 * @retval None
 */
void enableCS_AT45(GPIO_TypeDef *CS_GPIOport, uint16_t CS_GPIOpin){
  HAL_GPIO_WritePin(CS_GPIOport, CS_GPIOpin, GPIO_PIN_RESET);
}

/**
 * @brief  Disables chip select (active low)
 * @param  CS_GPIOport GPIO port of chip select pin
 * @param  CS_GPIOpin GPIO pin number
 * @retval None
 */
void disableCS_AT45(GPIO_TypeDef *CS_GPIOport, uint16_t CS_GPIOpin){
  HAL_GPIO_WritePin(CS_GPIOport, CS_GPIOpin, GPIO_PIN_SET);
  //CS_GPIOport->BSRR = CS_GPIOpin;
}

