#include <stdio.h>
#include <stdlib.h>
#include <string.h>

main(int argc, char *argv[])
{
 int ar_i;
 char istr[1000], ostr[2000], *p, *q, outf[200], comdstr[500], tstr[10];
 FILE *INF, *OUTF;

	if ( argc < 3 ) {
		printf("%s 입력1 {입력2 ...} 출력DIR\n", argv[0]);
		exit(0);
	}

	sprintf(comdstr, "mkdir %s", argv[argc-1]);
	system(comdstr);

	strcpy(tstr, "０");
	for ( ar_i = 1 ; ar_i < argc-1 ; ar_i++ ) {
		sprintf(outf, "%s/%s", argv[argc-1], argv[ar_i]);
		if ( (OUTF=fopen(outf, "w")) == NULL ) {
			printf("file open error[%s]...\n", outf);
			exit(0);
		}
		if ( (INF=fopen(argv[ar_i], "r")) == NULL ) {
			printf("file open error[%s]...\n", argv[ar_i]);
			exit(0);
		}

		while ( fgets(istr, 999, INF) != NULL ) {
			if ( (p=strchr(istr, '\n')) == NULL ) {
				printf("data error1[%s: %s]\n", argv[ar_i], istr);
				break;
			}
			while ( p >= istr && (unsigned char)(*p) < 0x20 ) p--;
			p++; *p = '\0';

			p = istr; q = ostr;
			while ( (unsigned char)(*p) > 0x20 ) *(q++) = *(p++);
			while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) *(q++) = *(p++);
			while ( *p >= '0' && *p <= '9' ) *(q++) = *(p++);
			if ( *p != ':' ) {
				printf("data error2[%s: %s]\n", argv[ar_i], istr);
				break;
			}
			*(q++) = *(p++);
			while ( *p >= '0' && *p <= '9' ) *(q++) = *(p++);
			if ( *p != ' ' ) {
				printf("data error3[%s: %s]\n", argv[ar_i], istr);
				break;
			}
			*(q++) = *(p++);

			while ( *p != '\0' ) {
				if ( strncmp(p, "０", 2) >= 0 &&
						strncmp(p, "９", 2) <= 0 ) {
					p++;
					*(q++) = '0' + ((unsigned char)(*p) - (unsigned char)tstr[1]);
					p++;
				}
				else if ( (unsigned char)(*p) > 0xa0 &&
						(unsigned char)(*(p+1)) > 0xa0 ) {
					*(q++) = *(p++); *(q++) = *(p++);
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

