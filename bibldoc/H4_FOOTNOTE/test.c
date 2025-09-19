#include <stdio.h>

main(int argc, char *argv[])
{
 int num, null_linep, p_vnum, p_cnum, p_pnum, vnum, cnum, pnum, flinep;
 char istr[1000], *on_str, *p, fname[200];
 FILE *INF, *OUTF;

	if ( argc != 2 ) {
		printf("%s 입력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[1]);
		exit(0);
	}

	on_str = "";
	null_linep = 1;
	p_vnum = p_cnum = p_pnum = 999999;
	OUTF = NULL;
	while ( fgets(istr, 999, INF) != NULL ) {
		if ( (p=strchr(istr, '\n')) == NULL ) continue;
		*p = '\0';

		if ( strncmp(istr, "* 구    약 *", 12) == 0 ) {
			on_str = "OLD";
			p_vnum = p_cnum = p_pnum = 0;
			null_linep = 1;
			continue;
		}
		if ( strncmp(istr, "* 신    약 *", 12) == 0 ) {
			on_str = "NEW";
			p_vnum = p_cnum = p_pnum = 0;
			null_linep = 1;
			continue;
		}
		p = istr;
		while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
		if ( *p == '\0' ) {
			null_linep = 1;
			continue;
		}

		p = istr;
		num = 0;
		while ( *p >= '0' && *p <= '9' ) {
			num = num * 10 + (int)(*p - '0');
			p++;
		}
		if ( num == 0 ) {
			if ( null_linep ) {
				printf("test1 버림 [%s]\n", istr);
			}
			else {
				if ( OUTF != NULL ) {
					fprintf(OUTF, "$^%s", istr);
				}
			}
			continue;
		}
		if ( *p == '.' ) {
			vnum = num;
			if ( p_vnum + 1 != vnum ) {
				printf("test2 [%s]\n", istr);
				break;
			}

			null_linep = 1;
			p_vnum = vnum;
			p_cnum = p_pnum = 0;

			if ( OUTF != NULL ) {
				fprintf(OUTF, "\n");
				fclose(OUTF);
			}
			sprintf(fname, "%s%02d.TXT", on_str, vnum);
			if ( (OUTF=fopen(fname, "w")) == NULL ) {
				printf("file open error[%s]...\n", fname);
				break;
			}
			flinep = 1;

			continue;
		}
		if ( vnum == 19 && strncmp(p, "편 ", 3) == 0 ) {
			cnum = num; pnum = 0;
			if ( cnum < p_cnum ) {
				printf("test4 [%s]\n", istr);
				continue;
			}
			if ( cnum > p_cnum ) {
				p_cnum = cnum;
				p_pnum = 0;
			}
			if ( pnum < p_pnum ) {
				printf("test5 [%s]\n", istr);
				continue;
			}
			p_pnum = pnum;
			p = p + 2;
		}
		else {
			if ( *p != ':' ) {
				printf("test3 [%s]\n", istr);
				continue;
			}
			cnum = num;
			if ( cnum < p_cnum ) {
				printf("test4 [%s]\n", istr);
				continue;
			}
			if ( cnum > p_cnum ) {
				p_cnum = cnum;
				p_pnum = 0;
			}

			p++;
			num = 0;
			while ( *p >= '0' && *p <= '9' ) {
				num = num * 10 + (int)(*p - '0');
				p++;
			}
			if ( num == 0 ) {
				printf("test5 [%s]\n", istr);
				continue;
			}
			pnum = num;
			if ( pnum < p_pnum ) {
				printf("test5 [%s]\n", istr);
				continue;
			}
			p_pnum = pnum;
		}

/*
		if ( *p != ' ' ) {
			printf("test6 [%s]\n", istr);
			continue;
		}
		while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
		if ( *p == '\0' ) {
			printf("test7 [%s]\n", istr);
			continue;
		}
*/

		null_linep = 0;
		// 정상 출력...
		if ( OUTF != NULL ) {
			if ( flinep ) {
				fprintf(OUTF, "?? %02d:%d%s", cnum, pnum, p);
				flinep = 0;
			}
			else {
				fprintf(OUTF, "\n?? %02d:%d%s", cnum, pnum, p);
			}
		}
	}

	if ( OUTF != NULL ) {
		fprintf(OUTF, "\n");
		fclose(OUTF);
	}
	fclose(INF);
}

