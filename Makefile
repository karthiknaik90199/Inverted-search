inverted_search: main.o create_database.o display_database.o search_database.o update_database.o load_database.o save_database.o validation.o
	gcc -o inverted_search main.o create_database.o display_database.o search_database.o update_database.o load_database.o save_database.o validation.o

main.o: main.c
	gcc -c main.c

create_database.o: create_database.c
	gcc -c create_database.c

display_database.o: display_database.c
	gcc -c display_database.c

search_database.o: search_database.c
	gcc -c search_database.c

update_database.o: update_database.c
	gcc -c update_database.c

load_database.o: load_database.c
	gcc -c load_database.c

save_database.o: save_database.c
	gcc -c save_database.c

validation.o: validation.c
	gcc -c validation.c

clean:
	rm -f *.o inverted_search
