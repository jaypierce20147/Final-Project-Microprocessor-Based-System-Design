/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "font_complete.h"
#include "image.smirk.RGB.h"
#include "image.photo.RGB (1).h"
#include "image.broly (1).h"
#include "image.dinosaur (1).h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */


// Display dimensions
#define NUMROWS 160
#define NUMCOLS 128
// Common 16-bit RGB colors: bbbbb gggggg rrrrr
#define BLACK 0x0000 // 00000 000000 00000
#define WHITE 0xFFFF // 11111 111111 11111 (red + green + blue)
#define RED 0x001F // 00000 000000 11111
#define GREEN 0x07E0 // 00000 111111 00000
#define BLUE 0xF800 // 11111 000000 00000
#define CYAN 0xFFE0 // 11111 111111 00000 (green + blue)
#define MAGENTA 0xF81F // 11111 000000 11111 (red + blue)
#define YELLOW 0x07FF // 00000 111111 11111 (red + green)
#define ORANGE 0x041F // 00000 100000 11111 (red + 50% green)
#define PURPLE 0x8010 // 10000 000000 10000 (50% red + 50% blue)
#define GRAY 0x8410 // 10000 100000 10000 (50% red + 50% green + 50% blue)
#define LIGHTGRAY 0xC618 // 11000 110000 11000 (75% red + 75% green + 75% blue)
#define DARKGRAY 0x4208 // 01000 010000 01000 (25% red + 25% green + 25% blue)

// ST7735 command codes
#define SWRESET 0x01
#define SLPOUT 0x11
#define COLMOD 0x3A
#define MADCTL 0x36
#define DISPON 0x29
#define CASET 0x2A
#define RASET 0x2B
#define RAMWR 0x2C
#define COLOR_MODE_16BIT 0x05
#define MADCTL_DEFAULT 0xC8


/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi2;

/* USER CODE BEGIN PV */

uint16_t cursor_x = 0; // start at left
uint16_t cursor_y = 0; // start at top


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI2_Init(void);
/* USER CODE BEGIN PFP */

