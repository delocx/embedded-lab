#include <avr/io.h>
#include <util/delay.h>

void uart_init(void) {
    UBRR0H = 0;
    UBRR0L = 103;
    UCSR0B |= (1 << TXEN0);
}

void uart_putc(char c) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

void uart_puts(const char *s) {
    while (*s != '\0')
    {
        uart_putc(*s);
        s++;
    }
}

int main(void) {
    uart_init();
    while (1) {
        uart_puts("Hello from the UNO\r\n");
        _delay_ms(1000);
    }
}
