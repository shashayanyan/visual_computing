#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "imageFormationUtils.h"



int main(int argc, char *argv[])
{
    int i,j;
    if (argc < 3) 
    {
        printf("\nUsage: %s [--pgmtogpm | --separate-colors | --ppmtopgm] file_in  file_out\n",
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
    int u0=10 , v0=10 , alpha=50, betha=50;
    for(i=0;i<N;i++)
    {
        image[i]=image_projection(image[i],1.0);
        uv_p(image+i,alpha,betha,u0,v0);
    }

    gray * graymap=create_graymap(image,N,alpha,betha);
    /* Writing */
  // pgmraw_in is the opposite of pgmraw_out
    int pgmraw_out = 1;

    if (pgmraw_out)
        fprintf(ofp, "P5\n");
    else
        fprintf(ofp, "P2\n");

    fprintf(ofp, "%d %d \n", alpha, betha);
    fprintf(ofp, "%d\n", 255);

    for (i = 0; i < alpha; i++)
        for (j = 0; j < betha; j++)
        if (pgmraw_out)
            fprintf(ofp, "%c", graymap[i * betha + j]);
        else
            fprintf(ofp, "%d ", graymap[i * betha + j]);

    /* Closing output file */
    fclose(ofp);
    return 0;
}