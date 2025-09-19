#include <stdio.h>
#include <string.h>

void print_ptxt(FILE *OUTF, char *bname, int cnum, int pnum, char *ostr)
{
 char *p, *tp, *q, *bq;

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
			else if ( *p == '' ) {
				p++;
			}
			else {
				*(q++) = *(p++);
			}
		}
		while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
		if ( *p == '\0' ) break;
		*(q++) = ' ';
	}
	*q = '\0';

	fprintf(OUTF, "%s %02d:%02d %s\n", bname, cnum, pnum, bq);
}

char IBUF[1000000];

main(int argc, char *argv[])
{
 int i, l, cnum, p_cnum, pnum, p_pnum, bnf;
 char *istr, p_bname[100], *bname, *p, *tibuf, *e_tibuf;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[1]);
		exit(0);
	}
	l = fread(IBUF, 1, 999999, INF);
//	p = IBUF;
//	while ( p < IBUF + l ) {
//		if ( *p != '\n' && (unsigned char)(*p) < 0x20 ) *p = 0x20;
//		p++;
//	}
	fclose(INF);

printf("test [%d]\n", l); getchar();

	if ( (OUTF=fopen(argv[2], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[2]);
		exit(0);
	}

	p_cnum = p_pnum = 0; bnf = 0; p_bname[0] = '\0';
	tibuf = IBUF; e_tibuf = IBUF + l;
	while ( 1 ) {
		istr = tibuf;
		while ( tibuf < e_tibuf && *tibuf != '\n' ) tibuf++;
		if ( tibuf >= e_tibuf ) break;
		*(tibuf++) = '\0';

printf("test [%s][%ld]", istr, istr);
printf("[%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c]", *istr, *(istr+1), *(istr+2), *(istr+3), *(istr+4), *(istr+5), *(istr+6), *(istr+7), *(istr+8), *(istr+9), *(istr+10), *(istr+11), *(istr+12), *(istr+13), *(istr+14), *(istr+15), *(istr+16), *(istr+17), *(istr+18), *(istr+19));
printf("[%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x]\n", (unsigned char)(*istr), (unsigned char)(*(istr+1)), (unsigned char)(*(istr+2)), (unsigned char)(*(istr+3)), (unsigned char)(*(istr+4)), (unsigned char)(*(istr+5)), (unsigned char)(*(istr+6)), (unsigned char)(*(istr+7)), (unsigned char)(*(istr+8)), (unsigned char)(*(istr+9)), (unsigned char)(*(istr+10)), (unsigned char)(*(istr+11)), (unsigned char)(*(istr+12)), (unsigned char)(*(istr+13)), (unsigned char)(*(istr+14)), (unsigned char)(*(istr+15)), (unsigned char)(*(istr+16)), (unsigned char)(*(istr+17)), (unsigned char)(*(istr+18)), (unsigned char)(*(istr+19))); getchar();
		p = istr;
		if ( *p < '0' || *p > '9' ) {
			printf("err2: %s[%s]\n", argv[1], istr);
			continue;
		}
		while ( *p >= '0' && *p <= '9' ) p++;
		while ( *p == ' ' ) p++;
		bname = p;
		while ( (unsigned char)(*p) > 0x20 ) p++;
		if ( *p == '\0' ) {
			printf("err3: %s[%s]\n", argv[1], istr);
			continue;
		}
		*(p++) = '\0';
		if ( p_bname[0] != '\0' && strcmp(p_bname, bname) != 0 ) {
			printf("err4: %s[%s]\n", argv[1], istr);
			continue;
		}
		strcpy(p_bname, bname);
		while ( *p == ' ' ) p++;
		if ( *p < '0' || *p > '9' ) {
			printf("err5: %s[%s]\n", argv[1], istr);
			continue;
		}
		cnum = 0;
		while ( *p >= '0' && *p <= '9' ) {
			cnum = cnum * 10 + *p - '0';
			p++;
		}
		if ( *p != ':' ) {
			printf("err6: %s[%s]\n", argv[1], istr);
			continue;
		}
		p++;
		while ( *p == ' ' ) p++;
		pnum = 0;
		if ( *p < '0' || *p > '9' ) {
			printf("err7: %s[%s]\n", argv[1], istr);
			continue;
		}
		while ( *p >= '0' && *p <= '9' ) {
			pnum = pnum * 10 + *p - '0';
			p++;
		}
		while ( *p == ' ' ) p++;

		if ( pnum == 1 ) {
			if ( p_cnum + 1 != cnum ) {
				printf("err8: %s[%s]\n", argv[1], istr);
				continue;
			}
			p_cnum = cnum;
		}
		else {
			if ( p_pnum + 1 != pnum ) {
				printf("err9: %s[%s]\n", argv[1], istr);
				continue;
			}
			p_pnum = pnum;
		}

		print_ptxt(OUTF, bname, cnum, pnum, p);
	}

	fclose(INF);
	fclose(OUTF);
}

