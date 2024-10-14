#include <stdlib.h>
#include <stdio.h>
#include "Util.h"
#include "edge_detection.h"

int h1[9] = {-3, 0, 3,
            -10, 0, 10,
             -3, 0, 3};
int h2[9] = {-3, -10, -3,
              0,   0,  0,
              3,  10,  3};

int main(int argc, char* argv[]){
    if (argc != 4){
        printf("\nUsage: %s file_in file_out_1 file_out_2\n", argv[0]);
        exit(0);
    }

    FILE *ifp = fopen(argv[1], "r");
    if (ifp == NULL){
        printf("error opening file %s\n", argv[1]);
        exit(1);
    }

    int ich1, ich2, rows, cols, maxval=255;
    ich1 = getc (ifp);
    if (ich1 == EOF) pm_erreur("EOF /read error / magic number");
    ich2 = getc (ifp);
    if (ich2 == EOF) pm_erreur("EOF /read error / magic number");

    // dimensions read
    cols = pm_getint(ifp);
    rows = pm_getint(ifp);
    maxval = pm_getint(ifp);

    // memory allocation
    gray * graymap = (gray *) malloc(rows * cols * sizeof(gray));

    // reading
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            graymap[i*cols + j] = pm_getrawbyte(ifp);

    // close input 
    fclose(ifp);

    // types should be changed, for signed values
    // valuse > maxval should also be considered (maybe use char?)
    gray * res_h1 = apply_scharr(graymap, rows, cols, h1);
    gray * res_h2 = apply_scharr(graymap, rows, cols, h2);



    // opening output files
    FILE * ofp1 = fopen(argv[2], "w");
    if (ofp1 == NULL) {
        printf("error in opening file %s\n", argv[2]);
        exit(0);
    } 
    FILE * ofp2 = fopen(argv[3], "w");
    if (ofp2 == NULL) {
        printf("error in opening file %s\n", argv[3]);
        exit(0);
    } 

    // magic numbers and dimensions in headers
    fprintf(ofp1, "P2\n%d %d\n%d\n", cols, rows, maxval);
    fprintf(ofp2, "P2\n%d %d\n%d\n", cols, rows, maxval);

    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            fprintf(ofp1, "%d ", res_h1[i * cols + j]);
            fprintf(ofp2, "%d ", res_h2[i * cols + j]);
        }
    }

    free(graymap); free(res_h2); free(res_h1);
    fclose(ofp1); fclose(ofp2);
    return 0;
}


gray * apply_scharr(gray * graymap, int rows, int cols, int coefs[]){
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    int horizontal_bound = 1, vertical_bound = 1, sum;
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            sum = 0;
            for (int k = -horizontal_bound; k <= horizontal_bound; k++){
                for (int l = -vertical_bound; l <= vertical_bound; l++){
                    if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols)
                        sum += graymap[(i+k)*cols + (j+l)] * coefs[(k+horizontal_bound)*3 + (l+vertical_bound)];
                }
            }
            res[i*cols + j] = sum / 16;
        }
    }
    return res;
}