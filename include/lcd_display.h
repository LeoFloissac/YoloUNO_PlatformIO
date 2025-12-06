#ifndef __LCD_DISPLAY_TASK_H__
#define __LCD_DISPLAY_TASK_H__

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "global.h"   

void lcd_display(void *pvParameters);

#endif