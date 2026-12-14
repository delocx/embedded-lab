MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0
BAUD = 115200
TARGET = toggle

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall

all: $(TARGET).hex

$(TARGET).elf: $(TARGET).c
	avr-gcc $(CFLAGS) -o $@ $<

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@
	avr-size $<

flash: $(TARGET).hex
	avrdude -c arduino -p m328p -P $(PORT) -b $(BAUD) -U flash:w:$<

clean:
	rm -f *.elf *.hex

.PHONY: all flash clean
