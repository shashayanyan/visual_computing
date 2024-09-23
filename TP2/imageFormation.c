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
    int u0=250 , v0=250 , rows=500,cols=500;
    float alphaU=0.001, alphaV=0.001 , f=0.2;
    
    for(i=0;i<N;i++)
    {
        image[i]=image_projection(image[i],f);
        uv_p(image+i,alphaU,alphaV,u0,v0);
    }
    
    gray * graymap=create_graymap(image,N,rows,cols);
    
    /* Writing */
  // pgmraw_in is the opposite of pgmraw_out
    int pgmraw_out = 1;

    if (pgmraw_out)
        fprintf(ofp, "P6\n");
    else
        fprintf(ofp, "P3\n");

    fprintf(ofp, "%d %d \n", rows, cols);
    fprintf(ofp, "%d\n", 255);

    for (i = 0; i < rows; i=i+3)
        for (j = 0; j < cols; j=j+3)
        if (pgmraw_out)
        {
            fprintf(ofp, "%c", graymap[i * rows + j]);
            fprintf(ofp, "%c", graymap[i * rows + j+1]);
            fprintf(ofp, "%c", graymap[i * rows + j+2]);
        }
        else
        {
            fprintf(ofp, "%d ", graymap[i * rows + j]);
            fprintf(ofp, "%d ", graymap[i * rows + j+1]);
            fprintf(ofp, "%d ", graymap[i * rows + j+2]);
        }

    /* Closing output file */
    fclose(ofp);
    return 0;
}