void ST7735_WriteData(uint8_t data[], uint16_t size);
void ST7735_WriteCommand(uint8_t cmd);
void ST7735_Init(void);
void ST7735_SetAddressWindow(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd);
void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color);
void ST7735_DrawScreen(uint16_t frame[NUMROWS][NUMCOLS]);
void ST7735_UpdateCharCursor(uint16_t x, uint16_t y);
void ST7735_PrintChar(char character);
void ST7735_PrintString(char* string);


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */

  ST7735_Init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  // Create variable to check if The alarmed was pressed or not

  // I wrote this code start
  uint8_t Armed_Status = 0;
  uint8_t screen_update = 1;

  while (1)
  {
	  // read all the inputs
	  uint8_t Armed = HAL_GPIO_ReadPin(ArmButton_GPIO_Port, ArmButton_Pin);
 	  uint8_t Disarmed = HAL_GPIO_ReadPin(DisarmButton_GPIO_Port, DisarmButton_Pin);
 	  uint8_t Switch1 = HAL_GPIO_ReadPin(FrontSensor_GPIO_Port, FrontSensor_Pin);
 	  uint8_t Switch2 = HAL_GPIO_ReadPin(BackSensor_GPIO_Port, BackSensor_Pin);
 	  uint8_t Switch3 = HAL_GPIO_ReadPin(WindowSensor_GPIO_Port, WindowSensor_Pin);
 	  uint8_t MotionSensor = HAL_GPIO_ReadPin(MOTION_GPIO_Port, MOTION_Pin);



 	  // Check if the button is pushed
 	  if(Armed == GPIO_PIN_RESET)
 	  {
 		  // Turn on LED2 on the nucleo board to show its armed
 		  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);

 		  // Draw the image
 		  ST7735_DrawScreen((uint16_t (*)[NUMCOLS])SMIRK_IMAGE);

 		  // Tell the user it is armed
 		  ST7735_UpdateCharCursor(0, 0); // Start in the top left of the screen
 		  ST7735_PrintString(" System Armed ");

 		  // Set status so only 1 image displays after this one
 		  Armed_Status = 1;

 	  }

 	  // check if any of the switches are disconnected


 	  if(Armed_Status == 1)
 	  {
 		  if((Switch1 == GPIO_PIN_SET) || (Switch2 == GPIO_PIN_SET) || (Switch3 == GPIO_PIN_SET))
 	  	  	  {

 			  // Create a gate so the image only prints once
 			  if(screen_update)
 			  {

 				  // Draw the image
 			  ST7735_DrawScreen((uint16_t (*)[NUMCOLS])BROLY_IMAGE);



 			 // Display the message when any of the switches are disconnected
 			 ST7735_UpdateCharCursor(0, 0); // Start in the top left of the screen
 			 ST7735_PrintString(" System triggered by switches! ");

 			 // Update so nothing reprints until disarmed
 			screen_update = 0;

 	  	  	  }

 	  	  	  }

 		  // Detect if the motion sensor was triggered
 		  if(MotionSensor == GPIO_PIN_SET)
 	  	  	  {
 			  	  if(screen_update)
 			  	  {
 		  	  	  //Display the image when the motion sensor was triggered
 		  	  	  ST7735_DrawScreen((uint16_t (*)[NUMCOLS])DINOSAUR_IMAGE);

 		  	  	  // Display the message that the motion sensor was triggered
 		  	  	  ST7735_UpdateCharCursor(0, 0); // Start in the top left of the screen
 		  	  	  ST7735_PrintString("Motion Sensor Triggered!");

 		  	  	  // Lock the screen update gate so it doesnt keep printing it
 		  	  	  screen_update = 0;

 			  	  }
 	  	  	  }
   	   }





  // Check if the system is disarmed
  if(Disarmed == GPIO_PIN_RESET)
  {

	  Armed_Status = 0;

	  // Turn off LED2
	  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

	  // draw the image

	  ST7735_DrawScreen((uint16_t (*)[NUMCOLS])PHOTO_IMAGE);

	  // Display a message saying the alarm is disarmed
	  ST7735_UpdateCharCursor(0, 0); // Start in the top left of the screen
	  ST7735_PrintString(" System disarmed :) ");

	  // reset the screen update variable so it can draw again
	  screen_update = 1;

  }

    /* UCODE END WHILE */

    /* USER CODE BEGIN 3 */

  // I wrote this code end
   }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|RST_Pin|DC_Pin|CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : ArmButton_Pin */
  GPIO_InitStruct.Pin = ArmButton_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(ArmButton_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : DisarmButton_Pin FrontSensor_Pin BackSensor_Pin */
  GPIO_InitStruct.Pin = DisarmButton_Pin|FrontSensor_Pin|BackSensor_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin RST_Pin DC_Pin CS_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|RST_Pin|DC_Pin|CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : WindowSensor_Pin */
  GPIO_InitStruct.Pin = WindowSensor_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(WindowSensor_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : MOTION_Pin */
  GPIO_InitStruct.Pin = MOTION_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(MOTION_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/**
 * @brief Transmits the provided bytes as data to the ST7735 over SPI1
 * @param data: the array of data / pointer to where the data starts
 * @param size: the number of bytes of data to transit
 * @retval None
 */
void ST7735_WriteData(uint8_t data[], uint16_t size) {
 // Change the DC (Data/Command) pin to "Data" mode
 HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, 1);
 // Send the data
 HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, 0); // select the device
 HAL_SPI_Transmit(&hspi2, data, size, HAL_MAX_DELAY); // transmit bytes
 HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, 1); // deselect the device
}

/**
 * @brief Transmits the provided byte as a command to the ST7735 over SPI1
 * @param cmd: the 1-byte command to transmit
 * @retval None
 */
void ST7735_WriteCommand(uint8_t cmd) {
// Change DC (Data/Command) pin to "Command" mode
 HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, 0);
 // Send the command
 HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, 0); // select the device
 HAL_SPI_Transmit (&hspi2, &cmd, 1, HAL_MAX_DELAY); // transmit byte
 HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, 1); // deselect the device
}

