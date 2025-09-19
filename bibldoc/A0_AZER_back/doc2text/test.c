#include <stdio.h>
#include <string.h>

int testchr[256];

void print_ptxt(FILE *OUTF, char *ostr)
{
 int testp;
 char *p, *tp, *q, *bq;

	testp = 0;

	p = ostr;
	bq = q = ostr + strlen(ostr) + 1;
	while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
	while ( *p != '\0' ) {
		while ( (unsigned char)(*p) > 0x20 ) {
			if ( *p == '<' ) {
				if ( *(p+1) == '<' ) {
					*(q++) = '"';
					p = p + 2;
				}
				else {
					strcpy(q, "<<"); q = q + 2;
					p++;
				}
			}
			else if ( *p == '>' ) {
				if ( *(p+1) == '>' ) {
					*(q++) = '"';
					p = p + 2;
				}
				else {
					strcpy(q, ">>"); q = q + 2;
					p++;
				}
			}
			else if ( strncmp(p, "\\q", 2) == 0 ) {
				p = p + 2;
			}
			else if ( strncmp(p, "|fn", 3) == 0 ) {
				p = p + 3;
			}
			else if ( strncmp(p, "\\f *", 4) == 0 ) {
				if ( (tp=strstr(p+4, "\\fe*")) == NULL ) {
					p = p + 4;
				}
				else {
					p = tp + 4;
				}
			}
			else if ( strncmp(p, "\\it ", 4) == 0 ) {
				p = p + 4;
				// *(q++) = '(';
			}
			else if ( strncmp(p, "\\it*", 4) == 0 ) {
				p = p + 4;
				// *(q++) = ')';
			}
			else {
				testchr[(unsigned char)(*p)] = 1;
if ( (unsigned char)(*p) == 0xa3 ) testp = 1;
				*(q++) = *(p++);
			}
		}
		while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
		if ( *p == '\0' ) break;
		*(q++) = ' ';
	}
	*q = '\0';

if ( strchr(bq, '\\') != NULL ) printf("test [%s]\n", bq);
	fprintf(OUTF, "%s\n", bq);
if ( testp ) {
//	printf("test [0xa3]: [%s]\n", bq);
//	p = strchr(bq, 0xa3);
//	*p = '\0';
//	printf("test [0xa3]: [%s]\n", bq);
}
}

