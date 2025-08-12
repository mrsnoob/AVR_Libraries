FILE = main
SRC = src/
HEADER = SPI
HEADER2 = UART
DEVICE = atmega328p
PORT = /dev/ttyUSB0
FREQ = 16000000UL
GCC_FLAGS = -Os -Wall -mmcu=$(DEVICE) -DF_CPU=$(FREQ) 
COMPILER = avr-gcc
OBJCOPY = avr-objcopy -j .text -j .data -O ihex
INFO = avr-size --format=avr --mcu=$(DEVICE)
FLASH = avrdude -v -p atmega328p -c arduino -P $(PORT) -b 115200 -U flash:w:main.hex:i


$(FILE).hex: $(FILE).elf
	#CONVERCIÓN A IHEX
	$(OBJCOPY) $(FILE).elf $(FILE).hex
	$(INFO) $(FILE).elf

$(FILE).elf: $(FILE).o $(HEADER).o $(HEADER2).o
	#ENSAMBLE Y ENLAZADO
	$(COMPILER) $(GCC_FLAGS) $(FILE).o $(HEADER).o $(HEADER2).o -o $(FILE).elf #Multiples archivos
	#$(COMPILER) $(GCC_FLAGS) $(FILE).o -o $(FILE).elf	#Un archivo

$(FILE).o: $(FILE).c $(SRC)$(HEADER).c $(SRC)$(HEADER2).c
	#COMPILACIÓN
	$(COMPILER) $(GCC_FLAGS) -c $(FILE).c -o $(FILE).o #Archivo main
	$(COMPILER) $(GCC_FLAGS) -c $(SRC)$(HEADER).c -o $(HEADER).o #Libreria SPI
	$(COMPILER) $(GCC_FLAGS) -c $(SRC)$(HEADER2).c -o $(HEADER2).o #Libreria UART


clean:
	#LIMPIA TODO
	rm -v *.hex *.elf *.o

flash:
	$(FLASH)