#include <stdio.h>
#include <string.h>

void print_ptxt(FILE *OUTF, char *bname, int cnum, int pnum, char *ostr, char *e_ostr, char *tbuf)
{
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

	fprintf(OUTF, "%s %02d:%02d ", bname, cnum, pnum);
	while ( bq < q ) fputc(*(bq++), OUTF);
	fputc(0x00, OUTF); fputc('\n', OUTF);
}

char IBUF[1000000], TBUF[5000];

main(int argc, char *argv[])
{
 int i, l, lc, cnum, p_cnum, pnum, p_pnum, bnf;
 char *istr, p_bname[100], *bname, *p, *ep, *q, *tibuf, *e_tibuf;
 FILE *INF, *OUTF;

	if ( argc != 4 ) {
		printf("%s 책약어 입력 출력\n", argv[0]);
		exit(0);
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

	p_cnum = p_pnum = 0; bnf = 0; p_bname[0] = '\0';
	tibuf = IBUF; e_tibuf = IBUF + l; lc = 0;
	while ( 1 ) {
		istr = tibuf;
		while ( tibuf < e_tibuf && (*tibuf != 0x00 || *(tibuf+1) != '\n') ) {
			tibuf++;
		}
		if ( tibuf >= e_tibuf ) break;
		q = tibuf - 2;
		tibuf++; tibuf++;
		lc++;

		while ( q >= istr && *q == 0x00 && *(q+1) == '' ) {
			q--; q--;
		}
		q++; q++; ep = q;

		p = istr;
//q = p; while ( q < ep ) {
//	if ( *q == 0x00 ) {
//		printf("%02x%02x ", (unsigned char)(*q), (unsigned char)(*(q+1)));
//		q++; q++;
//	}
//	else {
//		printf("?%02x ", (unsigned char)(*q));
//		q++;
//	}
//} getchar();
		if ( *p != 0x00 || *(p+1) < '0' || *(p+1) > '9' ) {
			printf("err2: %s:%d[%s]\n", argv[2], lc, istr);
			continue;
		}
		while ( *p == 0x00 && *(p+1) >= '0' && *(p+1) <= '9' ) {
			p++; p++;
		}

		while ( *p == 0x00 && *(p+1) == 0x20 ) {
			p++; p++;
		}
		bname = p;
		while ( p < ep && (*p != 0x00 || *(p+1) != 0x20) ) {
			p++; p++;
		}
		if ( p >= ep ) {
			printf("err3: %s:%d[%s]\n", argv[2], lc, istr);
			continue;
		}
		q = p;
		while ( *p == 0x00 && *(p+1) == 0x20 ) {
			p++; p++;
		}
		*q = '\0';
		if ( p_bname[0] != '\0' && strcmp(p_bname, bname) != 0 ) {
			printf("err4: %s:%d[%s]\n", argv[2], lc, istr);
			continue;
		}
		strcpy(p_bname, bname);

		if ( *p != 0x00 || *(p+1) < '0' || *(p+1) > '9' ) {
			printf("err5: %s:%d[%s]\n", argv[2], lc, istr);
			continue;
		}
		cnum = 0;
		while ( *p == 0x00 && *(p+1) >= '0' && *(p+1) <= '9' ) {
			p++;
			cnum = cnum * 10 + *p - '0';
			p++;
		}
		if ( *p != 0x00 || *(p+1) != ':' ) {
			printf("err6: %s:%d[%s]\n", argv[2], lc, istr);
			continue;
		}
		p++; p++;
		while ( *p == 0x00 && *(p+1) == ' ' ) {
			p++; p++;
		}
		pnum = 0;
		if ( *p != 0x00 || *(p+1) < '0' || *(p+1) > '9' ) {
			printf("err7: %s:%d[%s]\n", argv[2], lc, istr);
			continue;
		}
		while ( *p == 0x00 && *(p+1) >= '0' && *(p+1) <= '9' ) {
			p++;
			pnum = pnum * 10 + *p - '0';
			p++;
		}
		while ( *p == 0x00 && *(p+1) == ' ' ) {
			p++; p++;
		}

		if ( pnum == 1 ) {
			if ( p_cnum + 1 != cnum ) {
				printf("err8: %s:%d[%s]\n", argv[2], lc, istr);
				continue;
			}
			p_cnum = cnum;
			p_pnum = 1;
		}
		else {
			if ( p_pnum + 1 != pnum ) {
				printf("err9: %s:%d[%s]\n", argv[2], lc, istr);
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
}

