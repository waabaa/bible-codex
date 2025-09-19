#include <stdio.h>
#include <string.h>
#include "xxx.h"

main(int argc, char *argv[])
{
 int cnum, pnum, chcnt, p_chcnt, n_bp, bnum, fcnt;
 char fname[200], istr[10000], *p, *q;
 FILE *LISTF, *INF;

	if ( argc != 2 ) {
		printf("%s 입력목록\n", argv[0]);
		exit(0);
	}

	if ( (LISTF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error[%s]\n", argv[1]);
		exit(0);
	}

	chcnt = 0; n_bp = 0; bnum = 0; fcnt = 0;
	while ( fgets(fname, 199, LISTF) != NULL ) {
		if ( (p=strchr(fname, '\n')) == NULL ) continue;
		*p = '\0';

		if ( (INF=fopen(fname, "r")) == NULL ) {
			printf("file open error[%s]\n", fname);
			exit(0);
		}

		p_chcnt = chcnt;
		while ( fgets(istr, 9999, INF) != NULL ) {
			if ( (p=strchr(istr, '\n')) == NULL ) continue;
			*p = '\0';

			p = istr;
			while ( *p != '\0' && *p != ' ' ) p++;
			if ( *p != ' ' ) {
				printf("test [%s]\n", istr);
				continue;
			}
			while ( *p == ' ' ) p++;
			if ( *p < '0' || *p > '9' ) {
				printf("test [%s]\n", istr);
				continue;
			}
			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (*p - '0');
				p++;
			}
			if ( *p != ':' ) {
				printf("test [%s]\n", istr);
				continue;
			}
			p++;
			if ( *p < '0' || *p > '9' ) {
				printf("test [%s]\n", istr);
				continue;
			}
			pnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				pnum = pnum * 10 + (*p - '0');
				p++;
			}
			if ( *p != ' ' ) {
				printf("test [%s]\n", istr);
				continue;
			}
			p++;

			if ( chcnt >= n_bp ) {
				printf("%03d\t%s\t%02d:%02d\n", bnum, hvinfo[fcnt], cnum, pnum);
				bnum++;
				n_bp = n_bp + 13219;
			}

			while ( *p != '\0' ) {
				if ( *p >= 'a' && *p <= 'z' ||
						*p >= 'A' && *p <= 'Z' ||
						*p >= '0' && *p <= '9' ) {
					p++;
					chcnt++;
				}
				else if ( (unsigned char)(*p) > 0xa0 &&
						(unsigned char)(*(p+1)) > 0xa0 ) {
					p = p + 2;
					chcnt++;
				}
				else p++;
			}
		}

		fclose(INF);

		// printf("test [%s:%d]\n", fname, chcnt-p_chcnt);

		fcnt++;
	}

	fclose(LISTF);

	// printf("===> %d\n", chcnt);
}

