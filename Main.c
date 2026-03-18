#include "ExternalVar.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
	

	struct stat file_status;
	extern int generatekeys(),encrypt(),decrypt();
	int ch[8];
	int subkey1[8];
	int subkey2[8];
	int plain[8];
	int plain1[8];
	int plain2[8];
	int iv[8];
	int keey[10];
	char *Mode;
	char *b;
	char key[10];
	char initvec[8];
	int cipher[8];
	int cipher2[8];	
	int i,m,n;
	FILE *pFile,*out;


main(int argc, char **argv[])  
{
	
	if (argc < 11)
	{
	printf("ERROR Incorrect number of arguments 11 required: \nEnter arguments in the following format \n./mycipher -m mode -k initial key -i initial vector -p plaintextfile -c ciphertextfile\n\n");	
	}

	else
	{
	
	if(strcmp(argv[1],"-m")){printf("\nargument 1 must be -m\n");return 0;}
	if(strcmp(argv[3],"-k")){printf("argument 3 must be -k\n");return 0;}
	if(strcmp(argv[5],"-i")){printf("argument 5 must be -i\n");return 0;}
	if(strcmp(argv[7],"-p")){printf("argument 7 must be -p\n");return 0;}
	if(strcmp(argv[9],"-c")){printf("argument 9 must be -c\n");return 0;}

	//printf("\n IV is \n");
	sscanf(argv[6],"%s",&initvec);

	for (i = 0; i < 8; i++)
	{
	iv[i] = (int)(initvec[i] - '0');//printf("%d",iv[i]);
	}

	sscanf(argv[4],"%s",&key);
	//printf("\nkey is \n%s",key);

	
	if(!strcmp(argv[2],"encrypt"))
	{
	GenerateKeys(key);
	
	b = (char *) malloc(file_status.st_size);
	pFile = fopen(argv[8], "r");
	out = fopen(argv[10],"w");
	
	if(!pFile)
	{printf("could not open plaintext file %s\n",pFile);}
	
	if(!out)
	{printf("could not open ciphertext file %s\n",out);}
	
	int j;
	stat(argv[8], &file_status);
	fread(b, file_status.st_size, 1, pFile); 
	
	for (i = 0; i < file_status.st_size; ++i)
	{ 
		for (j = 7; j >= 0; --j)
		{ 
		plain1[j] = (b[i] >> j) & 1; //printf("%x", plain1[j]); 
		}
	
	
	if (i>=1)
	{
		for(i=0;i<8;i++)
		{
		iv[i]=plain[i];
		}
	}
	
	int ch[8]; int x; long int hex; int m;
	encrypt(plain1,iv,subkey1,subkey2);
	
	for(j=0;j<=7;j++)
	{
	ch[j]=cipher[j]; m = 10*m+ch[j];	
	}
	while(m!=0)
	{
		hex += ((m%10)*x);
		x *=2;
		m /= 10;
	}

	fprintf(out,"%c",hex);
	x=1;
	m=0;
	hex=0;
//	fwrite(cipher,1,1,out);
	
	}
	
	fclose(pFile);
	fclose(out);
	free(b);
//	printf("\nciphertext saved to file\n");
	return 0;
	}


	if(!strcmp(argv[2],"decrypt"))
	{
	GenerateKeys(key);
	
	b = (char *) malloc(file_status.st_size);
	pFile = fopen(argv[10], "r");
	out = fopen(argv[8],"w");
	
	if(!pFile)
	{printf("could not open ciphertext file %s\n",pFile);}
	
	if(!out)
	{printf("could not open plaintext file %s\n",out);}
	
	int j;
	int k = file_status.st_size -1 ;
	stat(argv[10], &file_status);
	fread(b, file_status.st_size, 1, pFile); 
	
	for (i = 0; i < file_status.st_size; ++i)
	{ 
		for (j = 7; j >= 0; --j)
		{ 
		plain1[j] = (b[i] >> j) & 1; //printf("%x", plain1[j]); 
		}
	
		if (i>0)
		{
			for(i=0;i<8;i++)
			{
			iv[i]=plain1[i];
			}
		}
	
	int ch[8]; int x; long int hex; int m;
	decrypt(plain1,iv,subkey1,subkey2);
	

		for(j=0;j<=7;j++)
		{
		ch[j]=cipher[j]; m = 10*m+ch[j];	
		}

		while(m!=0)
		{
		hex += ((m%10)*x);
		x *=2;
		m /= 10;
		}

	fprintf(out,"%c",hex);
	x=1;
	m=0;
	hex=0;
	
	}
	
	fclose(pFile);
	fclose(out);
	free(b);
	//printf("\nciphertext saved to file\n");
	return 0;
	}

	

	}
}