void ST7735_DrawRGB565Image(const uint16_t *image,
                            uint16_t width,
                            uint16_t height)
{
    uint8_t row_data[128 * 2];

    ST7735_SetAddressWindow(
        0,
        0,
        width - 1,
        height - 1
    );

    for (uint16_t y = 0; y < height; y++)
    {
        for (uint16_t x = 0; x < width; x++)
        {
            uint16_t color =
                image[y * width + x];

            row_data[x * 2] =
                color >> 8;

            row_data[(x * 2) + 1] =
                color & 0xFF;
        }

        ST7735_WriteData(
            row_data,
            width * 2
        );
    }
}


/**
 * @brief Initializes the ST7735 over SPI1 with startup commands
 * @param None
 * @retval None
 */
void ST7735_Init(void) {
 // Perform a hardware reset (reset low pulse)
 HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_RESET); // RST pin low
 HAL_Delay(5); // wait 5ms
 HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_SET); // RST pin high
 HAL_Delay(5); // wait 5ms
 // Perform a software reset
 ST7735_WriteCommand(SWRESET); // send a SWRESET (Software reset) command
 HAL_Delay(150);
 // Wake the display (exit low-power sleep mode)
 ST7735_WriteCommand(SLPOUT); // Send a SLPOUT (Sleep out) command
 HAL_Delay(150);
 // Enter "Interface Pixel Format" mode and set to 16-bit color
 ST7735_WriteCommand(COLMOD); // Send a COLMOD (Color Mode) command
 uint8_t colorMode = 0x05; // color mode = 16-bit/pixel
 ST7735_WriteData(&colorMode, 1); // send color mode value as a data message
 // Enter "Memory Data Access Control" mode and set to row/column order
 ST7735_WriteCommand(MADCTL); // Send a MADCTL (Memory Access Data Control) command
 uint8_t accessMode = 0xC8; // access mode = row/column order
 ST7735_WriteData(&accessMode, 1); // send access mode value as a data message
 // Turn on display
 ST7735_WriteCommand(DISPON); // send a DISPON (Display On) command
 HAL_Delay(10);
}

/**
 * @brief Specifies the address window where the next pixel data will go
 * @param xStart: the starting x address
 * @param yStart: the starting y address
 * @param xEnd: the ending x address
 * @param yEnd: the ending y address
 * @retval None
 */
void ST7735_SetAddressWindow(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd) {
 // Early exit if any dimensions are out of bounds
 if ((xStart > xEnd) || (yStart > yEnd) || (xEnd >= NUMCOLS) || (yEnd >= NUMROWS))
 return;
 // Adjust x,y internal offsets if needed by changing the zeros below:
 xStart += 0;
 xEnd += 0;
 yStart += 0;
 yEnd += 0;
 // Data array for configuration data
 uint8_t address[4];
 // Set column start/end
 ST7735_WriteCommand(0x2A); // Enter "Column address set" mode
 address[0] = xStart >> 8; // upper 8 bits of x starting address
 address[1] = xStart & 0xFF; // lower 8 bits of x starting address
 address[2] = xEnd >> 8; // upper 8 bits of x ending address
 address[3] = xEnd & 0xFF; // lower 8 bits of x ending address
 ST7735_WriteData(address, 4); // Transmit the 4 bytes of parameter data
 // Set row start/end
 ST7735_WriteCommand(0x2B); // Enter "Row address set" mode
 address[0] = yStart >> 8; // upper 8 bits of y starting address
 address[1] = yStart & 0xFF; // lower 8 bits of y starting address
 address[2] = yEnd >> 8; // upper 8 bits of y ending address
 address[3] = yEnd & 0xFF; // lower 8 bits of y ending address
 ST7735_WriteData(address, 4); // Transmit the 4 bytes of parameter data
 // Get ready to send pixel data
 ST7735_WriteCommand(0x2C); // Enter "RAM Write" mode (pixel writing mode)
}

