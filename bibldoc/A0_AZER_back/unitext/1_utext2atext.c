// unicode로 만든 azer 성경을 1byte로 변환
#include <stdio.h>
#include <string.h>

void unicode2text(char *sstr, char *e_sstr, char *dstr)
{
 char *p, *q;

	p = sstr; q = dstr;
	while ( p < e_sstr ) {
		if ( *(p+1) != 0x00 ) {
			sprintf(q, ";#%d#;", (unsigned char)(*p) * 256 + (unsigned char)(*(p+1)));
			p++; p++;
			q = q + strlen(q);
		}
		else if ( (unsigned char)(*p) >= 0x080 ) {
			sprintf(q, ";#%d#;", (unsigned char)(*p) * 256);
			p++; p++;
			q = q + strlen(q);
		}
		else {
			*(q++) = *(p++);
			p++;
		}
	}
	*q = '\0';
}

char IBUF[10000000], TBUF[5000];

main(int argc, char *argv[])
{
 int i, j, l, lc, cc, cnum, p_cnum, pnum, p_pnum, bnf, tcnum, c_cnum;
 char *istr, p_bname[100], *bname, *p, *ep, *q, *tibuf, *e_tibuf;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "rb")) == NULL ) {
		printf("file open error[%s]...\n", argv[1]);
		exit(0);
	}
	l = fread(IBUF, 1, 9999998, INF);
	fclose(INF);
	IBUF[l] = '\0'; IBUF[l+1] = '\0';
if ( l == 9999999 ) {
	printf("test buf size 크기 초과...\n");
}

	if ( (OUTF=fopen(argv[2], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[2]);
		exit(0);
	}

	tibuf = IBUF; e_tibuf = IBUF + l; lc = 0;
	if ( (unsigned char)IBUF[0] == (unsigned char)0xff && (unsigned char)IBUF[1] == (unsigned char)0xfe ) {
		tibuf++; tibuf++;
	}

	while ( tibuf < e_tibuf ) {
		istr = tibuf;
		while ( tibuf < e_tibuf ) {
			if ( *tibuf == 0x0d && *(tibuf+1) == 0x00 &&
				 *(tibuf+2) == 0x0a && *(tibuf+3) == 0x00 ) {
				q = tibuf;
				tibuf = tibuf + 4;
				break;
			}
			else if ( *tibuf == 0x0a && *(tibuf+1) == 0x00 ) {
				q = tibuf;
				tibuf = tibuf + 2;
				break;
			}
			tibuf++; tibuf++;
		}
		if ( tibuf >= e_tibuf ) {
			q = tibuf;
		}

		lc++;

		unicode2text(istr, q, TBUF);
		fprintf(OUTF, "%s\n", TBUF);
	}

	fclose(INF);
	fclose(OUTF);
}

