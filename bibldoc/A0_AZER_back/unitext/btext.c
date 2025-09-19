#include <stdio.h>
#include <string.h>

int testch[256][256];
void print_ptxt(FILE *OUTF, char *bname, int cnum, int pnum, char *ostr, char *e_ostr, char *tbuf)
{
 int i;
 char *p, *tp, *q, *bq;

	p = ostr;
	bq = q = tbuf;
	while ( p < e_ostr ) {
		while ( p < e_ostr && 
			((unsigned char)(*p) > 0x20) || *(p+1) != 0x00  ) {
			if ( *p == '<' && *(p+1) == 0x00 ) {
				if ( *(p+2) == '<' && *(p+3) == 0x00 ) {
					*(q++) = '"';
					*(q++) = 0x00;
					p = p + 4;
				}
				else {
					*(q++) = '[';
					*(q++) = 0x00;
					p++; p++;
				}
			}
			else if ( *p == '>' && *(p+1) == 0x00 ) {
				if ( *(p+2) == '>' && *(p+3) == 0x00 ) {
					*(q++) = '"';
					*(q++) = 0x00;
					p = p + 4;
				}
				else {
					*(q++) = ']';
					*(q++) = 0x00;
					p++; p++;
				}
			}
			else if ( *p == '\\' && *(p+1) == 0x00 &&
					*(p+2) == 'q' && *(p+3) == 0x00 ) {
				p = p + 4;
			}
			else if ( *p == '|' && *(p+1) == 0x00 &&
					*(p+2) == 'f' && *(p+3) == 0x00 &&
					*(p+4) == 'n' && *(p+5) == 0x00 ) {
				p = p + 6;
			}
			else if ( *p == '\\' && *(p+1) == 0x00 &&
					*(p+2) == 'f' && *(p+3) == 0x00 &&
					*(p+4) == ' ' && *(p+5) == 0x00 &&
					*(p+6) == '*' && *(p+7) == 0x00 ) {
				tp = p + 8;
				while ( tp < e_ostr-7 && 
					(*tp != '\\' || *(tp+1) != 0x00 ||
					 *(tp+2) != 'f' || *(tp+3) != 0x00 ||
					 *(tp+4) != 'e' || *(tp+5) != 0x00 ||
					 *(tp+6) != '*' || *(tp+7) != 0x00) ) {
					tp++; tp++;
				}
				
				if ( tp >= e_ostr-7 ) {
					p = p + 8;
				}
				else {
					p = tp + 8;
				}
			}
			else if ( *p == '\\' && *(p+1) == 0x00 &&
					*(p+2) == 'i' && *(p+3) == 0x00 &&
					*(p+4) == 't' && *(p+5) == 0x00 &&
					*(p+6) == ' ' && *(p+7) == 0x00 ) {
				p = p + 8;
				// *(q++) = '(';
			}
			else if ( *p == '\\' && *(p+1) == 0x00 &&
					*(p+2) == 'i' && *(p+3) == 0x00 &&
					*(p+4) == 't' && *(p+5) == 0x00 &&
					*(p+6) == '*' && *(p+7) == 0x00 ) {
				p = p + 8;
				// *(q++) = ')';
			}
			else if ( *p == '' && *(p+1) == 0x00 ) {
				p++; p++;
			}
			else {
				*(q++) = *(p++);
				*(q++) = *(p++);
			}
		}
		while ( p < e_ostr && (unsigned char)(*p) <= 0x20 && *(p+1) == 0x00 ) {
			p++; p++;
		}
		if ( p >= e_ostr ) break;
		*(q++) = ' ';
		*(q++) = 0x00;
	}

	// 저장은 unicode형태로 하지 않고 일반 1byte문자는 그대로, 그외 문자는 ";#일련번호#;" 형태로 표현
	fprintf(OUTF, "%s %02d:%02d ", bname, cnum, pnum);
	i = 0;
	while ( bq < q ) {
		testch[(unsigned char)(*bq)][(unsigned char)(*(bq+1))] = 1;

		if ( *(bq+1) != 0x00 ) {
			fprintf(OUTF, ";#%d#;", (unsigned char)(*bq) * 256 + (unsigned char)(*(bq+1)));
			bq++; bq++;
		}
		else if ( (unsigned char)(*bq) >= 0x080 ) {
			fprintf(OUTF, ";#%d#;", (unsigned char)(*bq) * 256);
			bq++; bq++;
		}
		else {
			fputc(*bq, OUTF);
			bq++; bq++;
		}
	}
	fputc('\n', OUTF);
}