main(int argc, char *argv[])
{
 int i, cnum, p_cnum, pnum, p_pnum, bnf;
 char istr[10000], ostr[10000], *op, *p, *q, *bp, p_tag;
 FILE *INF, *OUTF, *BNAMEF;

	if ( argc != 5 ) {
		printf("%s 책약어명 입력 출력 책명목록\n", argv[0]);
		exit(0);
	}

	for ( i = 0 ; i < 256 ; i++ ) testchr[i] = 0;
	if ( (INF=fopen(argv[2], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[2]);
		exit(0);
	}
	if ( (OUTF=fopen(argv[3], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[3]);
		exit(0);
	}
	if ( (BNAMEF=fopen(argv[4], "a")) == NULL ) {
		printf("file open error[%s]...\n", argv[4]);
		exit(0);
	}

	op = ostr;
	p_cnum = p_pnum = 0; p_tag = ' '; bnf = 0;
	while ( fgets(istr, 9999, INF) != NULL ) {
		if ( (p=strchr(istr, '\n')) == NULL ) {
			printf("err1: %s[%s]\n", argv[1], istr);
			p_tag = ' ';
			continue;
		}
		*p = '\0';

		if ( strncasecmp(istr, "\\id ", 4) == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\mt ", 4) == 0 ) {
			if ( !bnf ) {
				fprintf(BNAMEF, "%s\t%s\n", argv[2], istr+4);
				bnf = 1;
			}
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\h ", 3) == 0 ) {
			if ( !bnf ) {
				fprintf(BNAMEF, "%s\t%s\n", argv[2], istr+3);
				bnf = 1;
			}
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\st ", 4) == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\ict ", 5) == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\ip ", 4) == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 빈줄 삽입
		if ( strcasecmp(istr, "\\b") == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strcasecmp(istr, "\\b ") == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\ich ", 5) == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\io ", 4) == 0 ||
				strncasecmp(istr, "\\io1 ", 5) == 0 ||
				strncasecmp(istr, "\\io2 ", 5) == 0 ||
				strncasecmp(istr, "\\io3 ", 5) == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strcasecmp(istr, "\\ine") == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strcasecmp(istr, "\\ine ") == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 새로운 장 시작
		if ( strncasecmp(istr, "\\c ", 3) == 0 ) {
			if ( istr[3] < '0' || istr[3] > '9' ) {
				printf("err2: %s[%s]\n", argv[1], istr);
				p_tag = ' ';
				continue;
			}
			sscanf(istr+3, "%d", &cnum);
			if ( p_cnum+1 != cnum ) {
				printf("err3: %s[%s]\n", argv[1], istr);
			}
			p_cnum = cnum;
			p_pnum = 0;
			p_tag = ' ';
			continue;
		}
		// 주제
		if ( strncasecmp(istr, "\\s ", 3) == 0 ) {
			p_tag = ' ';
			continue;
		}
		if ( strncasecmp(istr, "\\sk ", 4) == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 설명?
		if ( strncasecmp(istr, "\\d ", 3) == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 각주
		if ( strncasecmp(istr, "\\f ", 3) == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 참조?
		if ( strncasecmp(istr, "\\r ", 3) == 0 ) {
			p_tag = ' ';
			continue;
		}
		// ??
		if ( strncasecmp(istr, "\\mr ", 4) == 0 ||
				strncasecmp(istr, "\\ms ", 4) == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 절
		if ( strncasecmp(istr, "\\v ", 3) == 0 ) {
			if ( istr[3] < '0' || istr[3] > '9' ) {
				printf("err4: %s[%s]\n", argv[1], istr);
				p_tag = ' ';
				continue;
			}
			sscanf(istr+3, "%d", &pnum);
			if ( p_pnum+1 != pnum ) {
				printf("err5: %s[%s]\n", argv[1], istr);
			}
			p_pnum = pnum;

			bp = istr + 3;
			while ( *bp != '\0' && *bp != ' ' ) bp++;
			while ( *bp == ' ' ) bp++;
			if ( cnum != 1 || pnum != 1 ) {
				print_ptxt(OUTF, ostr);
				op = ostr;
			}
			sprintf(op, "%s %02d:%02d %s", argv[1], cnum, pnum, bp);
			op = op + strlen(op);
			p_tag = 'v';
		}
		// 밀어쓰기
		else if ( strncasecmp(istr, "\\q", 2) == 0 ) {
			if ( p_tag == 'v' ) {
				sprintf(op, "%s", istr+2);
				op = op + strlen(op);
			}
		}
		// 문단
		else if ( strncasecmp(istr, "\\p ", 3) == 0 ) {
			if ( p_tag == 'v' ) {
				sprintf(op, "%s", istr+3);
				op = op + strlen(op);
			}
		}
		else if ( strcasecmp(istr, "\\p") == 0 ) {
			p_tag = ' ';
			continue;
		}
		// 다시 당겨쓰기
		else if ( strcasecmp(istr, "\\m") == 0 ) {
			p_tag = ' ';
			continue;
		}
		else if ( strcasecmp(istr, "\\m ") == 0 ) {
			p_tag = ' ';
			continue;
		}
		else if ( strncasecmp(istr, "\\m ", 3) == 0 ) {
			if ( p_tag == 'v' ) {
				sprintf(op, "%s", istr+3);
				op = op + strlen(op);
			}
		}
		else if ( strcasecmp(istr, "\\z") == 0 ||
				strcasecmp(istr, "\\z ") == 0 ) {
			break;
		}
		else {
			printf("err6: %s[%s]\n", argv[1], istr);
		}
	}

	print_ptxt(OUTF, ostr);
	fclose(INF);
	fclose(OUTF);
	fclose(BNAMEF);

	if ( (OUTF=fopen("testchr.txt", "a")) != NULL ) {
		for ( i = 0 ; i < 256 ; i++ ) {
			if ( testchr[i] ) fprintf(OUTF, "%03d[%02x]: [%c]\n", 
				i, i, i);
		}
		fclose(OUTF);
	}
}
