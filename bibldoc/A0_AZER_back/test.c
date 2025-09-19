#include <stdio.h>
#include <string.h>

static int sch_num = 0;
static char sch_list[1000][10];
main(int argc, char *argv[])
{
 int i, ar_i, lc;
 char ch, istr[2000], *p, *bp;
 FILE *INF, *OUTF;

	if ( argc < 2 ) {
		printf("%s 입력 {입력2 ...}\n", argv[0]);
		exit(0);
	}

	sch_num = 0;
for ( ar_i = 0 ; ar_i < argc ; ar_i++ ) {
	if ( (INF=fopen(argv[ar_i], "r")) == NULL ) {
		printf("file open error...\n");
		exit(0);
	}

	while ( fgets(istr, 1999, INF) != NULL ) {
		p = istr;
		while ( 1 ) {
			while ( *p != '\0' && *p != '&' ) p++;
			if ( *p == '\0' ) break;
			bp = p;
			while ( (unsigned char)(*p) > 0x20 && *p != ';' ) p++;
			if ( *p == ';' ) {
				*p = '\0';
				for ( i = 0 ; i < sch_num && strcmp(sch_list[i], bp) != 0 ; i++ ) ;
				if ( i >= sch_num ) {
					strcpy(sch_list[sch_num], bp);
					sch_num++;
				}
				*(p++) = ';';
			}
			else {
				p = bp + 1;
			}
		}
	}

	fclose(INF);
}

	for ( i = 0 ; i < sch_num ; i++ ) {
		printf("%s;\n", sch_list[i]);
	}
}

