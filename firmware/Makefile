# Makefile cho Linux / MSYS2 / Git Bash (can avr-gcc va avrdude trong PATH).
# Tren Windows dung tools/build.ps1 va tools/flash.ps1 cung duoc.
#
#   make LAB=labs/01_gpio_led          build 1 bai
#   make LAB=labs/01_gpio_led flash    build va nap qua USBasp (chi ghi Flash)
#   make all-labs                      build tat ca
#   make ... EXTRA=-DLCD_USE_I2C=1     LCD gan module I2C thay cho LCD song song o J7
#   make clean LAB=labs/01_gpio_led
#
# Makefile nay KHONG co lenh ghi fuse/lock.

MCU     ?= atmega16
F_CPU   ?= 1000000UL
LAB     ?= labs/01_gpio_led

CC      = avr-gcc
AR      = avr-ar
OBJCOPY = avr-objcopy
SIZE    = avr-size
AVRDUDE = avrdude

CFLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu99 -Wall -Wextra \
          -ffunction-sections -fdata-sections -Icommon \
          $(EXTRA) $(shell cat $(LAB)/cflags.txt 2>/dev/null)

NAME    = $(notdir $(LAB))
OUT     = $(LAB)/build
COMMON  = $(wildcard common/*.c)
OBJS    = $(patsubst common/%.c,$(OUT)/%.o,$(COMMON))
SRC     = $(wildcard $(LAB)/*.c)

.PHONY: all flash clean all-labs

all: $(OUT)/$(NAME).hex

$(OUT)/%.o: common/%.c $(wildcard common/*.h)
	@mkdir -p $(OUT)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/libkit.a: $(OBJS)
	rm -f $@
	$(AR) rcs $@ $^

$(OUT)/$(NAME).elf: $(SRC) $(OUT)/libkit.a
	$(CC) $(CFLAGS) $(SRC) -o $@ -Wl,--gc-sections,-Map=$(OUT)/$(NAME).map -L$(OUT) -lkit
	$(SIZE) --format=avr --mcu=$(MCU) $@

$(OUT)/$(NAME).hex: $(OUT)/$(NAME).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

flash: $(OUT)/$(NAME).hex
	$(AVRDUDE) -c usbasp -p m16 -B 32 -e -U flash:w:$<:i

clean:
	rm -rf $(OUT)

all-labs:
	@for d in labs/*/ tests/*/; do $(MAKE) --no-print-directory LAB=$${d%/} || exit 1; done
