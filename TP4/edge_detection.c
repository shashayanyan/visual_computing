#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "Util.h"
#include "edge_detection.h"
#define index(i,j,rows,cols) (((i)*(rows))+((j)*(cols)))
int h1[9] = {-3, 0, 3,
            -10, 0, 10,
             -3, 0, 3};
int h2[9] = {-3, -10, -3,
              0,   0,  0,
              3,  10,  3};

int h11[3] = {3,10,3};
int h12[3] = {-1,0,1};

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
    //gray *Ixx=apply_1D_kernel_hor(graymap,rows,cols,h21);
    //gray *Ixy=apply_1D_kernel_ver(graymap,rows,cols,h11);
    //gray * res_h1 = apply_scharr(graymap, rows, cols, h1);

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

gray *apply_1D_kernel_hor(gray *graymap,int rows,int cols,int coefs[])
{
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    for (int i=0;i<rows;i++)
    {
        for(int j=1;i<cols-1;j++)
        {
            tab_i=index(i,j,rows,cols);
            res[tab_i]=graymap[tab_i-1]*coefs[0]+graymap[tab_i]*coefd[1]+graymap[tab_i+1]*coefs[2];
        }

    }
    return res;
}
gray *apply_1D_kernel_ver(gray *graymap,int rows,int cols,int coefs[])
{
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    for (int j=0;j<cols;i++)
    {
        for(int i=1;i<rows-1;i++)
        {
            tab_i1=index(i-1,j,rows,cols);
            tab_i=index(i,j,rows,cols);
            tab_i2=index(i+1,j,rows,cols);

            res[tab_i]=graymap[tab_i1]*coefs[0]+graymap[tab_i]*coefd[1]+graymap[tab_i2]*coefs[2];
        }

    }
    return res;
}

gray *magnitude(gray *Ix,gray *Iy,int rows,int cols)
{
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    for (int i=0;i<rows;i++)
    {
        for(int j=1;i<cols-1;j++)
        {
            tab_i=index(i,j,rows,cols);
            res[tab_i]=(gray) (((Ix[tab_i]**2)+(Iy[tab_i]**2))**0.5);
        }
    }
    return res;
}


gray direction(gray *Ix,gray *Iy,int rows,int cols)
{
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    float thr=M_PI/8;
    for (int i=0;i<rows;i++)
    {
        for(int j=1;i<cols-1;j++)
        {
            
            tab_i=index(i,j,rows,cols);
            float theta=atan2(Ix[tab_i],Iy[tab_i]);
            if(thata<0) theta+M_PI;
            if(theta<(thr)) res[tab_i]=0;
            else if(theta < (3*thr)) res[tab_i]=1;
            else if(theta < (5*thr)) res[tab_i]=2;
            else if(theta < (7*thr)) res[tab_i]=3;
            else res[tab_i]=0;
        }
    }
    return res;
}

gray *hysteresis_thresholding(gray gradiants, int rows, int cols, int t_low, int t_high){
    gray * edges = (gray *) malloc(cols * rows * sizeof(gray));
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            // simple case
            if (gradiants[i*cols + j] >= t_high) edges[i*cols + j] = 0;
            // second case
            else if (gradiants[i*cols + j] > t_low){ 
                // initially to non edge
                edges[i*cols + j] = 255;
                for (k = -1; k <= 1; k++){
                    for (l = -1; l <= 1; l++){
                        if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols){
                            // if an 8-connectivity neighbor is above t_high then its edge
                            if ( gradiants[(i+k)*cols + (j+l)] >= t_high )
                                edges[i*cols + j] = 0;
                                break;
                        }
                    }
                }
                // below t_low case, not edge
            } else {
                edges[i*cols + j] = 255;
            }
        }
    }
    return edges;
}

