#ifndef BOARD_H
#define BOARD_H

void board_init(void);
void board_led_on(void);
void board_led_off(void);
void board_uart_write(const char *text);

#endif