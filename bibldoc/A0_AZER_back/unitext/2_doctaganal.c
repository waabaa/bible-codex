#include <stdio.h>
#include <string.h>
#include "../../../../searchi/kcir/kcir.h"
#include "../../../../searchi/kcir/ch_table.h"

void doctaganal(char *obuf, char *e_obuf, char *ibuf)
{
 int cp_flag, p_cnum, cnum, pnum, p_pnum;
 char *p, *q, vcode[20], vname[80], *tp, *bp, *ep, errtag[50];

	p = ibuf; q = obuf; cp_flag = 0; p_cnum = 0; p_pnum = -1;
	while ( *p != '\0' ) {
		if ( *p == '\\' ) {
strncpy(errtag, p+1, 49); errtag[49] = '\0';
			if ( strncmp(p+1, "id", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
printf("test id=[%s]\n", errtag);
				// 권 코드 읽기
				p = p + 3;
				while ( *p != '\0' && *p != '\n' &&
					!alphap[(unsigned char)(*p)] ) p++;
				bp = p;
				while ( *p != '\0' && *p != '\n' &&
					alphap[(unsigned char)(*p)] ) p++;
				if ( (int)(p-bp) > 0 && (int)(p-bp) < 20 ) {
					strncpy(vcode, bp, (int)(p-bp));
					vcode[(int)(p-bp)] = '\0';
					printf("test 권 코드=[%s]\n", vcode);
				}
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( strncmp(p+1, "ide", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 폰트 정보
				p = p + 4;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( *(p+1) == 'h' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 권명이? 권 서두에 사용
				p = p + 2;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( strncmp(p+1, "mt", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 권명
				p = p + 3;
				while ( *p != '\0' && *p != '\n' &&
					!alphap[(unsigned char)(*p)] ) p++;
				bp = p;
				while ( *p != '\0' && *p != '\n' ) p++;

				if ( (int)(p-bp) > 0 && (int)(p-bp) < 80 ) {
					strncpy(vname, bp, (int)(p-bp));
					vname[(int)(p-bp)] = '\0';
					printf("test 권 이름=[%s]\n", vname);
				}
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( strncmp(p+1, "mt1", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 권명
				p = p + 4;
				while ( *p != '\0' && *p != '\n' &&
					!alphap[(unsigned char)(*p)] ) p++;
				bp = p;
				while ( *p != '\0' && *p != '\n' ) p++;

				if ( (int)(p-bp) > 0 && (int)(p-bp) < 80 ) {
					strncpy(vname, bp, (int)(p-bp));
					vname[(int)(p-bp)] = '\0';
					printf("test 권 이름=[%s]\n", vname);
				}
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( strncmp(p+1, "mt2", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 권 서두에 사용
				p = p + 4;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( strncmp(p+1, "imt", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 권 서두에 사용
				p = p + 4;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( strncmp(p+1, "ip", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 권 서두에 사용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "sp", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 아가서의 화자 표기용인듯
				p = p + 3;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
			}
			else if ( strncmp(p+1, "restore", 7) == 0 &&
					!alphap[(unsigned char)(*(p+8))] ) {
				// 번역 정보
				p = p + 8;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
			}
			else if ( strncmp(p+1, "iot", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 편집용
				p = p + 4;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "io1", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 편집용
				p = p + 4;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "io2", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 편집용
				p = p + 4;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "io3", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 편집용
				p = p + 4;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "li", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "iq", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "sc*", 3) == 0 ) {
				// 편집용
				p = p + 3;
			}
			else if ( strncmp(p+1, "sc", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "ms", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "mr", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( *(p+1) == 'd' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 편집용
				p = p + 2;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "qs", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "s2", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				// 편집용
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( strncmp(p+1, "ine", 3) == 0 &&
					!alphap[(unsigned char)(*(p+4))] ) {
				// 서두 끝 표시?
				p = p + 4;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( *(p+1) == 'c' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 장 번호 표시
				p = p + 2;
				while ( *p != '\0' && *p != '\n' &&
					!alphap[(unsigned char)(*p)] ) p++;
				if ( *p >= '0' && *p <= '9' ) sscanf(p, "%d", &cnum);
				else cnum = 0;
				if ( p_cnum + 1 != cnum ) {
					printf("test cnum error[%d]\n", cnum);
				}
				p_cnum = cnum;
				p_pnum = 0;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
				cp_flag = 0;
			}
			else if ( *(p+1) == 's' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 섹션별 주제 표시
				p = p + 2;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
			}
			else if ( *(p+1) == 'r' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 섹션별 주제 관련 말씀?
				p = p + 2;
				while ( *p != '\0' && *p != '\n' ) p++;
				if ( *p == '\n' ) p++;
			}
			else if ( *(p+1) == 'p' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 다음줄로 편집
				p = p + 2;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( *(p+1) == 'v' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 절 번호 표시
				p = p + 2;
				while ( *p != '\0' && *p != '\n' &&
					!alphap[(unsigned char)(*p)] ) p++;
				if ( *p >= '0' && *p <= '9' ) sscanf(p, "%d", &pnum);
				else pnum = 0;
				if ( p_pnum + 1 != pnum ) {
					printf("test pnum error[%d]\n", pnum);
				}
				p_pnum = pnum;
				while ( numchrp[(unsigned char)(*p)] ) p++;
				if ( !alphap[(unsigned char)(*p)] ) p++;
				cp_flag = 1;
				sprintf(q, "\n%s %02d:%02d ", vcode, cnum, pnum);
				q = q + strlen(q);
			}
			else if ( *(p+1) == 'x' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// footer
				if ( (tp=strstr(p+2, "\\x*")) == NULL ) {
					printf("test comment error...\n");
					p = p + 2;
				}
				else {
					p = tp + 3;
				}
			}
			else if ( *(p+1) == 'q' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 안으로 밀어 편집
				p = p + 2;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( *(p+1) == 'm' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 앞으로 당겨 편집
				p = p + 2;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( *(p+1) == 'b' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 빈 라인 추가
				p = p + 2;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
			}
			else if ( *(p+1) == 'f' &&
					!alphap[(unsigned char)(*(p+2))] ) {
				// 주석
				if ( (tp=strstr(p+2, "\\f*")) == NULL ) {
					printf("test 주석 error...\n");
					p = p + 2;
				}
				else {
					p = tp + 3;
				}
			}
			else if ( strncmp(p+1, "bk*", 3) == 0 ) {
				p = p + 3;
				if ( cp_flag ) {
					*(q++) = ']';
				}
			}
			else if ( strncmp(p+1, "bk", 2) == 0 &&
					!alphap[(unsigned char)(*(p+3))] ) {
				p = p + 3;
				while ( *p != '\0' && (unsigned char)(*p) <= 0x20 ) p++;
				if ( cp_flag ) {
					*(q++) = '[';
				}
			}
			else {
				// 알수 없는 tag
				bp = p; p++;
				while ( alphap[(unsigned char)(*p)] ) p++;
				if ( (int)(p-bp) < 50 ) {
					strncpy(errtag, bp, (int)(p-bp));
					errtag[(int)(p-bp)] = '\0';
					printf("test 알수 없는 tag[%s]...\n", errtag);
				}
				else {
					printf("test 알수 없는 tag...\n");
				}
			}
		}
		else {
			if ( cp_flag ) {
				if ( *p == '\n' ) *(q++) = ' ';
				else *(q++) = *p;
			}
			p++;
		}
	}
}

void post_proc(char *obuf)
{
 char *p, *q, *bq;

	p = q = obuf;
	while ( 1 ) {
		while ( *p == ' ' ) p++;
		bq = q;
		while ( 1 ) {
			while ( *p != '\0' && *p != '\n' && *p != ' ' ) *(q++) = *(p++);
			while ( *p == ' ' ) p++;
			if ( *p == '\0' || *p == '\n' ) break;
			*(q++) = ' ';
		}
		if ( *p == '\0' ) {
			if ( bq != q ) *(q++) = '\n';
			break;
		}
		p++;
		if ( bq != q ) *(q++) = '\n';
	}
	*q = '\0';
}

main(int argc, char *argv[])
{
 int l, fsize;
 char *ibuf, *obuf;
 FILE *INF, *OUTF;

	if ( argc != 3 ) {
		printf("%s 입력 출력\n", argv[0]);
		exit(0);
	}

	if ( (INF=fopen(argv[1], "r")) == NULL ) {
		printf("file open error[%s]...\n", argv[1]);
		exit(0);
	}
	fseek(INF, 0l, 2);
	fsize = (int)ftell(INF);
	fseek(INF, 0l, 0);

	ibuf = (char *) malloc(fsize+1);
	obuf = (char *) malloc(fsize+1);
	l = fread(ibuf, 1, fsize, INF);
	ibuf[l] = '\0';

	fclose(INF);

	doctaganal(obuf, obuf+fsize, ibuf);
	post_proc(obuf);

	if ( (OUTF=fopen(argv[2], "w")) == NULL ) {
		printf("file open error[%s]...\n", argv[2]);
		exit(0);
	}
	fwrite(obuf, 1, strlen(obuf), OUTF);
	fclose(OUTF);

	free(ibuf);
	free(obuf);
}

