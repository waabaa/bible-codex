#include <stdio.h>

main(int argc, char *argv[])
{
 int i, vnum, cnum, pnum, p_cnum, p_pnum, p_vpnum, chap_pst;
 int vollist[66][2];
 char istr[1000], *p, fname[200];
 FILE *INF, *OUTF;

	if ( argc != 2 ) {
		printf("%s 출력\n", argv[0]);
		exit(0);
	}

	for ( i = 0 ; i < 66 ; i++ ) {
		vollist[i][0] = vollist[i][1] = -1;
	}
	if ( (OUTF=fopen(argv[1], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[1]);
		exit(0);
	}
	chap_pst = 0;
	for ( vnum = 1 ; vnum <= 66 ; vnum++ ) {
		if ( vnum <= 39 ) {
			sprintf(fname, "OLD%02d.TXT", vnum);
		}
		else {
			sprintf(fname, "NEW%02d.TXT", vnum - 39);
		}

		if ( (INF=fopen(fname, "r")) == NULL ) {
			printf("file not found[%s]...\n", fname);
			exit(0);
		}

		p_cnum = p_pnum = p_vpnum = 0;
		while ( fgets(istr, 999, INF) != NULL ) {
			p = istr + strlen(istr) - 1;
			while ( p >= istr && (*p == '\n' || *p == '\r' ) ) p--;
			p++; *p = '\0';

			p = istr;
			while ( (unsigned char)(*p) > 0x20 ) p++;
			while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			if ( *p < '0' || *p > '9' ) {
				printf("data error1[%s]...\n", istr); continue;
			}
			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ':' ) {
				printf("data error2[%s]...\n", istr); continue;
			}
			p++;
			if ( *p < '0' || *p > '9' ) {
				printf("data error3[%s]...\n", istr); continue;
			}

			pnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				pnum = pnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ' ' ) {
				printf("data error4[%s]...\n", istr); continue;
			}
			p++;

			if ( p_cnum != cnum ) {
				if ( p_cnum + 1 == cnum ) {
					if ( p_pnum && p_pnum != p_vpnum ) {
						printf("유효절 차이[%s %d:%d->%d\n", fname, p_cnum, p_pnum, p_vpnum);
					}
					if ( p_vpnum ) {
						vollist[vnum-1][0] = p_cnum;
						if ( vollist[vnum-1][1] == -1 ) {
							vollist[vnum-1][1] = chap_pst;
						}
						fprintf(OUTF, "\t%03d\n", p_vpnum);
						chap_pst++;
					}
				}
				else {
					printf("cnum error[%s: %d-->%d]\n", fname, p_cnum, cnum);
				}
				p_cnum = cnum;
				p_pnum = p_vpnum = 0;
			}
			if ( p_pnum + 1 != pnum ) {
				printf("pnum error[%s: %d:%d-->%d]\n", fname, p_cnum, p_pnum, pnum);
			}
			p_pnum = pnum;
			while ( *p == ' ' ) p++;
			if ( *p != '\0' ) p_vpnum = pnum;
		}
		if ( p_pnum && p_pnum != p_vpnum ) {
			printf("유효절 차이[%s %d:%d->%d\n", fname, p_cnum, p_pnum, p_vpnum);
		}
		if ( p_vpnum ) {
			vollist[vnum-1][0] = p_cnum;
			if ( vollist[vnum-1][1] == -1 ) {
				vollist[vnum-1][1] = chap_pst;
			}
			fprintf(OUTF, "\t%03d\n", p_vpnum);
			chap_pst++;
		}

		fclose(INF);
	}

	fprintf(OUTF, "\n");
	for ( i = 0 ; i < 66 ; i++ ) {
		fprintf(OUTF, "\t{ %d, %d },\n", vollist[i][0], vollist[i][1]);
	}

	fclose(OUTF);
}

