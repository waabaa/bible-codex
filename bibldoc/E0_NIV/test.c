#include <stdio.h>

main(int argc, char *argv[])
{
 int fn, cnum, pnum, p_cnum, p_pnum;
 char istr[5000], *p;
 FILE *INF;

	if ( argc < 2 ) {
		printf("%s 입력1 [입력2...]\n", argv[0]);
		exit(0);
	}

	for ( fn = 1 ; fn < argc ; fn++ ) {
		if ( (INF=fopen(argv[fn], "r")) == NULL ) {
			printf("file open error[%s]...\n", argv[fn]);
			continue;
		}
		p_cnum = 0; p_pnum = 0;
		while ( fgets(istr, 4999, INF ) != NULL ) {
			p = istr;
			while ( *p != '\0' && *p != ' ' ) p++;
			while ( *p == ' ' ) p++;

			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ':' ) {
				printf("input error[%s]: %s", argv[fn], istr);
				continue;
			}
			p++;
			pnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				pnum = pnum * 10 + (int)(*p - '0');
				p++;
			}

			if ( p_cnum != cnum ) {
				if ( p_cnum+1 != cnum ) {
					printf("cnum error[%s:%s] %d-->%d\n", argv[fn], istr, p_cnum, cnum);
				}
				p_cnum = cnum;
				p_pnum = 0;
			}
			if ( p_pnum+1 != pnum ) {
				printf("pnum error[%s:%s] %d --> %d\n", argv[fn], istr, p_pnum, pnum);
			}
			p_pnum = pnum;
		}

		fclose(INF);
	}
}

