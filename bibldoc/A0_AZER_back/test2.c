#include <stdio.h>

main(int argc, char *argv[])
{
 int fc, num;
 char istr[1000], *p, *bp;
 FILE *INF, *OUTF;

	if ( argc < 3 ) {
		printf("%s 입력1 [입력2...] 출력\n", argv[0]);
		exit(0);
	}

	if ( (OUTF=fopen(argv[argc-1], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[argc-1]);
		exit(0);
	}

	for ( fc = 1 ; fc < argc-1 ; fc++ ) {
		if ( (INF=fopen(argv[fc], "r")) == NULL ) {
			printf("file open error[%s]...\n", argv[fc]);
			exit(0);
		}

		while ( fgets(istr, 999, INF) != NULL ) {
			p = istr;
			while ( *p != '\0' ) {
				if ( *p == '&' && *(p+1) == '#' &&
					*(p+2) >= '0' && *(p+2) <= '9' ) {
					bp = p; p = p + 2;
					num = 0;
					while ( *p >= '0' && *p <= '9' ) {
						num = num * 10 + (int)(*p - '0');
						p++;
					}
					if ( *p == ';' ) {
						fprintf(OUTF, "&#%d; %d<br>\n", num, num);
					}
					else {
						p = bp;
					}
				}
				p++;
			}
		}

		fclose(INF);
	}

	fclose(OUTF);
}