int strunicmp(char *str1, char *str2)
{
 char *p1, *p2;

	p1 = str1; p2 = str2;
	while ( (*p1 != '\0' || *(p1+1) != '\0') &&
			*p1 == *p2 && *(p1+1) == *(p2+1) ) {
		p1++; p1++; p2++; p2++;
	}

	if ( *p1 == *p2 ) {
		if ( *(p1+1) == *(p2+1) ) return(0);
		else if ( (unsigned char)(*(p1+1)) < (unsigned char)(*(p2+1)) ) return(-1);
		else return(1);
	}
	else if ( (unsigned char)(*p1) < (unsigned char)(*p2) ) return(-1);
	else return(1);
}

void strunicpy(char *dstr, char *sstr)
{
 char *p, *q;

	q = dstr; p = sstr;
	while ( *p != '\0' || *(p+1) != '\0' ) {
		*(q++) = *(p++); *(q++) = *(p++);
	}
	*(q++) = '\0'; *(q++) = '\0';
}

char IBUF[1000000], TBUF[5000];

main(int argc, char *argv[])
{
 int i, j, l, lc, cnum, p_cnum, pnum, p_pnum, bnf, tcnum, c_cnum;
 char *istr, p_bname[100], *bname, *p, *ep, *q, *tibuf, *e_tibuf;
 FILE *INF, *OUTF;

	if ( argc != 5 ) {
		printf("%s 책약어명 입력 출력 문자셋검사\n", argv[0]);
		exit(0);
	}

	for ( i = 0 ; i < 256 ; i++ ) {
		for ( j = 0 ; j < 256 ; j++ ) {
			testch[i][j] = 0;
		}
	}

	if ( (INF=fopen(argv[2], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[2]);
		exit(0);
	}
	l = fread(IBUF, 1, 999999, INF);
//	p = IBUF;
//	while ( p < IBUF + l ) {
//		if ( *p != '\n' && (unsigned char)(*p) < 0x20 ) *p = 0x20;
//		p++;
//	}
	fclose(INF);

	if ( (OUTF=fopen(argv[3], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[3]);
		exit(0);
	}

	p_cnum = p_pnum = 0; bnf = 0; p_bname[0] = p_bname[1] = '\0';
	if ( (unsigned char)IBUF[0] == (unsigned char)0xff &&
			(unsigned char)IBUF[1] == (unsigned char)0xfe ) {
		tibuf = IBUF + 2;
	}
	else {
		tibuf = IBUF;
	}
	e_tibuf = IBUF + l; lc = 0;
	c_cnum = 0;
	while ( tibuf < e_tibuf ) {
		istr = tibuf;
		ep = tibuf;
		while ( tibuf < e_tibuf ) {
			if ( *tibuf == 0x0d && *(tibuf+1) == 0x00 &&
				 *(tibuf+2) == 0x0a && *(tibuf+3) == 0x00 ) {
				ep = tibuf;
				tibuf = tibuf + 4;
				break;
			}
			else if ( *tibuf == 0x0a && *(tibuf+1) == 0x00 ) {
				ep = tibuf;
				tibuf = tibuf + 2;
				break;
			}
			tibuf++; tibuf++;
		}

		if ( istr >= ep ) continue;

		p = istr;
		lc++;

		// 전방의 WS 제거
		while ( *p == 0x20 && *(p+1) == 0x00 ) {
			p++; p++;
		}

		// 권번호 추출. 장번호 출력 줄인 경우 장번호 추출
// printf("test1 [%ld]\n", p);
		if ( *p < '0' || *p > '9' || *(p+1) != 0x00 ) {
			printf("err2: %s:%05d[%d][%02x%02x%02x%02x%02x%02x%02x%02x][%c%c%c%c%c%c%c%c]\n", argv[2], lc, (int)(ep-p), istr[1], istr[3], istr[5], istr[7], istr[9], istr[11], istr[13], istr[15], istr[1], istr[3], istr[5], istr[7], istr[9], istr[11], istr[13], istr[15]);
			continue;
		}
		tcnum = 0;
		while ( *p >= '0' && *p <= '9' && *(p+1) == 0x00 ) {
			tcnum = tcnum * 10 + *p - '0';
			p++; p++;
		}

		while ( *p == 0x20 && *(p+1) == 0x00 ) {
			p++; p++;
		}

		// 책 약어명 추출
// printf("test2 [%ld]\n", p);
		bname = p;
		while ( p < ep && (*p != 0x20 || *(p+1) != 0x00) ) {
// printf("[%02x%02x]", (unsigned char)(*p), (unsigned char)(*(p+1)));
			p++; p++;
		}
// printf("test2-1 [%ld][%02x%02x]\n", p, (unsigned char)(*p), (unsigned char)(*(p+1)));
		if ( p >= ep ) {
			printf("err3[%d]: %s:%05d[%s]\n", tcnum, argv[2], lc, istr);
			c_cnum = tcnum;
			continue;
		}
		q = p;
		while ( *p == 0x20 && *(p+1) == 0x00 ) {
			p++; p++;
		}
		*q = '\0'; *(q+1) = '\0';
		if ( (p_bname[0] != '\0' || p_bname[1] != '\0') &&
				strunicmp(p_bname, bname) != 0 ) {
			printf("err4: %s:%05d[%s]\n", argv[2], lc, istr);
			continue;
		}
		strunicpy(p_bname, bname);

		if ( *p < '0' || *p > '9' || *(p+1) != 0x00 ) {
			printf("err5: %s:%05d[%c%c%c%c]\n", argv[2], lc, istr[0], istr[1], istr[2], istr[3]);
			continue;
		}
// printf("test3 [%ld]\n", p);
		cnum = 0;
		while ( *p >= '0' && *p <= '9' && *(p+1) == 0x00 ) {
			cnum = cnum * 10 + *p - '0';
			p++; p++;
		}
		if ( cnum < c_cnum ) cnum = c_cnum;
// printf("test tcnum=%d, cnum=%d [%02x%02x][%02x]\n", tcnum, cnum, *p, *(p+1), ':');
		if ( *p != ':' || *(p+1) != 0x00 ) {
			printf("err6: %s:%05d[%s]\n", argv[2], lc, istr);
			continue;
		}
		p++; p++;
		while ( *p == 0x20 && *(p+1) == 0x00 ) {
			p++; p++;
		}
		pnum = 0;
		if ( *p < '0' || *p > '9' || *(p+1) != 0x00 ) {
			printf("err7: %s:%05d[%s]\n", argv[2], lc, istr);
			continue;
		}
		while ( *p >= '0' && *p <= '9' && *(p+1) == 0x00 ) {
			pnum = pnum * 10 + *p - '0';
			p++; p++;
		}
		while ( *p == 0x20 && *(p+1) == 0x00 ) {
			p++; p++;
		}

		if ( pnum == 1 ) {
			if ( p_cnum + 1 != cnum ) {
				printf("err8: %s:%05d[%s]\n", argv[2], lc, istr);
				continue;
			}
			p_cnum = cnum;
			p_pnum = 1;
		}
		else {
			if ( p_pnum + 1 != pnum ) {
				printf("err9: %s:%05d[%s]\n", argv[2], lc, istr);
				p_pnum = pnum;
				continue;
			}
			p_pnum = pnum;
		}

		print_ptxt(OUTF, argv[1], cnum, pnum, p, ep, TBUF);
		//fprintf(OUTF, "??? %02d:%02d ", cnum, pnum);
		//while ( p < ep ) fputc(*(p++), OUTF);
		//fputc('\n', OUTF);
	}

	fclose(INF);
	fclose(OUTF);

	if ( (OUTF=fopen(argv[4], "a")) != NULL ) {
		for ( i = 0 ; i < 256 ; i++ ) {
			for ( j = 0 ; j < 256 ; j++ ) {
				if ( testch[i][j] )
					fprintf(OUTF, "%02x%02x\n", i, j);
			}
		}
	}
}

