#include <stdio.h>

main(int argc, char *argv[])
{
 char istr[2000], ostr[2000], *p, *q;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) != NULL ) {
		if ( (OUTF=fopen(argv[2], "w")) != NULL ) {
			while ( fgets(istr, 1999, INF) != NULL ) {
				p = istr; q = ostr;
				while ( (*p != 0x00 || *(p+1) != 0x00) &&
						(*p != 0x00 || *(p+1) != '\n') ) {
if ( *p != 0x00 ) {
//	sprintf(q, "??[%c%c]", *p, *(p+1));
//	q = q + 6;
	*(q++) = *p;
}
else *(q++) = 0x00;
					p++;
/*
if ( *p == '<' ) {
	strcpy(q, "&gt;");
	q = q + 4;
}
else if ( *p == '>' ) {
	strcpy(q, "&lt;");
	q = q + 4;
}
else *(q++) = *p;
*/
					*(q++) = *p;
					p++;
				}
*(q++) = 0x00; *(q++) = '\n'; *q = '\0';

/*
p = ostr;
if ( *p < '0' || *p > '9' ) continue;
p++;
while ( *p >= '0' && *p <= '9' ) p++;
if ( *p != ' ' ) continue;
p++;
while ( *p == ' ' ) p++;
while ( *p != '\0' && *p != ' ' ) p++;
if ( *p == '\0' ) continue;
p++;
while ( *p == ' ' ) p++;
if ( *p < '0' || *p > '9' ) continue;
p++;
while ( *p >= '0' && *p <= '9' ) p++;
while ( *p == ' ' ) p++;
if ( *p != ':' ) continue;
p++;
while ( *p == ' ' ) p++;
if ( *p < '0' || *p > '9' ) continue;
while ( *p >= '0' && *p <= '9' ) p++;
while ( *p == ' ' ) p++;
*/

				fwrite(ostr, 1, (int)(q-ostr), OUTF);
			}
			fclose(OUTF);
		}
		fclose(INF);
	}
}


