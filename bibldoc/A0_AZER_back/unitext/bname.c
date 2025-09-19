#include <stdio.h>
#include <string.h>

void print_ptxt(FILE *OUTF, char *ostr, char *e_ostr, char *tbuf)
{
 int i;
 char *p, *tp, *q, *bq;

	p = ostr;
	bq = q = tbuf;
	while ( p < e_ostr && *p == 0x00 && (unsigned char)(*(p+1)) <= 0x20 ) {
		p++; p++;
	}
	while ( p < e_ostr ) {
		while ( *p != 0x00 || (unsigned char)(*(p+1)) > 0x20 ) {
			if ( *p == 0x00 && *(p+1) == '<' ) {
				if ( *(p+2) == 0x00 && *(p+3) == '<' ) {
					*(q++) = 0x00;
					*(q++) = '"';
					p = p + 4;
				}
				else {
					*(q++) = 0x00; *(q++) = '<';
					*(q++) = 0x00; *(q++) = '<';
					p++; p++;
				}
			}
			else if ( *p == 0x00 && *(p+1) == '>' ) {
				if ( *(p+2) == 0x00 && *(p+3) == '>' ) {
					*(q++) = 0x00;
					*(q++) = '"';
					p = p + 4;
				}
				else {
					*(q++) = 0x00; *(q++) = '>';
					*(q++) = 0x00; *(q++) = '>';
					p++; p++;
				}
			}
			else if ( *p == 0x00 && *(p+1) == '\\' &&
					*(p+2) == 0x00 && *(p+3) == 'q' ) {
				p = p + 4;
			}
			else if ( *p == 0x00 && *(p+1) == '|' &&
					*(p+2) == 0x00 && *(p+3) == 'f' &&
					*(p+4) == 0x00 && *(p+5) == 'n' ) {
				p = p + 6;
			}
			else if ( *p == 0x00 && *(p+1) == '\\' &&
					*(p+2) == 0x00 && *(p+3) == 'f' &&
					*(p+4) == 0x00 && *(p+5) == ' ' &&
					*(p+6) == 0x00 && *(p+7) == '*' ) {
				tp = p + 8;
				while ( tp < e_ostr-7 && 
					(*tp != 0x00 || *(tp+1) != '\\' ||
					 *(tp+2) != 0x00 || *(tp+3) != 'f' ||
					 *(tp+4) != 0x00 || *(tp+5) != 'e' ||
					 *(tp+6) != 0x00 || *(tp+7) != '*') ) {
					tp++; tp++;
				}
				
				if ( tp >= e_ostr-7 ) {
					p = p + 8;
				}
				else {
					p = tp + 8;
				}
			}
			else if ( *p == 0x00 && *(p+1) == '\\' &&
					*(p+2) == 0x00 && *(p+3) == 'i' &&
					*(p+4) == 0x00 && *(p+5) == 't' &&
					*(p+6) == 0x00 && *(p+7) == ' ' ) {
				p = p + 8;
				// *(q++) = '(';
			}
			else if ( *p == 0x00 && *(p+1) == '\\' &&
					*(p+2) == 0x00 && *(p+3) == 'i' &&
					*(p+4) == 0x00 && *(p+5) == 't' &&
					*(p+6) == 0x00 && *(p+7) == '*' ) {
				p = p + 8;
				// *(q++) = ')';
			}
			else if ( *p == 0x00 && *(p+1) == '' ) {
				p++; p++;
			}
			else if ( *p == '' ) {
				p++;
			}
			else {
				*(q++) = *(p++);
			}
		}
		while ( p < e_ostr && *p == 0x00 && (unsigned char)(*(p+1)) <= 0x20 ) {
			p++; p++;
		}
		if ( p >= e_ostr ) break;
		*(q++) = 0x00;
		*(q++) = ' ';
	}

	// 저장은 unicode형태로 하지 않고 일반 1byte문자는 그대로, 그외 문자는 ";#일련번호#;" 형태로 표현
	i = 0;
	while ( bq < q ) {
		if ( *bq == 0x00 && (unsigned char)(*(bq+1)) < 0x80 ) {
			fputc(*(bq+1), OUTF);
		}
		else {
			fprintf(OUTF, ";#%d#;", (unsigned char)(*bq) * 256 + (unsigned char)(*(bq+1)));
		}

		bq++; bq++;
	}
	fputc('\n', OUTF);
}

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

char IBUF[1000000], TBUF[5000];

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
	l = fread(IBUF, 1, 999999, INF);
	fclose(INF);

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
//		while ( tibuf < e_tibuf &&
//				((*tibuf != 0x00 && *tibuf != 0x01) || *(tibuf+1) != 0x0d ||
//				 (*(tibuf+2) != 0x00 && *(tibuf+2) != 0x01) || *(tibuf+3) != 0x0a) ) {
//			printf("%02x%02x ", *tibuf, *(tibuf+1)); tibuf++; tibuf++;
//		}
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
			printf("%02x%02x ", (unsigned char)(*tibuf), (unsigned char)(*(tibuf+1)));
			tibuf++; tibuf++;
		}
		printf("@@@@@@@@@\n");

		lc++;

		// print_ptxt(OUTF, istr, q, TBUF);
		unicode2text(istr, q, TBUF);
		fprintf(OUTF, "\"%s\",\n", TBUF);
	}

	fclose(INF);
	fclose(OUTF);
}

