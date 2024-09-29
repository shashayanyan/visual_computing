#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "imageFormationUtils.h"



int main(int argc, char *argv[])
{
    int i;
    if (argc < 3) 
    {
        printf("\nUsage: %s file_in  file_out\n",
            argv[0]);
        exit(0);
    }
    FILE * ofp;
    if ((ofp=fopen(argv[2],"w"))==NULL)
    {
        printf("error in opening file %s\n", argv[2]);
        exit(1);
    }

    struct point3d *image;
    int N=0;
    image=readOff(argv[1],&N);
    int u0=250 , v0=250 , alpha=500,betha=500;
    float a=0.01, b=0.01;

    float TransMatrix[16];
    computeTrans(0., 0., -1.5, 0., 0., 0., TransMatrix);
    int occulsion=1;
    float Threshold=253;

        

    centerThePCL(image,N);
    for(i=0;i<N;i++)
    {
        rotate(image+i, TransMatrix);
        image[i]=image_projection(image[i],0.5);
        uv_p(image+i,a,b,u0,v0);
        
    }
    
    projectToImage(image, N, alpha, betha, ofp,occulsion,Threshold);    
    fclose(ofp);/* Closing output file */
    return 0;
}