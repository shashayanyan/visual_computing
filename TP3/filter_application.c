#include <stdio.h>
#include <stdlib.h>
#include "Util.h"
#include "filter_application.h"

int coefs_2_2[9] = {1, 2, 1, 2, 4, 2, 1, 2, 1};


int main(int argc, char *argv[])
{
    int i,j, ich1, rows, cols, maxval=255;
    if (argc < 3) 
    {
        printf("\nUsage: %s file_in  file_out\n",
            argv[0]);
        exit(0);
    }
    FILE * ofp, *ifp;
    /* Opening input file */
    ifp = fopen(argv[1],"r");
    if (ifp == NULL) {
      printf("error in opening file %s\n", argv[1]);
      exit(1);
    }

    /*  Magic number reading */
    ich1 = getc( ifp );
    if ( ich1 == EOF ) {
        pm_erreur( "EOF / read error / magic number" );
    }

    /* Reading image dimensions */
    cols = pm_getint( ifp );
    rows = pm_getint( ifp );
    maxval = pm_getint( ifp );

    /* alloc greymap */
    gray * graymap = (gray *) malloc(cols * rows * sizeof(gray));

    /* reading the file */
    for (i=0; i<rows; i++) {
        for (int j = 0; j < cols; j++) {
            graymap[i*cols + j] = pm_getrawbyte(ifp);
        }
    }

    /* close input file */
    fclose(ifp);

    /* Opening output file */
    if ((ofp=fopen(argv[2],"w"))==NULL)
    {
        printf("error in opening file %s\n", argv[2]);
        exit(1);
    }

    fprintf(ofp, "P5\n");
    fprintf(ofp, "%d %d \n%d\n", cols, rows, maxval);

    gray * res = apply_binomial_2_2(graymap, rows, cols, 3, 3);

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            fprintf(ofp, "%d ", res[i*cols + j]);
    
    free(graymap);
    free(res);

    fclose(ofp);

    return 0;
}

// maybe change the type to void and have the result pointer as an input
// it can help with the n-times application part later on
gray * apply_binomial_2_2(gray * graymap, int rows, int cols, int n, int m){
    gray * res = (gray *) malloc(rows * cols * sizeof(gray));
    for (int i = 0; i < rows; i++){
        for (int j = 0;  j < cols; j++){
            int horizontal_bound = ((int) (n / 2));
            int vertical_bound = ((int) (m / 2));
            int sum = 0;
            for (int k = -horizontal_bound; k <= horizontal_bound; k++){
                for (int l = -vertical_bound; l <= vertical_bound; l++){
                    // we ignore out of bounds, in other words assume them as 0
                    if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols){
                        sum += graymap[(i+k)*cols + (j+l)] * coefs_2_2[(k+horizontal_bound)*3 + (j+vertical_bound)];
                    }
                }
            }
            res[i*cols + j] = sum / 16;
        }
    }
    return res;
    
}