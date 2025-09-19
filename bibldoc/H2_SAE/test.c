#include <stdio.h>

main(int argc, char *argv[])
{
 int fn, cnum, pnum, p_cnum, p_pnum;
 char istr[1000], *p;
 FILE *INF;

	if ( argc < 2 ) {
		printf("%s 입력1 {입력2...}\n", argv[0]);
		exit(0);
	}

	for ( fn = 1 ; fn < argc ; fn++ ) {
		printf("[%s]...\n", argv[fn]);
		if ( (INF=fopen(argv[fn], "r")) == NULL ) {
			printf("file open error[%s]...\n", argv[fn]);
			exit(0);
		}

		p_cnum = p_pnum = 0;
		while ( fgets(istr, 999, INF) != NULL ) {
			if ( (p=strchr(istr, '\n')) == NULL ) {
				printf("data error[%s]...\n", istr);
				continue;
			}

			*p = '\0';

			p = istr;
			while ( *p != '\0' && (unsigned char)(*p) > 0x20 ) p++;
			while ( *p == ' ' ) p++;
			if ( *p < '0' || *p > '9' ) {
				printf("data error2[%s]...\n", istr);
				continue;
			}
			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ':' ) {
				printf("data error3[%s]...\n", istr);
				continue;
			}
			p++;
			if ( *p < '0' || *p > '9' ) {
				printf("data error4[%s]...\n", istr);
				continue;
			}
			pnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				pnum = pnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ' ' ) {
				printf("data error5[%s]...\n", istr);
				continue;
			}
			if ( *p != ' ' ) {
				printf("data error6[%s]...\n", istr);
				continue;
			}
			while ( *p == ' ' ) p++;

			while ( *p != '\0' ) {
				if ( (unsigned char)(*p) < 0x80 ) p++;
				else if (  (unsigned char)(*p) > 0xa0 &&
						(unsigned char)(*(p+1)) > 0xa0 ) {
					p = p + 2;
				}
				else {
					break;
				}
			}

			if ( *p != '\0' ) {
				printf("data error7[%s]...\n", istr);
				continue;
			}

			if ( p_cnum != cnum ) {
				if ( p_cnum+1 != cnum ) {
					printf("cnum error[%d-->%d]\n", p_cnum, cnum);
				}
				p_cnum = cnum;
				p_pnum = 0;
			}
			if ( p_pnum+1 != pnum ) {
				printf("pnum error[%d:%d-->%d:%d]\n", 
					p_cnum, p_pnum, cnum, pnum);
			}
			p_pnum = pnum;
		}
		fclose(INF);
	}
}

