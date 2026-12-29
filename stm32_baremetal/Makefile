CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

CFLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -g -O0
LDFLAGS = -nostdlib -Wl,-T,linker/stm32f446re.ld

all : firmware.bin 

main.o: src/main.c	
	$(CC) $(CFLAGS) -c $< -o $@

startup.o: startup/startup.s
	$(CC) $(CFLAGS) -c $< -o $@

firmware.elf: main.o startup.o
	$(CC) $(CFLAGS)	$(LDFLAGS)	$^ -Wl,-Map=firmware.map -o	$@

firmware.bin : firmware.elf 
	$(OBJCOPY) -O binary $< $@
flash : firmware.bin 
	cp $< /volumes/NOD_F446RE/

clean:
	rm -f *.o firmware.elf firmware.map firmware.bin 
