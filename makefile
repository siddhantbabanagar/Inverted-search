inverted: main.o create.o display.o search.o update.o save.o
	gcc -o inverted main.o create.o display.o search.o update.o save.o

main.o: main.c inverted.h
	gcc -c main.c

create.o: create.c inverted.h
	gcc -c create.c

display.o: display.c inverted.h
	gcc -c display.c

search.o: search.c inverted.h
	gcc -c search.c

update.o: update.c inverted.h
	gcc -c update.c

save.o: save.c inverted.h
	gcc -c save.c

clean:
	rm -f *.o inverted
