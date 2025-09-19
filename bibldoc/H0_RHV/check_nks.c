// 한글 KS코드 범위 외의 문자라 풀어쓰기로 표기한 부분을 찾는 프로그램...
#include <stdio.h>
#include <string.h>

void check_nks(FILE *OUTF, char *inf)
{
 int nksf;
 char istr[10000], *p, *bp, ch;
 FILE *INF;

	if ( (INF=fopen(inf, "r")) == NULL ) {
		printf("file open error[%s]...\n", inf);
		return;
	}

	while ( fgets(istr, 9999, INF) != NULL ) {
		if ( (p=strchr(istr, '\n')) == NULL ) continue;
		*p = '\0';

		p = istr;
		while ( 1 ) {
			while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			if ( *p == '\0' ) break;
			bp = p; nksf = 0;
			while ( 1 ) {
				if ( (unsigned char)(*p) <= 0x20 ) break;
				if ( (unsigned char)(*p) > 0xa0 &&
						(unsigned char)(*(p+1)) > 0xa0 ) {
					if ( (unsigned char)(*p) == 0xa4 ) {
						nksf = 1;
					}
					p = p + 2;
				}
				else p++;
			}

			if ( nksf ) {
				ch = *p; *p = '\0';
				fprintf(OUTF, "%s\n", bp);
				*p = ch;
			}
		}
	}

	fclose(INF);
}

main(int argc, char *argv[])
{
 int i;
 char fname[200];
 FILE *OUTF;

	if ( argc == 1 ) {
		OUTF=stdout;
	}
	else if ( argc == 2 ) {
		OUTF=fopen(argv[1], "w");
	}
	else {
		printf("%s [출력]\n", argv[0]);
		exit(0);
	}

	if ( OUTF == NULL ) {
		printf("%s [출력]\n", argv[0]);
		exit(0);
	}

	for ( i = 0 ; i < 39 ; i++ ) {
		sprintf(fname, "OLD%02d.TXT", i+1);
		check_nks(OUTF, fname);
	}
	for ( i = 0 ; i < 27 ; i++ ) {
		sprintf(fname, "NEW%02d.TXT", i+1);
		check_nks(OUTF, fname);
	}

	if ( argc == 2 ) {
		fclose(OUTF);
	}
}

