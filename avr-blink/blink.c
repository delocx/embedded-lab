#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB |= (1 << DDB5); // make PB5 an ouput (uno pin 13)
    while (1) {
        PORTB ^= (1 << PORTB5); // flip the LED on/off
        _delay_ms(999);
    }
}
