MCU       := atmega32
F_CPU     := 16000000UL
TARGET    := line_follower
CC        := avr-gcc
OBJCOPY   := avr-objcopy
SIZE      := avr-size

SRC       := src/main.c src/motor.c src/line_follower.c
OBJ       := $(SRC:.c=.o)

CFLAGS    := -std=gnu11 -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os \
             -Wall -Wextra -Werror -Iinclude -ffunction-sections -fdata-sections
LDFLAGS   := -mmcu=$(MCU) -Wl,--gc-sections

.PHONY: all clean size
all: $(TARGET).hex

$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

size: $(TARGET).elf
	$(SIZE) $<

clean:
	rm -f $(OBJ) $(TARGET).elf $(TARGET).hex
