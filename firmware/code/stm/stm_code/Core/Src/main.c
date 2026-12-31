#include "main.h"
#include "Lib/ili9341/ili9341.h"
#include "Lib/ili9341/fonts.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#define EFFECTS_COUNT 3
#define DELAY 50
#define FOOTSWITCHES 3

uint8_t curr_effect = 0;
uint8_t curr_value = 0;
uint8_t counter = 0;

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_SPI2_Init(void);

typedef struct {
  GPIO_TypeDef* port;
  uint16_t pin;
  uint8_t state;
  uint32_t last_time;
} Button_t;

typedef struct {
  uint8_t isActive;
  uint8_t values[6];
  uint8_t padding;
  const char* name;
} Effect_t;

Effect_t effects[EFFECTS_COUNT] = {
  {true, {50, 20, 10, 0, 0, 0}, 0, "FUZZ"},
  {true, {30, 40, 60, 0, 0, 0}, 0, "SOFT"},
  {true, {80, 10, 90, 0, 0, 0}, 0, "HARD"},
};

Button_t quick_actions_buttons[3] = {
  {GPIOF, GPIO_PIN_0, 1, 0}, // Menu
  {GPIOF, GPIO_PIN_1, 1, 0}, // Exit 
  {GPIOA, GPIO_PIN_0, 1, 0}, // Save
}; 

Button_t move_buttons[6] = {
  {GPIOA,  GPIO_PIN_1, 1, 0}, // 0: Move: Press
  {GPIOA,  GPIO_PIN_2, 1, 0}, // 1: Move: Bottom
  {GPIOA,  GPIO_PIN_3, 1, 0}, // 2: Move: Top
  {GPIOA,  GPIO_PIN_4, 1, 0}, // 3: Move: Left
  {GPIOA,  GPIO_PIN_5, 1, 0}, // 4: Move: Right
  {GPIOB, GPIO_PIN_10, 1, 0}, // 5: Move: Next
};

Button_t footswitches[FOOTSWITCHES] = {
  {GPIOA, GPIO_PIN_7, 1, 0}, // Footswitch: 0
  {GPIOA, GPIO_PIN_6, 1, 0}, // Footswitch: 1
  {GPIOA, GPIO_PIN_8, 1, 0}, // Footswitch: 2
};

uint32_t debounce_clk = 25;              // In ms
uint32_t debounce_clk_footswitches = 50; // In ms
int16_t encoder_count = 0;

int8_t readButtonGroup(Button_t buttons[], size_t size) {
  uint32_t now = HAL_GetTick();

  for (uint8_t i = 0; i < size; i++) {
    Button_t* curr_button = &buttons[i];

    uint8_t pin_state = HAL_GPIO_ReadPin(curr_button->port, curr_button->pin);
    if (pin_state != curr_button->state && (now - curr_button->last_time) > debounce_clk) {
      curr_button->last_time = now;
      curr_button->state = pin_state;

      if (curr_button->state == GPIO_PIN_RESET) {
        return i;
      }
    }
  }

  return -1;
}

uint8_t readFootswitchesGroup(Button_t footswitches[], size_t size, uint8_t toggled_list[]) {
  uint32_t now = HAL_GetTick();
  uint8_t toggled_count = 0;

  for (uint8_t i = 0; i < size; i++) {
    Button_t* curr_footswitch = &footswitches[i];

    uint8_t pin_state = HAL_GPIO_ReadPin(curr_footswitch->port, curr_footswitch->pin);
    if (pin_state != curr_footswitch->state && (now - curr_footswitch->last_time) > debounce_clk_footswitches) {
      curr_footswitch->last_time = now;
      curr_footswitch->state = pin_state;

      toggled_list[toggled_count] = i;
      toggled_count++;
    }
  }

  return toggled_count;
}

uint8_t last_enc_A = 1;
void readEncoder(void) {
  uint8_t curr_enc_A = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_11);

  if (last_enc_A == 1 && curr_enc_A == 0) {
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET) {
      if (encoder_count < 100) encoder_count++;
    } else {
      if (encoder_count > 0) encoder_count--;
    }
  }
  last_enc_A = curr_enc_A;
}

void sendThroughSPI(void) {
  const size_t spi_packet_size = 8 * EFFECTS_COUNT;
  uint8_t spi_packet[spi_packet_size];

  for (size_t i = 0; i < EFFECTS_COUNT; i++) {
    size_t offset = i * 8;

    spi_packet[0 + offset] = effects[i].isActive;
    spi_packet[1 + offset] = effects[i].values[0];
    spi_packet[2 + offset] = effects[i].values[1];
    spi_packet[3 + offset] = effects[i].values[2];
    spi_packet[4 + offset] = effects[i].values[3];
    spi_packet[5 + offset] = effects[i].values[4];
    spi_packet[6 + offset] = effects[i].values[5];
    spi_packet[7 + offset] = 0;
  }

  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
  HAL_SPI_Transmit(&hspi2, spi_packet, spi_packet_size, 100);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
}

void clear(void) {
  ILI9341_FillScreen(ILI9341_BLACK);
}

void drawMenu(void) {
  char buf[16];

  for (uint8_t i = 0; i < EFFECTS_COUNT; i++) {
    uint16_t bg = (i == curr_effect) ? ILI9341_BLUE : ILI9341_BLACK;
    ILI9341_WriteString(30 + (i * 65), 30, effects[i].name, Font_11x18, ILI9341_WHITE, bg);
  }

  for (uint8_t v = 0; v < 6; v++) {
    uint16_t x = 30 + ((v % 3) * 65);
    uint16_t y = (v < 3) ? 100 : 160;
    uint16_t color = (v == curr_value) ? ILI9341_YELLOW : ILI9341_WHITE;

    snprintf(buf, sizeof(buf), "%u", effects[curr_effect].values[v]);
    ILI9341_WriteString(x, y, buf, Font_11x18, color, ILI9341_BLACK);
  }
}

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();

  ILI9341_Init();
  clear();

  encoder_count = effects[curr_effect].values[curr_value];
  int16_t last_encoder = encoder_count;
  bool screen_dirty = true; 

  while (1)
  {

    int8_t move_btn = readButtonGroup(move_buttons, 6);
    if (move_btn != -1) {
      if (move_btn == 5) { 
        curr_value = (curr_value + 1) % 6;
      } else if (move_btn == 3) { 
        curr_effect = (curr_effect == 0) ? (EFFECTS_COUNT - 1) : (curr_effect - 1);
      } else if (move_btn == 4) { 
        curr_effect = (curr_effect + 1) % EFFECTS_COUNT;
      }
      encoder_count = effects[curr_effect].values[curr_value];
      last_encoder = encoder_count;
      screen_dirty = true;
    }

    readEncoder();
    if (encoder_count != last_encoder) {
      last_encoder = encoder_count;
      effects[curr_effect].values[curr_value] = (uint8_t)encoder_count;
      screen_dirty = true;
    }


    if (screen_dirty) {
      screen_dirty = false;
      drawMenu();
    }

    counter++;
    if (counter >= DELAY) {
      counter = 0;
      sendThroughSPI();
    }
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_SPI1_Init(void)
{
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_SPI2_Init(void)
{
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
}

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_6, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1|GPIO_PIN_2, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3

                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7
                          |GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  // PB0 = CS ekranu, PB1 = RES, PB2 = DC, PB6 = CS SPI2
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void Error_Handler(void) {
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
  void assert_failed(uint8_t *file, uint32_t line)
  {
  }
#endif