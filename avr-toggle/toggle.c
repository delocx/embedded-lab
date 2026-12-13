#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB |= (1 << DDB5);
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PORTD2);

    uint8_t was_pressed = 0; // remembers the button from the last loop (1 = pressed)

    while (1) {
        uint8_t is_pressed = !(PIND & (1 << PIND2));

        if (is_pressed != was_pressed)
        {
            _delay_ms(25);
            is_pressed = !(PIND & (1 << PIND2));

            if (!was_pressed && is_pressed)
            {
                PORTB ^= (1 << PORTB5);
            }

            was_pressed = is_pressed;
        }
    }
}
