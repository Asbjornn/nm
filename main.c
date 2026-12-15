#include <stdio.h>

int global_var = 42;
static int static_var = 10;

void hello(void) 
{
	if (static_var == 10)
		printf("Hello ELF!\n");
}

int	main(void) {
	hello();
	return 0;
}