/*
 * stm_gpio.c
 *
 *  Created on: 1 avr. 2021
 *      Author: bonnetst
 */

#include "stm_gpio.h"
#include "stm_rcc.h"

void gpio_enable(int gpio)
{
    RCC->ahb4enr |= (1 << gpio);
    while (!(RCC->ahb4enr & (1 << gpio))) continue;
    volatile uint32_t __attribute__((unused)) dummy = GPIO[gpio].moder;
}

void gpio_setup(int gpio, int pin, int mode)
{
    GPIO[gpio].moder = (GPIO[gpio].moder & ~(3 << pin * 2)) | (mode << pin * 2);
    GPIO[gpio].otyper &= ~(1 << pin);
}

void gpio_set_alt(int gpio, int pin, int function)
{
    if (pin <= 7) {
        GPIO[gpio].afrl = (GPIO[gpio].afrl & ~(0xf << pin * 4)) | (function << pin * 4);
    } else {
        GPIO[gpio].afrh = (GPIO[gpio].afrh & ~(0xf << (pin - 8) * 4)) | (function << (pin - 8) * 4);
    }
}

void gpio_set_pull(int gpio, int pin, int config)
{
    if (config != GPIO_PULL_NONE) {
        GPIO[gpio].otyper |= (1 << pin);
    } else {
        GPIO[gpio].otyper &= ~(1 << pin);
    }

    GPIO[gpio].pupdr = (GPIO[gpio].pupdr & ~(3 << pin * 2)) | ((config & 3) << pin * 2);
}

void gpio_write(int gpio, int pin, int value)
{
    GPIO[gpio].odr = (GPIO[gpio].odr & ~(1 << pin)) | (value << pin);
}

int gpio_read(int gpio, int pin)
{
    return (GPIO[gpio].idr >> pin) & 1;
}

// --- Fonctions issues de MI11-Projet_1 (accès par lettre de port) ---
#include <stdint.h>

// Convertit une lettre de port ('A' à 'K') en index GPIO
static int port_letter_to_index(char port) {
    return port - 'A';
}

void gpio_init_letter(char port) {
    int gpio = port_letter_to_index(port);
    gpio_enable(gpio);
}

void gpio_mode_letter(char port, int bit, int dir) {
    int gpio = port_letter_to_index(port);
    int mode = (dir == 1) ? GPIO_MODE_INPUT : GPIO_MODE_OUTPUT;
    gpio_setup(gpio, bit, mode);
}

void gpio_set_letter(char port, int n, int value) {
    int gpio = port_letter_to_index(port);
    gpio_write(gpio, n, value);
}

int gpio_get_letter(char port, int bit) {
    int gpio = port_letter_to_index(port);
    return gpio_read(gpio, bit);
}

void gpio_toggle_letter(char port, int bit) {
    int gpio = port_letter_to_index(port);
    int val = gpio_read(gpio, bit);
    gpio_write(gpio, bit, !val);
}
