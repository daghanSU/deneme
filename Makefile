PORT=COM4
MCU=atmega2560
PROGRAMMER=wiring
BAUD=115200

CFLAGS=-g -Wall -mcall-prologues -mmcu=$(MCU) -Os
LDFLAGS=-Wl,-gc-sections -Wl,-relax

CC=avr-gcc
TARGET=main

OBJECT_FILES=main.o display.o keypad.o

all: $(TARGET).hex

clean:
	del /Q *.o *.hex *.obj 2>nul || (exit /b 0)

%.hex: %.obj
	avr-objcopy -R .eeprom -O ihex $< $@

%.obj: $(OBJECT_FILES)
	$(CC) $(CFLAGS) $(OBJECT_FILES) $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

program: $(TARGET).hex
	avrdude -p $(MCU) -c $(PROGRAMMER) -P $(PORT) -b $(BAUD) -D -U flash:w:$(TARGET).hex:i