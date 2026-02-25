target remote :1234
symbol-file kernel.elf
set architecture i386

break kmain

echo \n--- GDB collegato ---\n