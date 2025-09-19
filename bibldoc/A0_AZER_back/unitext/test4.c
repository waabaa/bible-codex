#include <stdio.h>

main(int argc, char *argv[])
{
 int i, j, l;
 char istr[2000], ostr[2000], *p, *q;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) != NULL ) {
		if ( (OUTF=fopen(argv[2], "w")) != NULL ) {
			l = fread(istr, 1, 4999, INF);
			j = 0;
			for ( i = 0 ; i < l ; i++ ) {
				if ( j % 2 == 0 ) putchar(' ');
				if ( istr[i] == '\n' ) {
					printf("%02x\n", '\n');
					j = 0;
				}
				else {
					printf("%02x", (unsigned char)istr[i]);
					j++;
				}
			}
			fclose(OUTF);
		}
		fclose(INF);
	}
}


