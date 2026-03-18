#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ExternalVar.h"

int *encrypt(int *plain1,int *iv, int *subkey1, int *subkey2)
{


char *by1="00";
char *by2="01";
char *by3="10";
char *by4="11";

int left[4];
int left1[2];
int right[4];
int right1[2];
int col[2];
int col1[2];
int b1[2];
int b2[2];
int b3[2];
int b4[2];
int epr2xork2[8];
int lbcolumn[2];
int rbcolumn[2];
int lbrow[2];
int rbrow[2];
int row,row1;
int column,column1;
int lbit,rbit;
int lxorf[4];
int sbox[4];
int newleft[4];
int newright[4];
int epr2[8];
int ipxorpiv[8];
int xorplainiv[8];	
int r[4];
int l[4];	
int epr[8];
int eprk[8];
int f[4];
int c,d,i,j,k,h;int n=8;
int IP[8]={2,6,3,1,4,8,5,7};
int EPR[8]={4,1,2,3,2,3,4,1};
int INVIP[8]={4,1,3,5,7,2,8,6};
int p4[4]={2,4,3,1};
int S0[4][4]={1,0,3,2,3,2,1,0,0,2,1,3,3,1,3,2};
int S1[4][4]={0,1,2,3,2,0,1,3,3,0,1,0,2,1,0,3};

	printf("PLAINTEXT=");
	
	 for (c = n - 1, d = 0; c >= 0; c--, d++)
      	{plain2[d] = plain1[c];	printf("%d",plain2[d]);}
					//printf("\n plain XOR iv is \n");
	for (i=0;i<8;i++)
	{xorplainiv[i]=plain2[i]^iv[i];}	//printf("%d",xorplainiv[i]);	
						//printf("\n IP of pxoriv\n");
	for (i=0;i<8;i++)
	{ipxorpiv[i]=xorplainiv[IP[i]-1];}	//printf("%d",ipxorpiv[i]);
						//printf("\n right side is \n");
	for (i=0;i<4;i++)
	{r[i]=ipxorpiv[i+4];}			//printf("%d",r[i]);
						//printf("\n left side is \n");
	for (i=0;i<4;i++)
	{l[i]=ipxorpiv[i];}			//printf("%d",l[i]);
						//printf("\nE/P[R] IS\n");
	for (i=0;i<8;i++)
	{epr[i]=r[EPR[i]-1];}			//printf("%d",epr[i]);
					//printf("\nE/P[R] XOR K1 is\n");
	for (i=0;i<8;i++)
	{eprk[i]=epr[i]^subkey1[i];}	//if(i<8){printf("%d",eprk[i]);}
					//printf("\n left 4 bits for sbox0\n");
	for(i=0;i<4;i++)
	{left[i]=eprk[i];}		//printf("%d",left[i]);
					//printf("\n right 4 bits for sbox0\n");
	for(i=0;i<4;i++)
	{right[i]=eprk[i+4];} 		//printf("%d",right[i]);	
					//printf("\n b1 \n");
 	for (i = 0; i < 2; i++)
	{b1[i] = (int)(by1[i] - '0');}	//printf("%d",b1[i]);
					//printf("\n b2 \n");
	for (i = 0; i < 2; i++)
	{b2[i] = (int)(by2[i] - '0');}	//printf("%d",b2[i]);
					//printf("\n b3 \n");
	for (i = 0; i < 2; i++)
	{b3[i] = (int)(by3[i] - '0');}	//printf("%d",b3[i]);
					//printf("\n b4 \n");
	for (i = 0; i < 2; i++)
	{b4[i] = (int)(by4[i] - '0');}	//printf("%d",b4[i]);
	
	left1[0]=left[0]; left1[1]=left[3];

	if(left1[0] == 1 && left1[1] == 1)	{row=3;}
	if(left1[0] == 1 && left1[1] == 0)	{row=2;}
	if(left1[0] == 0 && left1[1] == 1)	{row=1;}
	if(left1[0] == 0 && left1[1] == 0)	{row=0;}	

	int left2[1];
	left2[0]=left[1];left2[1]=left[2];
	
	if(left2[0] == 0 && left2[1] == 0)	{column=0;}
	if(left2[0] == 0 && left2[1] == 1)	{column=1;}
	if(left2[0] == 1 && left2[1] == 0)	{column=2;}
	if(left2[0] == 1 && left2[1] == 1)	{column=3;}
	
	lbit = S0[row][column];
	//printf("\nlbit is\n%d\n",lbit);

	right1[0] = right[0];
	right1[1] = right[3];

	if(right1[0] == 1 && right1[1] == 1)	{row1=3;}
	if(right1[0] == 1 && right1[1] == 0)	{row1=2;}
	if(right1[0] == 0 && right1[1] == 1)	{row1=1;}
	if(right1[0] == 0 && right1[1] == 0)	{row1=0;}

	int right2[1];
	right2[0]=right[1];right2[1]=right[2];
 
	if(right2[0] == 1 && right2[1] == 1)	{column1=3;}
	if(right2[0] == 1 && right2[1] == 0)	{column1=2;}
	if(right2[0] == 0 && right2[1] == 1)	{column1=1;}
	if(right2[0] == 0 && right2[1] == 0)	{column1=0;}

	rbit = S1[row1][column1];
	//printf("rbit is %d\n",rbit);

	if(lbit == 0)	{sbox[0]=0;sbox[1]=0;}
	if(lbit == 1)	{sbox[0]=0;sbox[1]=1;}
	if(lbit == 2)	{sbox[0]=1;sbox[1]=0;}
	if(lbit == 3)	{sbox[0]=1;sbox[1]=1;}
	if(rbit == 0)	{sbox[2]=0;sbox[3]=0;}
	if(rbit == 1)	{sbox[2]=0;sbox[3]=1;}
	if(rbit == 2)	{sbox[2]=1;sbox[3]=0;}
	if(rbit == 3)	{sbox[2]=1;sbox[3]=1;}

	//printf("sbox output is \n %d%d%d%d",sbox[0],sbox[1],sbox[2],sbox[3]);
	//printf("\n");

	f[0]=sbox[1];
	f[1]=sbox[3];
	f[2]=sbox[2];
	f[3]=sbox[0];

	//printf("f is \n %d%d%d%d",f[0],f[1],f[2],f[3]);
	//printf("\nlxorf is \n");

	for(i=0;i<4;i++)	
	{lxorf[i]=f[i]^ipxorpiv[i];}	//printf("%d",lxorf[i]);}	
					//printf("\n new right is \n");
	for(i=0;i<4;i++)
	{newright[i]=lxorf[i];}		//printf("%d",newright[i]);}
					//printf("\n new left is \n");
	for(i=0;i<4;i++)
	{r[i]=ipxorpiv[i+4];}		//printf("%d",r[i]);}
					//printf("\n e/p[r2] is  \n");
	for(i=0;i<8;i++)
	{epr2[i]=newright[EPR[i]-1];}	//printf("%d",epr2[i]);}
					//printf("\n epr2 xor k2 is  \n");
	for(i=0;i<8;i++)
	{epr2xork2[i]=epr2[i]^subkey2[i];}	//printf("%d",epr2xork2[i]);}

	lbrow[0]=epr2xork2[0];
	lbrow[1]=epr2xork2[3];
	rbrow[0]=epr2xork2[4];
	rbrow[1]=epr2xork2[7];
	lbcolumn[0]=epr2xork2[1];
	lbcolumn[1]=epr2xork2[2];
	rbcolumn[0]=epr2xork2[5];
	rbcolumn[1]=epr2xork2[6];

//printf("\nleft bit row\n");

//	for(i=0;i<2;i++)	{printf("%d",lbrow[i]);}

//	printf("\nleft bit column\n");

//	for(i=0;i<2;i++)	{printf("%d",lbcolumn[i]);}

//	printf("\nright bit row\n");

//	for(i=0;i<2;i++)	{printf("%d",rbrow[i]);}

//	printf("\nright bit column\n");

//	for(i=0;i<2;i++)	{printf("%d",rbcolumn[i]);}

int row3,row4,column3,column4;

	if(lbrow[0] == 0 && lbrow[1] == 0)	{row3=0;}
	if(lbrow[0] == 0 && lbrow[1] == 1)	{row3=1;}
	if(lbrow[0] == 1 && lbrow[1] == 0)	{row3=2;}
	if(lbrow[0] == 1 && lbrow[1] == 1)	{row3=3;}

	if(lbcolumn[0] == 0 && lbcolumn[1] == 0)	{column3=0;}
	if(lbcolumn[0] == 0 && lbcolumn[1] == 1)	{column3=1;}
	if(lbcolumn[0] == 1 && lbcolumn[1] == 0)	{column3=2;}
	if(lbcolumn[0] == 1 && lbcolumn[1] == 1)	{column3=3;}

	if(rbrow[0] == 0 && rbrow[1] == 0)	{row4=0;}
	if(rbrow[0] == 0 && rbrow[1] == 1)	{row4=1;}
	if(rbrow[0] == 1 && rbrow[1] == 0)	{row4=2;}
	if(rbrow[0] == 1 && rbrow[1] == 1)	{row4=3;}

	if(rbcolumn[0] == 0 && rbcolumn[1] == 0)	{column4=0;}
	if(rbcolumn[0] == 0 && rbcolumn[1] == 1)	{column4=1;}
	if(rbcolumn[0] == 1 && rbcolumn[1] == 0)	{column4=2;}
	if(rbcolumn[0] == 1 && rbcolumn[1] == 1)	{column4=3;}

//	printf("\nleft bit row %d\n left bit column %d\n",row3,column3);
//	printf("\nright bit row %d\n right bit column %d\n",row4,column4);

	int lsbox2,rsbox2;
	int lb[2],rb[2];

	lsbox2=S0[row3][column3];
	rsbox2=S1[row4][column4];

//	printf("\nleft bits sbox value is %d\n",lsbox2);
//	printf("\nright bits sbox value is %d\n",rsbox2);

	if(lsbox2==0)	{lb[0]=0;lb[1]=0;}
	if(lsbox2==1)	{lb[0]=0;lb[1]=1;}
	if(lsbox2==2)	{lb[0]=1;lb[1]=0;}
	if(lsbox2==3)	{lb[0]=1;lb[1]=1;}
	if(rsbox2==0)	{rb[0]=0;rb[1]=0;}
	if(rsbox2==1)	{rb[0]=0;rb[1]=1;}
	if(rsbox2==2)	{rb[0]=1;rb[1]=0;}
	if(rsbox2==3)	{rb[0]=1;rb[1]=1;}

	int sboxout2[4];
	
	for(i=0;i<2;i++)	{sboxout2[i]=lb[i];}
	for(i=2;i<4;i++) 	{sboxout2[i]=rb[i-2];}
	
//	printf("\nsbox output is \n");
//	for(i=0;i<4;i++)	{printf("%d",sboxout2[i]);}
//	printf("\nf2 is \n");
	
	int f2[4];

	for(i=0;i<4;i++)	
	{f2[i]=sboxout2[p4[i]-1];}

//	for(i=0;i<4;i++)	{printf("%d",f2[i]);}
//	printf("\nleft xor f2 is  \n");

	int leftfinal[4];
	
	for(i=0;i<4;i++)
	{
	leftfinal[i]=f2[i]^r[i];
//	printf("%d",leftfinal[i]);
	}

	int final[8];
//	printf("\nfinal before inverse permutation\n");

	for(i=0;i<4;i++)	{final[i]=leftfinal[i];}
	for(i=4;i<8;i++)	{final[i]=newright[i - 4];}
//	for(i=0;i<8;i++)	{printf("%d",final[i]);}

	
	printf("\nCIPHERTEXT=");

	for(i=0;i<8;i++)
	{
	cipher[i]=final[INVIP[i]-1];
	printf("%d",cipher[i]);
	}
	printf("\n");
}
	
	

