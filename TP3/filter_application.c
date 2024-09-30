#include <stdio.h>
#include <stdlib.h>
#include "Util.h"
#include "filter_application"

int main(int argc, char *argv[])
{
    int i, ich1, rows, cols, maxval=255;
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
    


}