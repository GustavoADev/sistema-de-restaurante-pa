#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define result(type) \
	typedef struct { \
       		bool status; \
		type value; \
	} result_##type


typedef void(*parser)(void *, void (*callback));

typedef struct {
	
} encoder;

typedef struct {

} decoder;

typedef struct {
	encoder e;
	decoder d;
	parser p;
} codec;

void parse(char* csvText, void (*cb)(char) ) {
	bool endOfLine = false;
	int i = 0;
	while (true){
		char c = csvText[i];
		if (c == '\0') break; 

		printf("%c", c);
		
		(*cb)(c);

		i++;
	}
	printf("End of parse.\n");
}


typedef struct {
	void * value;
} csv;


void salvarClientes(struct cliente c[]) {
