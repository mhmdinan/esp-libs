#pragma once

#include "driver/gpio.h"

class LiquidCrystalDisplay
{
private:
    gpio_num_t rs, rw, en;
    gpio_num_t datapins[8];
    uint8_t _cols, _rows;

    void pulseEnable();
    void sendNibble(uint8_t nibble, bool isData);
    void sendByte(uint8_t byte, bool isData);
    void sendCommand(uint8_t cmd);

public:
    LiquidCrystalDisplay(gpio_num_t rs, gpio_num_t en,
            gpio_num_t d4, gpio_num_t d5,
            gpio_num_t d6, gpio_num_t d7,
            uint8_t cols = 16, uint8_t rows = 2);


    ~LiquidCrystalDisplay();

    esp_err_t begin();

    esp_err_t clear();
    esp_err_t home();
    esp_err_t setCursor(uint8_t col, uint8_t row);
    esp_err_t print(const char* str);
    esp_err_t printf(const char* format, ...);

    esp_err_t display(bool on = true);
    esp_err_t cursor(bool on = true);
    esp_err_t blink(bool on = true);
    esp_err_t scrollLeft();
    esp_err_t scrollRight();

    esp_err_t createChar(uint8_t location, const uint8_t charmap[8]);
    esp_err_t write(uint8_t location);
    esp_err_t backlight(bool on);
};