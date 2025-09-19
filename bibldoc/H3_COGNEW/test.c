#include <stdio.h>

main(int argc, char *argv[])
{
 int i, cnum, pnum, max_cnum, max_pnum;
 char istr[10000], *max_cnum_fname, *max_pnum_fname, *p;
 FILE *INF;

	if ( argc < 2 ) {
		printf("%s ют╥б...\n", argv[0]);
		exit(0);
	}

	max_cnum = max_pnum = 0; max_cnum_fname = max_pnum_fname = "";
	for ( i = 1 ; i < argc ; i++ ) {
		if ( (INF=fopen(argv[i], "r")) == NULL ) {
			printf("file not found[%s]...\n", argv[i]);
			exit(0);
		}

		while ( fgets(istr, 9999, INF) != NULL ) {
			if ( strchr(istr, '\n') == NULL ) {
				printf("input error[%s:%s]\n", argv[i], istr);
				continue;
			}

			p = istr;
			while ( *p != '\0' && *p != ' ' ) p++;
			while ( *p == ' ' ) p++;
			if ( *p < '0' || *p > '9' ) {
				printf("input error2[%s:%s]\n", argv[i], istr);
				continue;
			}
			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ':' ) {
				printf("input error3[%s:%s]\n", argv[i], istr);
				continue;
			}
			p++;
			if ( *p < '0' || *p > '9' ) {
				printf("input error4[%s:%s]\n", argv[i], istr);
				continue;
			}
			pnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				pnum = pnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ' ' ) {
				printf("input error5[%s:%s]\n", argv[i], istr);
				continue;
			}

			if ( cnum > max_cnum ) {
				max_cnum = cnum;
				max_cnum_fname = argv[i];
			}
			if ( pnum > max_pnum ) {
				max_pnum = pnum;
				max_pnum_fname = argv[i];
			}
		}

		fclose(INF);
	}

	printf("max cnum=%d(%s), pnum=%d(%s)\n", max_cnum, max_cnum_fname, max_pnum, max_pnum_fname);
}

