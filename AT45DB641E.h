/*
 * AT45.h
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

#ifndef INC_AT45_H_
#define INC_AT45_H_


#include "stm32f4xx_hal.h"


// --- Commands ---
#define AT45_READ_DEVICE_ID	0x9F
#define AT45_READ_STATUS	0xD7

#define AT45_SIZE_256_0		0x3D
#define AT45_SIZE_256_1		0x2A
#define AT45_SIZE_256_2		0x80
#define AT45_SIZE_256_3		0xA6

#define AT45_CHIP_ERASE_0	0xC7
#define AT45_CHIP_ERASE_1	0x94
#define AT45_CHIP_ERASE_2	0x80
#define AT45_CHIP_ERASE_3	0x9A

#define AT45_PAGE_PROGRAM	0x02
#define AT45_READ_BYTES		0xE8

// --- Status Register Bits ---
#define AT45_STATUS_PAGE_SIZE	0x00

// --- Device ID ---
#define AT45_Manufacturer_ID	0x1F
#define AT45_Device_ID_1		0x28
#define AT45_Device_ID_2		0x00

// --- SPI Timeout (ms) ---
#define AT45_Timeout	10

// --- Error Status Enum ---
typedef enum {
    AT45_NO_ERROR             = 0x00U, /**< No error */
    AT45_ERROR                = 0x01U, /**< Generic error */
    AT45_HAL_ERROR            = 0x02U, /**< HAL communication error */
    AT45_INV_REG_DATA_READ    = 0x03U, /**< Invalid data read from register */
    AT45_ID_VERIFY_ERROR      = 0x04U  /**< Device ID verification failed */
} AT45_Error_TypeDef;

// --- Hardware Initialization Structure ---
typedef struct {
    SPI_HandleTypeDef *SPIhandler; /**< Pointer to SPI handler */
    GPIO_TypeDef *CS_GPIOport;     /**< GPIO port for chip select */
    uint16_t CS_GPIOpin;           /**< GPIO pin for chip select */
    uint8_t SPI_Timeout;           /**< SPI timeout in milliseconds */
} AT45_HW_InitTypeDef;

// --- Internal State (optional) ---
typedef enum AT45States{
  AT45_STATE_BUSY,
  AT45_STATE_IDLE,
} AT45StateTypeDef;

// --- Function Prototypes ---

/**
 * @brief  Read the AT45 ID register and verify its value
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_ID_Verify(AT45_HW_InitTypeDef *);

/**
 * @brief  Read AT45 status register
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @param  AT45_Status Pointer to the variable where status will be stored
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Status(AT45_HW_InitTypeDef *, uint8_t *);

/**
 * @brief  Configure page size to 256 bytes
 * @note   Sends the 4-byte command to switch page size mode.
 *         Waits for internal processing and verifies the change via status register.
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Set_Page_Size_256(AT45_HW_InitTypeDef *);

/**
 * @brief  Perform a full chip erase operation on AT45
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Chip_Erase(AT45_HW_InitTypeDef *);

/**
 * @brief  Program a page of up to 256 bytes on AT45
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @param  AT45_Adress Pointer to target address (will be incremented)
 * @param  AT45_Data Pointer to data buffer
 * @param  Data_Size Size in bytes (must be <= 256)
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Page_Program(AT45_HW_InitTypeDef *, uint32_t *, uint8_t *, uint32_t);

/**
 * @brief  Read data from memory starting at specified address
 * @param  AT45_Handler Pointer to the AT45_HW_InitTypeDef structure
 * @param  AT45_Adress Address to read from
 * @param  AT45_Data Pointer to destination buffer
 * @param  AT45_Number_Bytes Number of bytes to read
 * @retval AT45_Error_TypeDef
 */
AT45_Error_TypeDef AT45_Read_Data(AT45_HW_InitTypeDef *, uint32_t , uint8_t *, uint32_t);

/**
 * @brief  Enable the chip select (CS) pin for SPI communication
 * @param  CS_GPIOport GPIO port of the CS pin
 * @param  CS_GPIOpin GPIO pin number of the CS pin
 */
void enableCS_AT45(GPIO_TypeDef *, uint16_t);

/**
 * @brief  Disable the chip select (CS) pin for SPI communication
 * @param  CS_GPIOport GPIO port of the CS pin
 * @param  CS_GPIOpin GPIO pin number of the CS pin
 */
void disableCS_AT45(GPIO_TypeDef *, uint16_t);


#endif /* INC_AT45_H_ */

