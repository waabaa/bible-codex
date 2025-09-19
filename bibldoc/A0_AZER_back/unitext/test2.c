#include <stdio.h>

main(int argc, char *argv[])
{
 int i, l;
 char ibuf[1000000];
 FILE *INF;

	if ( argc != 2 ) {
		printf("%s ют╥б\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) != NULL ) {
		l = fread(ibuf, 1, 999999, INF);
		i = 0;
		while ( i < l ) {
			if ( ibuf[i] == 0x00 && ibuf[i+1] == '\n' ) {
				putchar('\n'); printf("test1"); getchar();
				i++;
			}
			else if ( ibuf[i] == 0x00 && ibuf[i+1] == '' ) {
				i++;
			}
			//else if ( ibuf[i] == '\n' ) {
			//	putchar('\n'); printf("test2"); getchar();
			//}
			//else if ( ibuf[i] == '' ) ;
			else if ( ibuf[i] == 0x00 && ibuf[i+1] != 0x00 ) {
				printf("%02x%02x ", (unsigned char)ibuf[i], (unsigned char)ibuf[i+1]);
				i++;
			}
			else printf("?%02x ", (unsigned char)ibuf[i]);

			i++;
		}
	}
}

