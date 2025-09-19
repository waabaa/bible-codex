#include <stdio.h>

main(int argc, char *argv[])
{
 int fc;
 char istr[1000], *p;
 FILE *INF;

	if ( argc < 2 ) {
		printf("%s [입력1 [입력2 ...]]\n", argv[0]);
		exit(0);
	}

	for ( fc = 1 ; fc < argc ; fc++ ) {
		if ( (INF=fopen(argv[fc], "r")) == NULL ) {
			printf("file not found[%s]...\n", argv[fc]);
			continue;
		}

		while ( fgets(istr, 999, INF) != NULL ) {
			p = istr;
			while ( *p != '\0' && *p != ' ' ) p++;
			while ( *p == ' ' ) p++;
			while ( *p != '\0' && *p != ' ' ) p++;
			while ( *p == ' ' ) p++;

			while ( *p != '\0' ) {
				printf("%02x", (unsigned char)(*p)); getchar();
				p++;
			}
		}

		fclose(INF);
	}
}

