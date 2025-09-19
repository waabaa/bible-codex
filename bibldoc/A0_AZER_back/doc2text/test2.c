#include <stdio.h>
#include <string.h>

main(int argc, char *argv[])
{
 char istr[10000], *p, *q, ostr[1000];
 FILE *INF;

	if ( argc != 2 ) {
		printf("%s ют╥б\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[1]);
		exit(0);
	}

	while ( fgets(istr, 9999, INF) != NULL ) {
		if ( (p=strchr(istr, '\n')) == NULL ) continue;
		*p = '\0';

		p = istr;
		while ( *p != '\0' ) {
			if ( *p == '&' ) {
				q = ostr;
				while ( *p != '\0' && *p != ';' ) {
					*(q++) = *(p++);
				}
				*q = '\0';
				if ( (int)(q-ostr) < 3 || (int)(q-ostr) > 10 ) {
					printf("err %s\n", ostr);
				}
				else {
					printf("%c%c %s\n", ostr[1], ostr[2], ostr);
				}
			}
			else {
				p++;
			}
		}
	}

	fclose(INF);
}

