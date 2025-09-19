#include <stdio.h>

static char *vnamelist[66] = {
	"창세기", "출애굽기", "레위기",
	"민수기", "신명기", "여호수아",
	"사사기", "룻기", "사무엘상",
	"사무엘하", "열왕기상", "열왕기하",
	"역대상", "역대하", "에스라",
	"느헤미야", "에스더", "욥기",
	"시편", "잠언", "전도서",
	"아가", "이사야", "예레미야",
	"예레미야애가", "에스겔", "다니엘",
	"호세아", "요엘", "아모스",
	"오바댜", "요나", "미가",
	"나훔", "하박국", "스바냐",
	"학개", "스가랴", "말라기",
	"마태복음", "마가복음", "누가복음",
	"요한복음", "사도행전", "로마서",
	"고린도전서", "고린도후서", "갈라디아서",
	"에베소서", "빌립보서", "골로새서",
	"데살로니가전서", "데살로니가후서", "디모데전서",
	"디모데후서", "디도서", "빌레몬서",
	"히브리서", "야고보서", "베드로전서",
	"베드로후서", "요한1서", "요한2서",
	"요한3서", "유다서", "요한계시록",
};

static char obuf[100000], nbuf[100000];
main(int argc, char *argv[])
{
 int i, fnum, cnum, pnum, p_cnum, p_pnum, p_r_pnum, o_cnum[2], n_cnum;
 char istr[1000], *p, inf[200], outf[200], outf_header[200], *obuf_p, *nbuf_p;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력dir 출력dir\n", argv[0]);
		exit(0);
	}

	for ( fnum = 0 ; fnum < 66 ; fnum++ ) {
		if ( fnum < 39 ) {
			sprintf(inf, "%s/OLD%02d.TXT", argv[1], fnum+1);
			sprintf(outf_header, "%s/%02d%s", argv[2], fnum+1, vnamelist[fnum]);
		}
		else {
			sprintf(inf, "%s/NEW%02d.TXT", argv[1], fnum-38);
			sprintf(outf_header, "%s/%02d%s", argv[2], fnum+1, vnamelist[fnum]);
		}
		if ( (INF=fopen(inf, "r")) == NULL ) {
			printf("file open error[%s]...\n", inf);
			continue;
		}
	
		p_cnum = p_pnum = p_r_pnum = 0;
		obuf[0] = nbuf[0] = '\0'; o_cnum[0] = o_cnum[1] = n_cnum = 0;
		while ( fgets(istr, 999, INF) != NULL ) {
			p = istr;
			while ( *p != '\0' && (unsigned char)(*p) > 0x20 ) p++;
			while ( *p == ' ' ) p++;
			if ( *p < '0' || *p > '9' ) {
				printf("data error1[%s]...\n", istr);
				continue;
			}
			cnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				cnum = cnum * 10 + (int)(*p - '0');
				p++;
			}
			if ( *p != ':' ) {
				printf("data error2[%s]...\n", istr);
				continue;
			}
			p++;
			pnum = 0;
			while ( *p >= '0' && *p <= '9' ) {
				pnum = pnum * 10 + (int)(*p - '0');
				p++;
			}
			while ( *p == ' ' ) p++;
	
			if ( p_cnum != cnum && p_cnum+1 != cnum ) {
				printf("data error3[%s]...\n", istr);
				p_cnum = cnum;
				p_pnum = p_r_pnum = 0;
				continue;
			}
	
			if ( p_cnum + 1 == cnum ) {
				if ( p_cnum ) {
					*(nbuf_p++) = '\n';
					*nbuf_p = '\0';
				}

printf("test o_cnum[%d:%d], n_cnum[%d]\n", o_cnum[0], o_cnum[1], n_cnum);
				if ( strlen(obuf)+strlen(nbuf) <= 6500 ) {
					o_cnum[1] = n_cnum;
					if ( n_cnum == 1 ) o_cnum[0] = 1;
					strcpy(obuf+strlen(obuf), nbuf);
					nbuf_p = nbuf;
				}
				else {
					if ( o_cnum[0] ) {
						sprintf(outf, "%s_%03d_%03d.txt", outf_header, o_cnum[0], o_cnum[1]);
printf("test ............ [%s]\n", outf);
						if ( (OUTF=fopen(outf, "w")) == NULL ) {
							printf("file open error[%s]...\n", outf);
							exit(0);
						}
						fprintf(OUTF, "%s", obuf);
						fclose(OUTF);
					}

					strcpy(obuf, nbuf);
					nbuf_p = nbuf;
					o_cnum[0] = o_cnum[1] = n_cnum;
				}

				n_cnum = p_cnum = cnum;
				p_pnum = p_r_pnum = 0;

				if ( strcmp(vnamelist[fnum], "시편") == 0 ) {
					sprintf(nbuf_p, "[%s %d편]\n", vnamelist[fnum], cnum);
					nbuf_p = nbuf_p + strlen(nbuf_p);
				}
				else {
					sprintf(nbuf_p, "[%s %d장]\n", vnamelist[fnum], cnum);
					nbuf_p = nbuf_p + strlen(nbuf_p);
				}
			}
	
			if ( p_pnum+1 != pnum ) {
				printf("data error3[%s]...\n", istr);
				p_pnum = p_r_pnum = pnum;
				continue;
			}
	
			if ( *p != '\0' && *p != '\n' ) {
				for ( i = p_r_pnum+1 ; i < pnum ; i++ ) {
					sprintf(nbuf_p, "%d. \n", i);
					nbuf_p = nbuf_p + strlen(nbuf_p);
				}
				sprintf(nbuf_p, "%d. %s", pnum, p);
				nbuf_p = nbuf_p + strlen(nbuf_p);
				p_r_pnum = pnum;
			}
	else printf("null...\n");
			p_pnum = pnum;
		}
	
		if ( p_cnum ) {
			*(nbuf_p++) = '\n';
			*nbuf_p = '\0';
		}

		if ( strlen(obuf)+strlen(nbuf) <= 6500 ) {
			o_cnum[1] = n_cnum;
			if ( n_cnum == 1 ) o_cnum[0] = 1;
			strcpy(obuf+strlen(obuf), nbuf);
		}
		else {
			if ( o_cnum[0] ) {
				sprintf(outf, "%s_%03d_%03d.txt", outf_header, o_cnum[0], o_cnum[1]);
				if ( (OUTF=fopen(outf, "w")) == NULL ) {
					printf("file open error[%s]...\n", outf);
					exit(0);
				}
				fprintf(OUTF, "%s", obuf);
				fclose(OUTF);
			}

			strcpy(obuf, nbuf);
			o_cnum[0] = o_cnum[1] = n_cnum;
		}

		if ( o_cnum[0] ) {
			sprintf(outf, "%s_%03d_%03d.txt", outf_header, o_cnum[0], o_cnum[1]);
			if ( (OUTF=fopen(outf, "w")) == NULL ) {
				printf("file open error[%s]...\n", outf);
				exit(0);
			}
			fprintf(OUTF, "%s", obuf);
			fclose(OUTF);
		}

		fclose(INF);
	}
}

