#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char *vname;
	int cnum;
} VNAME_TYPE;

static VNAME_TYPE VNAME_LIST[66] = {
	{"창세기", 50},		{"출애굽기", 40},	{"레위기", 27},
	{"민수기", 36},		{"신명기", 34},		{"여호수아기", 24},
	{"사사기", 21},		{"룻기", 4},		{"사무엘기상", 31},
	{"사무엘기하", 24},	{"열왕기상", 22},	{"열왕기하", 25},
	{"역대기상", 29},	{"역대기하", 36},	{"에스라", 10},
	{"느헤미야", 13},	{"에스더", 10},		{"욥기", 42},
	{"시편", 150},		{"잠언", 31},		{"전도서", 12},
	{"아가", 8},		{"이사야서", 66},	{"예레미야서", 52},
	{"예레미야애가", 5},	{"에스겔서", 48},	{"다니엘서", 12},
	{"호세아서", 14},	{"요엘", 3},		{"아모스", 9},
	{"오바댜", 1},		{"요나", 4},		{"미가", 7},
	{"나훔", 3},		{"하박국", 3},		{"스바냐", 3},
	{"학개", 2},		{"스가랴", 14},		{"말라기", 4},
	{"마태복음", 28},	{"마가복음", 16},	{"누가복음", 24},
	{"요한복음", 21},	{"사도행전", 28},	{"로마서", 16},
	{"고린도전서", 16},	{"고린도후서", 13},	{"갈라디아서", 6},
	{"에베소서", 6},	{"빌립보서", 4},	{"골로새서", 4},
	{"데살로니가전서", 5},	{"데살로니가후서", 3},	{"디모데전서", 6},
	{"디모데후서", 4},	{"디도서", 3},		{"빌레몬서", 1},
	{"히브리서", 13},	{"야고보서", 5},	{"베드로전서", 5},
	{"베드로후서", 3},	{"요한일서", 5},	{"요한이서", 1},
	{"요한삼서", 1},	{"유다서", 1},		{"요한계시록", 22},
};

main(int argc, char *argv[])
{
 int i, vol, cnum, pnum, lcnt, p_vol, p_cnum, p_pnum;
 char istr[1000], *p, *tp, *ifld[4], fname[200];
 FILE *INF, *OUTF;

	if ( argc != 2 ) {
		printf("%s 입력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file not found[%s]..\n", argv[1]);
		exit(0);
	}

	lcnt = 0;
	p_vol = p_cnum = p_pnum = vol = cnum = pnum = 0;
	OUTF = NULL;
	while ( fgets(istr, 999, INF) != NULL ) {
		lcnt++;
		if ( (p=strchr(istr, '\n')) == NULL ) {
			printf("istr error %d[%s]...\n", lcnt, istr);
			continue;
		}

		*p = '\0';

		p = istr;
		for ( i = 0 ; i < 4 ; i++ ) {
			while ( *p != '\0' && *p != '\t' && (unsigned char)(*p) <= 0x20 ) p++;
			ifld[i] = p;
			while ( *p != '\0' && *p != '\t' ) p++;
			tp = p - 1;
			if ( *p == '\t' ) *(p++) = '\0';
			while ( tp >= ifld[i] && (unsigned char)(*tp) <= 0x20 ) tp--;
			tp++; *tp = '\0';
		}

		if ( strlen(ifld[2]) || strlen(ifld[3]) ) {
			printf("istr error2 %d[%s]...\n", lcnt, istr);
			continue;
		}

		if ( *ifld[0] == '\0' && (strlen(ifld[1]) || strlen(ifld[2]) || strlen(ifld[3])) ) {
			printf("istr error3 %d[%s]...\n", lcnt, istr);
			continue;
		}
		if ( *ifld[0] == '\0' ) {
			continue;
		}

		if ( strncmp(ifld[0], "제 ", 3) == 0 ) {
			p = ifld[0] + 3;
			while ( *p == ' ' ) p++;
			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (int)(*p - '0');
				p++;
			}

			if ( cnum == 0 ) {
				printf("istr error4 %d[%s]...\n", lcnt, istr);
				continue;
			}
			if ( p_cnum + 1 != cnum ) {
				printf("istr error5 %d[%s]...\n", lcnt, istr);
			}

			p_cnum = cnum;
			p_pnum = 0;
			continue;
		}
		if ( *ifld[0] < '0' || *ifld[0] > '9' ) {
			p = ifld[0];
			while ( *p != '\0' && *p != '(' ) p++;
			*p = '\0';
			for ( i = 0 ; i < 66 ; i++ ) {
				if ( strcmp(ifld[0], VNAME_LIST[i].vname) == 0 ) break;
			}

			if ( i >= 66 ) {
				printf("istr error6 %d[%s]...\n", lcnt, istr);
				continue;
			}

			vol = i + 1;
			if ( p_vol + 1 != vol ) {
				printf("istr error7 %d[%s]...\n", lcnt, istr);
			}

			p_vol = vol;
			p_cnum = p_pnum = 0;

			if ( OUTF != NULL ) fclose(OUTF);
			if ( vol < 40 ) {
				sprintf(fname, "OLD%02d.TXT", vol);
			}
			else {
				sprintf(fname, "NEW%02d.TXT", vol - 39);
			}
			if ( (OUTF=fopen(fname, "w")) == NULL ) {
				printf("file open error[%s]...\n", fname);
				exit(0);
			}
			continue;
		}

		p = ifld[0];
		pnum = 0;
		while ( *p >= '0' && *p <= '9' ) {
			pnum = pnum * 10 + (int)(*p - '0');
			p++;
		}

		if ( *p != '\0' || *ifld[1] == '\0' ) {
			printf("istr error6 %d[%s]...\n", lcnt, istr);
			continue;
		}
		if ( p_pnum + 1 != pnum ) {
			printf("istr error7 %d[%s]...\n", lcnt, istr);
			continue;
		}

		fprintf(OUTF, "?? %02d:%02d %s\n", cnum, pnum, ifld[1]);

		p_pnum = pnum;
	}

	if ( OUTF != NULL ) fclose(OUTF);

	fclose(INF);
}

