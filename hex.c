#include<stdio.h>
#include<ctype.h>
#include<limits.h>
#define BLOCKLEN 10

char firstline [] = "Offset" "  "
		     "            Bytes             " "  "
		     " Characters" "  \n";

char secondline [] = "------" "  "
		     "------------------------------" "  "
		     "----------" "  \n";

		     
int readblock(FILE *fp,char *block,int *eofpos){
	int c;
	for(int i = 0; i<BLOCKLEN ;i++){
		c = fgetc(fp);
		block[i] = c;
		if(c == EOF){
			*eofpos = i;
			return 0;
		}
	}
	*eofpos = 9;
	return 1;
}

int showblock(int offset,const char *block,int eofpos){
	printf("%6d  ",offset);
	for(int i = 0;i<10;i++){
		if(i <= eofpos)printf("%02x ",(unsigned char)block[i]);
		else printf("   ");
	}
	printf("  ");
	for(int i = 0;i<=eofpos;i++){
		putchar(isprint(block[i])?block[i]:'.');
	}
	putchar('\n');
}

int main(int argc,char **argv){
	if(argc<2){
		fprintf(stderr,"Unknown file name");
		return 0;
	}
	char *name = argv[1];
	

	//to get opt
	int obegin=0,oend=INT_MAX;
	for(int i=0;i<argc;i++){
		if(argv[i][0] == '-'){
			switch(argv[i][1]){
				case 'b':
					if(i+1<argc) 
						sscanf(argv[i+1],"%d",&obegin);
					else goto bad_arg;
					break;
				case 'e':
					if(i+1<argc)
						sscanf(argv[i+1],"%d",&oend);
					else goto bad_arg;
					break;
				case 'h':
				case '?':
				case 'H':
					puts("hex filename [-b beginning of the offset] [-e ending of the offset]");
					return 0;
					break;
				default:
					break;

			}
		}
	}
	
	
	FILE *fp = fopen(name,"rb");
	
	if(fp==NULL) {
		fprintf(stderr,"CANNOT open file");
		return -1;
	}
	puts(firstline);
	puts(secondline);

	char block [BLOCKLEN]; 	
	int eofpos = 9;
	int offset = 0;
	while(readblock(fp,block,&eofpos)){
		if(offset >= obegin && offset < oend) 
		showblock(offset,block,eofpos);
		offset+=10;
	}
	fclose(fp);
	return 0;

bad_arg:
	fprintf(stderr,"argument syntax error");
	return -1;
}
