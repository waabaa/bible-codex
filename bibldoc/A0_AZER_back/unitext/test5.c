#include <stdio.h>

main(int argc, char *argv[])
{
 int i, l;
 char istr[5000];
 FILE *INF;

	if ( argc != 2 ) {
		printf("%s ют╥б\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "rb")) != NULL ) {
		l = fread(istr, 1, 4999, INF);
		for ( i = 0; i < l ; i++ ) {
			printf("%02x", (unsigned char)istr[i]);
			if ( istr[i] == '\n' ) putchar('\n');
		}
		fclose(INF);
	}
}

