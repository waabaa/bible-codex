#include <stdio.h>
main()
{
 int i, l;
 char istr[1000], *p;

	while ( fgets(istr, 999, stdin) != NULL ) {
		p = istr;
		while ( *p != '\0' || *(p+1) != '\0' ) {
			if ( *p == 0x00 ) {
				if ( (unsigned char)(*(p+1)) < 0x80 ) {
					putchar(*(p+1));
				}
				else {
					printf("&#%d;", (unsigned char)(*(p+1)));
				}
				p++; p++;
			}
			else if ( *(p+1) == 0x00 ) {
				putchar(*p);
				p++;
			}
			else {
				printf("&#%d;", ((unsigned char)(*p) << 8) | (unsigned char)(*(p+1)));
				p++; p++;
			}
		}
	}
}
