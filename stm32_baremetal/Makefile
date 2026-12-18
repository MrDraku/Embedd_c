CC = arm-none-eabi-gcc

CFLAGS = -mcpu=cortex-m3 -mthumb
LDFLAGS = -nostdlib -Wl,-T,linker/stm32f103.ld

all : firmware.elf

main.o: src/main.c	
	$(CC) $(CFLAGS) -c $< -o $@

startup.o: startup/startup.s
	$(CC) $(CFLAGS) -c $< -o $@

firmware.elf: main.o startup.o
	$(CC) $(CFLAGS)	$(LDFLAGS)	$^ -Wl,-Map=firmware.map -o	$@

clean:
	rm -f *.o firmware.elf firmware.map
