CC = arm-none-eabi-gcc

CFLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard 
LDFLAGS = -nostdlib -Wl,-T,linker/stm32f446re.ld

all : firmware.elf

main.o: src/main.c	
	$(CC) $(CFLAGS) -c $< -o $@

startup.o: startup/startup.s
	$(CC) $(CFLAGS) -c $< -o $@

firmware.elf: main.o startup.o
	$(CC) $(CFLAGS)	$(LDFLAGS)	$^ -Wl,-Map=firmware.map -o	$@

clean:
	rm -f *.o firmware.elf firmware.map
