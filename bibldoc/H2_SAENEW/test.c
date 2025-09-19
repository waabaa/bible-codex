#include <stdio.h>

void char_check(FILE *OUTF, char *inf)
{
 char istr[10000], *p, *q;
 FILE *INF;

	if ( (INF=fopen(inf, "r")) == NULL ) {
		printf("file not found[%s]...\n", inf);
		return;
	}

	while ( fgets(istr, 9999, INF) != NULL ) {
		p = istr;
		while ( *p != '\0' ) {
			if ( (unsigned char)(*p) < 0xa1 ) {
				p++;
			}
			else if ( (unsigned char)(*(p+1)) > 0xa0 ) {
				p = p + 2;
			}
			else {
				fprintf(OUTF, "[%s]%s", inf, istr);
				break;
			}
		}
	}

	fclose(INF);
}

main(int argc, char *argv[])
{
 int i;
 char inf[200];
 FILE *OUTF;

	if ( argc != 2 ) {
		printf("%s Ãâ·Â\n", argv[0]);
		exit(0);
	}

	if ( (OUTF=fopen(argv[1], "w")) != NULL ) {
	}

	for ( i = 0 ; i < 39 ; i++ ) {
		sprintf(inf, "OLD%02d.TXT", i+1);
		char_check(OUTF, inf);
	}
	for ( i = 0 ; i < 27 ; i++ ) {
		sprintf(inf, "NEW%02d.TXT", i+1);
		char_check(OUTF, inf);
	}

	fclose(OUTF);
}

