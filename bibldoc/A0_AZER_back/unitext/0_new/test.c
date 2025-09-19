#include <stdio.h>
main()
{
 int i, l;
 char istr[500];

	while ( (l = fread(istr, 1, 499, stdin)) == 499 ) ;
	istr[l] = '\0';

	for ( i = 0 ; i < l ; i++ ) {
		printf("test %d[%02x]\n", i, istr[i]);
	}
}
