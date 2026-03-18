#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ExternalVar.h"

int *GenerateKeys(char *key)
{

	int k[10];
	int p10k[10];
	int p10k1[10];
	int p10k2[10];
	int p10ls[5];
	int p10rs[5];
	int p10ls2[5];
	int p10rs2[5];
	int i;
	int p10[10]={3,5,2,7,4,10,1,9,8,6};
	int p8[8]={6,3,7,4,8,5,10,9};

	for (i = 0; i <= 9; i++)
	{
	k[i] = (int)(key[i] - '0');
	}

	for (i=0;i<10;i++)
	{
	p10k[i] = k[p10[i] - 1];
	}

	//printf("\npermutated key p10\n");

	for(i=0;i<10;i++)
	{
	//printf("%d",p10k[i]);
	}

	for(i=0;i<4;i++)
	{
	p10ls[i] = p10k[i+1];
	}
	p10ls[4]=p10k[0];
	
	
	for(i=0;i<4;i++)
	{
	p10rs[i] = p10k[i+6];
	}
	p10rs[4]=p10k[5];
	
	//printf("\nshifted left is\n");
	for(i=0;i<5;i++)
	{
	//printf("%d",p10ls[i]);
	}
	
	//printf("\nshifted right is\n");
	
	for(i=0;i<5;i++)
	{
	//printf("%d",p10rs[i]);
	}

	for(i=0;i<5;i++)
	{
	p10k1[i]=p10ls[i];
	}
	
	for (i=5;i<10;i++)
	{
	p10k1[i]=p10rs[i-5];
	}
	
	//printf("\nshifted p10 key is now\n");
	
	for(i=0;i<10;i++)
	{
	//printf("%d",p10k1[i]);
	}
	
	for(i=0;i<8;i++)
	{
	subkey1[i]=p10k1[p8[i]-1];
	}
	

	printf("\nk1=");

	for(i=0;i<8;i++)
	{
	printf("%d",subkey1[i]);
	}
	
	int temp3 = p10ls[0];
	int temp4 = p10ls[1];
	int temp5 = p10rs[0];
	int temp6 = p10rs[1];
	
	for(i=0;i<3;i++)
	{
	p10ls2[i]= p10ls[i+2];
	}
	p10ls2[3]=temp3;
	p10ls2[4]=temp4;
	
	for(i=0;i<3;i++)
	{
	p10rs2[i]= p10rs[i+2];
	}
	p10rs2[3]=temp5;
	p10rs2[4]=temp6;

	for(i=0;i<5;i++)
	{
	p10k2[i]=p10ls2[i];
	}
	
	for (i=5;i<10;i++)
	{
	p10k2[i]=p10rs2[i-5];
	}

	//printf("\nkey after second shift is \n");

	for(i=0;i<10;i++)
	{
	//printf("%d",p10k2[i]);
	}

	for(i=0;i<8;i++)
	{
	subkey2[i]=p10k2[p8[i]-1];
	}
	
	printf("\nk2=");

	for(i=0;i<8;i++)
	{
	printf("%d",subkey2[i]);
	}
	printf("\n");
}