/**
 * @brief Updates a specified pixel to a specified color
 * @param x: the x address of the pixel
 * @param y: the y address of the pixel
 * @param color: two-byte color value (bbbbb gggggg rrrrr)
 * @retval None
 */
void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color) {
 // Early exit if (x,y) is out of bounds
 if ((x >= NUMCOLS) || (y >= NUMROWS)) return;
 // Single pixel, so start and stop on the same (x,y) pixel
 ST7735_SetAddressWindow(x, y, x, y);
 // Organize the color as a two-byte value
 uint8_t pixelData[2] = { color >> 8, color & 0xFF }; // swap for Big Endian
 // Send the data
 ST7735_WriteData(pixelData, 2);
}

/**
 * @brief Redraws the entire ST7735 display with provided frame
 * @param frame: the 2-dimensional array of 16-bit pixel colors
 * @retval None
 */
void ST7735_DrawScreen(uint16_t frame[NUMROWS][NUMCOLS]) {
 // Select entire display
 ST7735_SetAddressWindow(0, 0, NUMCOLS-1, NUMROWS-1);
 // Transmit entire frame to display
 ST7735_WriteData((uint8_t*) frame, NUMROWS*NUMCOLS*2);
}

/**
 * @brief Updated the character cursor
 * @param x: the desired x coordinate (0 to 127)
 * @param y: the desired y coordinate (0 to 159)
 * @retval 0: success, 1: failure
 */
void ST7735_UpdateCharCursor(uint16_t x, uint16_t y){
 // Update
 cursor_x = x;
 cursor_y = y;
 // Perform any necessary wrap-around
 if (cursor_x > (NUMCOLS-8)){ // cursor goes off the right
 cursor_x = 0; // wrap back to left
 cursor_y += 8; // move cursor down one row
 }
 if (cursor_y > (NUMROWS-9)){ // cursor goes off the bottom
 cursor_x = 0;
 cursor_y = 0; // wrap back to top
 }
}

/**
 * @brief Draws an 8x8 character to the ST7735 (black on white) using the cursor
 * @param character: the ASCII value of the character to print (' ' through '~')
 * @retval None
 */
void ST7735_PrintChar(char character) {
 // Early exit if character is not supported
 if ((character < ' ') || (character > '~')) return;
 // Realign ASCII character to start of font table
 int fontIndex = character - 0x20; // 0x20 is where printable characters begin in ASCII
 // Get character data from font table
 const uint8_t* characterData = fontTable[fontIndex];
 // Set address window for 8x8 character
 ST7735_SetAddressWindow(cursor_x, cursor_y, cursor_x + 7, cursor_y + 7);
 // Process each row of the character, one at a time
 for (int row = 0; row < 8; row++) {
 // Get the data for the current row from the character array
 uint8_t rowData = characterData[row];
 // Process each pixel in the row (left to right, msb to lsb)
 for (int col = 7; col >= 0; col--) {
 // See if that pixel is black (1) or white (0)
 uint16_t color;
 if ((rowData & (1 << col)) == 0){ // bitmask one bit at a time
 color = WHITE;
 } else {
 color = BLACK;
 }
 // Transmit pixel data
 uint8_t pixelData[2] = { color >> 8, color & 0xFF }; // swap for Big Endian
 ST7735_WriteData(pixelData, 2); // send the data
 }
 }
 // Move cursor to next character window
 ST7735_UpdateCharCursor(cursor_x+8, cursor_y);
}

/**
 * @brief Draws the characters (A-Z) from string to display
 * @param x: the x coordinate of the top-left corner (0 to NUMCOLS-8)
 * @param y: the y coordinate of the top-left corner (0 to NUMROWS-8)
 * @param string: the character array
 * @retval None
 */
void ST7735_PrintString(char* string) {
 // Print each character, one at a time
 for (int i = 0; string[i] != '\0'; i++){
 ST7735_PrintChar(string[i]);
 }
}



/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
