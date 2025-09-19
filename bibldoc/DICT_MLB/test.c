#include <stdio.h>

static char buf[20000000], word[1000];
main(int argc, char *argv[])
{
 int l, err;
 char *p, *q, *bp, *tp, *ep, *bq, ch;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[0]);
		exit(0);
	}
	l = fread(buf, 1, 19999999, INF);
	fclose(INF);
	if ( l >= 19999999 ) {
		printf("file size overflow..\n");
		exit(0);
	}

	*(buf+l) = '\0';
	q = p = buf;
	while ( (ep=strstr(p, "\t$$")) != NULL ) {
		err = 0;
bq = q;
		while ( p < ep && *p != '\t' ) {
			if ( (unsigned char)(*p) < 0x80 ) {
				*(q++) = *(p++);
			}
			else if ( (unsigned char)(*p) > 0xa0 && (unsigned char)(*(p+1)) > 0xa0 ) {
				*(q++) = *(p++); *(q++) = *(p++);
			}
			else {
				printf("\ttest 1 %02x(%d) error\n", (unsigned char)(*p), (int)(q-bq));
				err = 1;
				*(q++) = *(p++);
			}
		}
		if ( p >= ep ) {
			printf("field error...\n");
			break;
		}
ch = *q; *q = '\0'; strcpy(word, bq); *q = ch;
		*(q++) = *(p++);

		while ( p < ep && (unsigned char)(*p) <= 0x20 ) p++;
		while ( p < ep ) {
			if ( strncmp(p, ".  ", 3) == 0 ) {
				p = p + 3;
				while ( p < ep && (unsigned char)(*p) <= 0x20 ) p++;
				*(q++) = '.'; *(q++) = '\n'; 
			}
			else if ( (unsigned char)(*p) < 0x80 ) {
				*(q++) = *(p++);
			}
			else if ( (unsigned char)(*p) > 0xa0 && (unsigned char)(*(p+1)) > 0xa0 ) {
				*(q++) = *(p++); *(q++) = *(p++);
			}
			else {
				printf("\ttest 2 %02x(%d) error\n", (unsigned char)(*p), (int)(q-bq));
				err = 1;
				*(q++) = *(p++);
			}
		}

		p = ep + 3;
		while ( *p != '\0' && *p != '\n' ) p++;
		if ( *p == '\n' ) p++;
		strncpy(q, "\t$$\n", 4); q = q + 4;
if ( err ) printf("[%s] error...\n", word);
	}
	*q = '\0';

	if ( (OUTF=fopen(argv[2], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[2]);
		exit(0);
	}
	fwrite(buf, 1, (int)(q-buf), OUTF);
	fclose(OUTF);
}

