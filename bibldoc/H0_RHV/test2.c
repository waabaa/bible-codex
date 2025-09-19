#include <stdio.h>

main(int argc, char *argv[])
{
 int i, dp;
 char istr[1000], *p;
 FILE *INF;

	if ( argc < 2 ) {
		printf("%s  ют╥б...\n", argv[0]);
		exit(0);
	}

	for ( i = 1 ; i < argc ; i++ ) {
		if ( (INF=fopen(argv[i], "r")) == NULL ) {
			printf("file open error[%s]...\n", argv[i]);
			exit(0);
		}

		dp = 0;
		while ( fgets(istr, 999, INF) != NULL ) {
			p = istr;
			while ( *p != '\0' ) {
				if ( (unsigned char)(*p) > 0xa0 &&
						(unsigned char)(*(p+1)) > 0xa0 ) {
					if ( (unsigned char)(*p) == 0xa4 ) ;
					else if ( (unsigned char)(*p) == 0xa1 &&
							((unsigned char)(*(p+1)) == 0xae || 
							 (unsigned char)(*(p+1)) == 0xb0) ) {
						dp++;
					}
					else if ( (unsigned char)(*p) == 0xa1 &&
							((unsigned char)(*(p+1)) == 0xaf || 
							 (unsigned char)(*(p+1)) == 0xb1) ) {
						dp--;
					}
					else if ( (unsigned char)(*p) < 0xb0 ) {
						printf("[%s]%c%c[%02x%02x]%s", argv[i], *p, *(p+1), (unsigned char)(*p), (unsigned char)(*(p+1)), istr); getchar();
					}
					p = p + 2;
				}
				else {
					p++;
				}
			}
		}
		if ( dp ) {
			printf("[%s][%d]%s", argv[i], dp, istr); getchar();
		}

		fclose(INF);
	}
}

