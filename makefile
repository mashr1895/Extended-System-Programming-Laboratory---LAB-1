all: count-words addresses menu_map

count-words: count-words.c
	gcc -g -Wall -o count-words count-words.c

addresses: addresses.c
	gcc -g -Wall -m32 -o addresses addresses.c

menu_map: menu_map.c
	gcc -g -Wall -m32 -o menu_map menu_map.c
.PHONY: clean
clean:
	rm -f count-words addresses menu_map