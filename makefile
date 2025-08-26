FILE  = main
FILE2 = cFunctions
FILE3 = transformation

every: $(FILE).o $(FILE2).o $(FILE3).o
	gcc -m64 -o $(FILE) $(FILE).o $(FILE2).o $(FILE3).o

$(FILE).o: $(FILE).asm
	nasm -f elf64 -l $(FILE).lst $(FILE).asm

$(FILE2).o: $(FILE2).c
	gcc -c $(FILE2).c -o $(FILE2).o

$(FILE3).o: $(FILE3).asm
	nasm -f elf64 $(FILE3).asm -o $(FILE3).o

run: $(FILE)
	./$(FILE)

valgrind: every
	valgrind --leak-check=full --track-origins=yes ./$(FILE)

clean:
	rm -f *.o *.lst $(FILE)