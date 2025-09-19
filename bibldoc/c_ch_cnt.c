#include <stdio.h>

void print_ch_cnt(FILE *OUTF, char *inf, char *prstr, int vnum)
{
 int p_cnum, cnum, p_pnum, pnum;
 char istr[10000], *p, *q;
 FILE *INF;

	if ( (INF=fopen(inf, "r")) == NULL ) {
		printf("file open error[%s]...\n", inf);
		return;
	}

	p_cnum = p_pnum = 0;
	while ( fgets(istr, 9999, INF) != NULL ) {
		p = istr;
		while ( *p != ' ' && *p != '\0' ) p++;
		if ( *p == '\0' ) {
			printf("입력 에러[%s]\n", istr);
			continue;
		}
		while ( *p == ' ' ) p++;
		if ( *p < '0' || *p > '9' ) {
			printf("입력 에러2[%s]\n", istr);
			continue;
		}
		cnum = 0;
		while ( *p >= '0' && *p <= '9' ) {
			cnum = cnum * 10 + (int)(*p - '0');
			p++;
		}
		if ( *p != ':' ) {
			printf("입력 에러3[%s]\n", istr);
			continue;
		}
		p++;
		if ( *p < '0' || *p > '9' ) {
			printf("입력 에러4[%s]\n", istr);
			continue;
		}
		pnum = 0;
		while ( *p >= '0' && *p <= '9' ) {
			pnum = pnum * 10 + (int)(*p - '0');
			p++;
		}

		if ( p_cnum != cnum ) {
			if ( p_pnum > 0 ) {
				fprintf(OUTF, "%s%d %d:%d\n", prstr, vnum, p_cnum, p_pnum);
			}
			p_cnum = cnum;
		}
		p_pnum = pnum;
	}
	if ( p_pnum > 0 ) {
		fprintf(OUTF, "%s%d %d:%d\n", prstr, vnum, p_cnum, p_pnum);
	}

	fclose(INF);
}

main(int argc, char *argv[])
{
 int i, l;
 char fname[200];
 FILE *OUTF;

	if ( argc != 4 ) {
		printf("%s ENG|HAN|JAP|CHN... 입력DIR 출력FILE\n", argv[0]);
		exit(0);
	}

	if ( (OUTF=fopen(argv[3], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[3]);
		exit(0);
	}
	l = strlen(argv[2]);
	if ( argv[2][l-1] == '/' ) argv[2][l-1] = '\0';

	for ( i = 1 ; i <= 39 ; i++ ) {
		sprintf(fname, "%s/%sOLD%02d.TXT", argv[2], argv[1], i);
		print_ch_cnt(OUTF, fname, "OLD", i);
	}
	for ( i = 1 ; i <= 27 ; i++ ) {
		sprintf(fname, "%s/%sNEW%02d.TXT", argv[2], argv[1], i);
		print_ch_cnt(OUTF, fname, "NEW", i);
	}

	fclose(OUTF);
}

