# --- Configurazione Percorsi ---
SRC_DIRS = kernel arch drivers lib
INCLUDES = $(patsubst %, -I%, $(shell find $(SRC_DIRS) -type d))

# --- Sorgenti del Kernel ---
SOURCES_C   = $(shell find $(SRC_DIRS) -name '*.c')
SOURCES_ASM = $(shell find $(SRC_DIRS) -name '*.asm')
OBJECTS     = $(SOURCES_C:.c=.o) $(SOURCES_ASM:.asm=.o)

# --- Sorgenti dei Moduli ---
MODULES_SOURCES_C   = $(wildcard modules/*.c)
MODULES_SOURCES_ASM = $(wildcard modules/*.asm)

MODULES_BINS = $(MODULES_SOURCES_C:modules/%.c=iso/modules/%.bin) \
               $(MODULES_SOURCES_ASM:modules/%.asm=iso/modules/%.bin)

# --- Toolchain ---
CC = gcc
AS = nasm
LD = ld

GCC_INTERNAL_INC = $(shell $(CC) -m32 -print-file-name="include")

# Aggiunto -O2 per ottimizzazioni base (opzionale ma consigliato)
CFLAGS = -m32 -ffreestanding -fno-builtin -fno-stack-protector -g \
         -nostdlib -nostdinc -Wall -Wextra $(INCLUDES) -I$(GCC_INTERNAL_INC)

ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld

# --- Regole ---
.PHONY: all modules clean clean_objs run

all: os.iso

kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o kernel.elf

modules: $(MODULES_BINS)

# Regola per moduli C (importante il -c e l'oformat binary)
iso/modules/%.bin: modules/%.c
	@mkdir -p iso/modules
	$(CC) $(CFLAGS) -c $< -o modules/$*.o
	$(LD) -m elf_i386 -Ttext 0x0 --oformat binary modules/$*.o -o $@

# Regola per moduli ASM
iso/modules/%.bin: modules/%.asm
	@mkdir -p iso/modules
	$(AS) $(ASFLAGS) $< -o modules/$*.o
	$(LD) -m elf_i386 -Ttext 0x0 --oformat binary modules/$*.o -o $@

# Regole generiche per gli oggetti del kernel
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

# --- ISO e QEMU ---
os.iso: kernel.elf modules
	@mkdir -p iso/boot/grub
	cp kernel.elf iso/boot/kernel.elf
	cp menu.lst iso/boot/grub/menu.lst
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot \
                -boot-load-size 4 -A os -input-charset utf8 -quiet \
                -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -cdrom os.iso -d cpu_reset -D qemu.log -monitor stdio -m 512M

clean_objs:
	find . -name "*.o" -type f -delete
	rm -f kernel.elf
	rm -f modules/*.o

clean: clean_objs
	rm -rf iso/boot/kernel.elf iso/modules
	rm -f os.iso qemu.log

debug: os.iso
	qemu-system-i386 -s -S -cdrom os.iso -d int,cpu_reset -D qemu.log -monitor stdio -m 512M