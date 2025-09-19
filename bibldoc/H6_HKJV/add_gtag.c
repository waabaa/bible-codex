#include <stdio.h>
#include <stdlib.h>
#include <string.h>

main(int argc, char *argv[])
{
 int i, ar;
 char inf[200], outf[200], istr[1000], ostr[1000], *p, *q;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력dir 출력dir\n", argv[0]);
		exit(0);
	}

	for ( i = 0 ; i < 66 ; i++ ) {
		if ( i < 39 ) {
			sprintf(inf, "%s/OLD%02d.TXT", argv[1], i+1);
			sprintf(outf, "%s/OLD%02d.TXT", argv[2], i+1);
		}
		else {
			sprintf(inf, "%s/NEW%02d.TXT", argv[1], i-38);
			sprintf(outf, "%s/NEW%02d.TXT", argv[2], i-38);
		}

		if ( (INF=fopen(inf, "r")) == NULL ) {
			printf("file not found[%s]...\n", inf);
			exit(0);
		}
		if ( (OUTF=fopen(outf, "w")) == NULL ) {
			printf("file not found[%s]...\n", outf);
			exit(0);
		}

		while ( fgets(istr, 999, INF) != NULL ) {
			if ( (p=strchr(istr, '\n')) == NULL ) {
				printf("data error1[%s]...\n", istr);
				continue;
			}
			*p = '\0';
			p--;
			while ( p >= istr && *p == '\r' ) p--;
			p++; *p = '\0';

			p = istr; q = ostr;
			while ( *p != '\0' ) {
				if ( *p == '{' ) {
					if ( strncmp(p, "{주}", 4) == 0 ) {
						p = p + 4;
						strcpy(q, "{<font class=tk4l_g1>주</font>}");
						q = q + 31;
					}
					else if ( strncmp(p, "{여호와}", 8) == 0 ) {
						p = p + 8;
						strcpy(q, "{<font class=tk4l_g1>여호와</font>}");
						q = q + 35;
					}
					else if ( strncmp(p, "{하나님}", 8) == 0 ) {
						p = p + 8;
						strcpy(q, "{<font class=tk4l_g1>하나님</font>}");
						q = q + 35;
					}
					else if ( strncmp(p, "{예수}", 6) == 0 ) {
						p = p + 6;
						strcpy(q, "{<font class=tk4l_g1>예수</font>}");
						q = q + 33;
					}
					else {
						*(q++) = *(p++);
					}
				}
				else if ( *p == '[' ) {
					if ( strncmp(p, "[주]", 4) == 0 ) {
						p = p + 4;
						strcpy(q, "[<font class=tk4l_g2>주</font>]");
						q = q + 31;
					}
					else if ( strncmp(p, "[여호와]", 8) == 0 ) {
						p = p + 8;
						strcpy(q, "[<font class=tk4l_g2>여호와</font>]");
						q = q + 35;
					}
					else if ( strncmp(p, "[하나님]", 8) == 0 ) {
						p = p + 8;
						strcpy(q, "[<font class=tk4l_g2>하나님</font>]");
						q = q + 35;
					}
					else if ( strncmp(p, "[예수]", 6) == 0 ) {
						p = p + 6;
						strcpy(q, "[<font class=tk4l_g2>예수</font>]");
						q = q + 33;
					}
					else {
						*(q++) = *(p++);
					}
				}
				else if ( strncmp(p, "¶", 2) == 0 ) {
					p = p + 2;
				}
				else {
					*(q++) = *(p++);
				}
			}
			*q = '\0';

			fprintf(OUTF, "%s\n", ostr);
		}

		fclose(INF);
		fclose(OUTF);
	}
}

