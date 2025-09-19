#include <stdio.h>
#include <stdlib.h>
#include <string.h>

main(int argc, char *argv[])
{
 int ar_i;
 char istr[1000], ostr[2000], *p, *q, outf[200], comdstr[500], tstr[10];
 FILE *INF, *OUTF;

	if ( argc < 2 ) {
		printf("%s 입력1 {입력2 ...}\n", argv[0]);
		exit(0);
	}

	for ( ar_i = 1 ; ar_i < argc ; ar_i++ ) {
		if ( (INF=fopen(argv[ar_i], "r")) == NULL ) {
			printf("file open error[%s]...\n", argv[ar_i]);
			exit(0);
		}

		while ( fgets(istr, 999, INF) != NULL ) {
			if ( (p=strchr(istr, '\n')) != NULL ) *p = '\0';
			p = istr;
			while ( *p != '\0' ) {
				if ( *p == '.' && (unsigned char)(*(p+1)) > 0xa0 ) {
					printf("%s: %s", argv[ar_i], istr); getchar();
					break;
				}
				p++;
			}
		}

		fclose(INF);
	}
}

