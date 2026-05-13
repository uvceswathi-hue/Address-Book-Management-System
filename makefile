address_Book.exe : main.o file.o contact.o populate.o
	gcc -o address_Book.exe main.o file.o contact.o populate.o
main.o : main.c
	gcc -c main.c
file.o : file.c
	gcc -c file.c
contact.o : contact.c
	gcc -c contact.c
populate.o : populate.c
	gcc -c populate.c
clean : 
	rm *.exe*.o