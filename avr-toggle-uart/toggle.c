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
    DDRB |= (1 << DDB5);
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PORTD2);

    uint8_t was_pressed = 0; // remembers the button from the last loop (1 = pressed)

    uart_init();

    while (1) {
        uint8_t is_pressed = !(PIND & (1 << PIND2));

        if (is_pressed != was_pressed)
        {
            _delay_ms(25);
            is_pressed = !(PIND & (1 << PIND2));

            if (!was_pressed && is_pressed)
            {
                PORTB ^= (1 << PORTB5);

                if (PORTB & (1 << PORTB5))
                {
                    uart_puts("LED on\r\n");
                }
                else
                {
                    uart_puts("LED off\r\n");
                }
            }

            was_pressed = is_pressed;
        }
    }
}
