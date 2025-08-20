# AT45 STM32 HAL Driver

C driver library for the AT45DB641E serial flash memory.  
Designed for STM32 microcontrollers using the STM32 HAL library and SPI interface.

---

## **Features**

- Verify device ID  
- Read status register  
- Configure page size to 256 bytes  
- Perform full chip erase  
- Program pages up to 256 bytes  
- Read data from memory  
- SPI communication with chip select control  
- Basic error handling  

---

## **Requirements**

- STM32 MCU with STM32 HAL library  
- SPI hardware interface connected to AT45DB641E memory  
- Basic experience with embedded C and STM32CubeIDE or similar  

---

**Note:**  
This driver includes `#include "stm32f4xx_hal.h"` in the header files and is configured for STM32F4 series.  
If you intend to reuse the code for other STM32 families, please adjust the HAL include and any hardware-specific settings accordingly.

## **Quick Start**

1. Add driver files to your project

Include `AT45.c` and `AT45.h` in your STM32 project source folder.

2. Configure your hardware

Set up SPI peripheral and GPIO pins for SPI and Chip Select (CS) according to your board schematic.

3. Initialize driver handle structure

```c
AT45_HW_InitTypeDef AT45_Handle = {
    .SPIhandler = &hspi1,             // Your SPI handle configured in your project
    .CS_GPIOport = GPIOA,             // GPIO port of CS pin
    .CS_GPIOpin = GPIO_PIN_4,         // GPIO pin of CS
    .SPI_Timeout = 100                // SPI timeout in milliseconds
};
```

4. Verify memory connection

```c
if (AT45_ID_Verify(&AT45_Handle) != AT45_NO_ERROR) {
    // Handle error: memory not detected
}
```

5. Configure memory settings

```c
if (AT45_Set_Page_Size_256(&AT45_Handle) != AT45_NO_ERROR) {
    // Handle error: failed to set page size
}
```

6. Program and read memory

```c
uint8_t data_to_write[256] = {0x00};  // Example data
uint32_t address = 0;

if (AT45_Page_Program(&AT45_Handle, &address, data_to_write, 256) == AT45_NO_ERROR) {
    // Page programmed successfully
}

uint8_t read_buffer[256];
if (AT45_Read_Data(&AT45_Handle, 0, read_buffer, 256) == AT45_NO_ERROR) {
    // Data read successfully
}
```

---

## **API Overview**

- `AT45_ID_Verify()` — Verify memory presence  
- `AT45_Status()` — Read status register  
- `AT45_Set_Page_Size_256()` — Configure page size  
- `AT45_Chip_Erase()` — Perform full chip erase  
- `AT45_Page_Program()` — Program a page of memory  
- `AT45_Read_Data()` — Read memory data  
- `enableCS_AT45()` / `disableCS_AT45()` — Control SPI chip select  

---

## **License**

This project is licensed under the MIT License. See the LICENSE file for details.

---

## **Author**

Nathan Netzel  
Electrical Engineering Student - Londrina State University

