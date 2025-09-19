// ";#xx * 256 + yy#;" ==> "&#yy * 256 + xx;" 형태로 변환
#include <stdio.h>
#include <string.h>

main(int argc, char *argv[])
{
 int lc, i, l, bcnt, num;
 char ch, istr[2000], *p, *bp, *e_istr;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error...\n");
		exit(0);
	}
	if ( (OUTF=fopen(argv[2], "w")) == NULL ) {
		printf("file open error...\n");
		exit(0);
	}

	while ( fgets(istr, 1999, INF) != NULL ) {
		p = istr;
		while ( *p != '\0' ) {
			if ( *p == ';' && *(p+1) == '#' &&
					*(p+2) >= '0' && *(p+2) <= '9' ) {
				bp = p;
				p = p + 2;
				num = 0;
				while ( *p >= '0' && *p <= '9' ) {
					num = num * 10 + (int)(*p - '0');
					p++;
				}
				if ( *p == '#' && *(p+1) == ';' ) {
					p = p + 2;
					fprintf(OUTF, "&#%d;",
						((num & 0x000000ff) << 8) |
						((num >> 8) & 0x000000ff));
				}
				else {
					fputc(*p, OUTF);
					p++;
				}
			}
			else {
				fputc(*p, OUTF);
				p++;
			}
		}
	}

	fclose(INF);
	fclose(OUTF);
}

