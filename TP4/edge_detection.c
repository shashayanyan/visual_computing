#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include "Util.h"
#include "edge_detection.h"
#define index(i,j,rows,cols) (((i)*(cols))+((j)))
#define abs(i) ((i)>0?(i):-(i))
int h1[9] = {-3, 0, 3,
            -10, 0, 10,
             -3, 0, 3};
int h2[9] = {-3, -10, -3,
              0,   0,  0,
              3,  10,  3};

int h11[3] = {3,10,3};
int h12[3] = {-1,0,1};

int main(int argc, char* argv[]){
    if (argc != 5){
        printf("\nUsage: %s file_in file_out_1 file_out_2 file_out_3\n", argv[0]);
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
    int * graymap = (int *) malloc(rows * cols * sizeof(int));

    // reading
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            graymap[i*cols + j] =(int) pm_getrawbyte(ifp);

    // close input 
    fclose(ifp);
    
    // types should be changed, for signed values
    // valuse > maxval should also be considered (maybe use char?)
    int *Ih1y=apply_1D_kernel_ver(graymap,rows,cols,h12);
    int *res_h1=apply_1D_kernel_hor(Ih1y,rows,cols,h11);


    int *Ih2y=apply_1D_kernel_ver(graymap,rows,cols,h11);
    int *res_h2=apply_1D_kernel_hor(Ih2y,rows,cols,h12);


    gray * res =  magnitude(res_h1,res_h2, rows, cols);
    
    gray *directions= direction(res_h1,res_h2, rows, cols);

    gray *res2=non_maximal_elim(res, directions,rows, cols );

    
    int * hp1 = apply_scharr(graymap, rows, cols, h1);
    int * hp2 = apply_scharr(graymap, rows, cols, h2);

    gray *H=magnitude(hp1,hp2,rows,cols);

    int t_low = 50, t_high = 60;
    gray *res3 = hysteresis_thresholding(res2, rows, cols, t_low, t_high);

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

    FILE * ofp3 = fopen(argv[4], "w");
    if (ofp3 == NULL){
        printf("error in opening file %s\n", argv[4]);
        exit(0);
    }

    // magic numbers and dimensions in headers
    fprintf(ofp1, "P2\n%d %d\n%d\n", cols, rows, maxval);
    fprintf(ofp2, "P2\n%d %d\n%d\n", cols, rows, maxval);
    fprintf(ofp3, "P2\n%d %d\n%d\n", cols, rows, maxval);

    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            fprintf(ofp1, "%d ", (res[i * cols + j]));
            fprintf(ofp2, "%d ", (res2[i * cols + j]));
            fprintf(ofp3, "%d ", (res3[i * cols + j]));
        }
    }

    free(graymap); free(res_h2); free(res_h1); free(Ih1y); free(Ih2y);free(res);free(directions);free(res2); free(res3);
    fclose(ofp1); fclose(ofp2); fclose(ofp3);
    return 0;
}


int * apply_scharr(int * graymap, int rows, int cols, int coefs[]){
    int * res = (int *)malloc(rows * cols * sizeof(int));
    int horizontal_bound = 1, vertical_bound = 1, sum;
    
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            sum = 0;
            for (int k = -horizontal_bound; k <= horizontal_bound; k++){
                for (int l = -vertical_bound; l <= vertical_bound; l++){
                    if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols)
                    {
                        sum += graymap[(i+k)*cols + (j+l)] * coefs[(k+horizontal_bound)*3 + (l+vertical_bound)];
                        
                    }
                    
                }
            }
            res[i*cols + j] = sum / 16;
        }
    }
    return res;
}

int *apply_1D_kernel_hor(int *graymap,int rows,int cols,int coefs[])
{
    int * res = (int *)calloc(rows * cols , sizeof(int));
    int sum=coefs[0]+coefs[1]+coefs[2];
    sum=sum>0?sum:1;
    
    int tab_i;
    for (int i=0;i<rows;i++)
    {
        for(int j=1;j<cols-1;j++)
        {
            tab_i=index(i,j,rows,cols);
            res[tab_i]=  ((graymap[tab_i-1]*coefs[0])+(graymap[tab_i]*coefs[1])+(graymap[tab_i+1]*coefs[2]))/sum;
        }

    }
    return res;
}
int *apply_1D_kernel_ver(int *graymap,int rows,int cols,int coefs[])
{
    int * res = (int *)calloc(rows * cols , sizeof(int));
    int tab_i,tab_i1,tab_i2;
    int sum=coefs[0]+coefs[1]+coefs[2];
    sum=sum>0?sum:1;
    for (int j=0;j<cols;j++)
    {
        for(int i=1;i<rows-1;i++)
        {
            tab_i1=index((i-1),j,rows,cols);
            tab_i=index(i,j,rows,cols);
            tab_i2=index((i+1),j,rows,cols);

            res[tab_i]=  ((graymap[tab_i1]*coefs[0])+(graymap[tab_i]*coefs[1])+(graymap[tab_i2]*coefs[2]))/sum;
        }

    }
    return res;
}

gray  *magnitude(int *Ix,int *Iy,int rows,int cols)
{
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    int tab_i;
    gray v;
    
    for (int i=0;i<rows;i++)
    {
        for(int j=0;j<cols;j++)
        {
            tab_i=index(i,j,rows,cols);
            v=(gray) (sqrt(pow(Ix[tab_i],2)+pow(Iy[tab_i],2)));
            res[tab_i]=v<255?v:255;
            

        }
    }
    return res;
}


gray *direction(int *Ix,int *Iy,int rows,int cols)
{
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    float thr=M_PI/8;
    int tab_i;
    for (int i=0;i<rows;i++)
    {
        for(int j=1;j<cols-1;j++)
        {
            
            tab_i=index(i,j,rows,cols);
            float theta=atan2(Ix[tab_i],Iy[tab_i]);
            if(theta<0) theta=theta+M_PI;
            if(theta<(thr)) res[tab_i]=0;
            else if(theta < (3*thr)) res[tab_i]=1;
            else if(theta < (5*thr)) res[tab_i]=2;
            else if(theta < (7*thr)) res[tab_i]=3;
            else res[tab_i]=0;
        }
    }
    return res;
}

gray *non_maximal_elim(gray *graymap, gray *directions,int rows,int cols )
{
    
    gray * res = (gray *)malloc(rows * cols * sizeof(gray));
    int tab_i,tab_i2,tab_i1;
    gray dir;
    gray v;
    for (int i=1;i<rows-1;i++)
    {
        for (int j=1;j<cols-1;j++)
        {
            tab_i=index(i,j,rows,cols);
            v=graymap[tab_i];
            dir=directions[tab_i];
            switch (dir)
            {
            case 0:
                tab_i2=index(i,(j+1),rows,cols);
                tab_i1=index(i,(j-1),rows,cols) ;
                break;
            case 1:
                tab_i2=index((i-1),(j+1),rows,cols)  ;
                tab_i1=index((i+1),(j-1),rows,cols);
                break;
            case 2:
                tab_i2=index((i+1),(j),rows,cols);
                tab_i1=index((i-1),(j),rows,cols) ;
                break;
            case 3:
                tab_i2= index((i-1),(j-1),rows,cols) ;
                tab_i1=index((i+1),(j+1),rows,cols) ;
                break;
            default:
                break;
            }
            res[tab_i]= v>=graymap[tab_i2] && v>=graymap[tab_i1]? v:0;
        }
    }
    return res;
}

gray *hysteresis_thresholding(gray *gradiants, int rows, int cols, int t_low, int t_high){
    gray * edges = (gray *) malloc(cols * rows * sizeof(gray));
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            // simple case
            if (gradiants[i*cols + j] >= t_high) edges[i*cols + j] = 255;
            // second case
            else if (gradiants[i*cols + j] > t_low){ 
                // initially to non edge
                edges[i*cols + j] = 0;
                for (int k = -1; k <= 1; k++){
                    for (int l = -1; l <= 1; l++){
                        if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols){
                            // if an 8-connectivity neighbor is above t_high then its edge
                            if ( gradiants[(i+k)*cols + (j+l)] >= t_high )
                                edges[i*cols + j] = 255;
                        }
                    }
                }
                // below t_low case, not edge
            } else {
                edges[i*cols + j] = 0;
            }
        }
    }
    return edges;
}

void dfs(gray *gradients, gray *edges, int rows, int cols, int x, int y, int t_low, int t_high, bool *visited) {
    // base case out of bounds
    if (x < 0 || y < 0 || x >= rows || y >= cols) return;  
    int index = x * cols + y;
    // 100% non-edge or already visited
    if (visited[index] || gradients[index] < t_low) return;  

    visited[index] = true;

    // 100% edge?
    if (gradients[index] >= t_high) {
        edges[index] = 255;
        return;
    }

    // check neighbors for path to 100% edge
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};  // 4-connectivity neighbors

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        int newIndex = newX * cols + newY;
        if (newX >= 0 && newY >= 0 && newX < rows && newY < cols && !visited[newIndex]) {
            dfs(gradients, edges, rows, cols, newX, newY, t_low, t_high, visited);
            if (edges[newIndex] == 255) {  
                edges[index] = 255;
            }
        }
    }
}

gray *hysteresis_thresholding_rec(gray *gradients, int rows, int cols, int t_low, int t_high) {
    gray *edges = (gray *)malloc(cols * rows * sizeof(gray));
    bool *visited = (bool *)malloc(cols * rows * sizeof(bool));

    for (int i = 0; i < rows * cols; i++) {
        edges[i] = 0;
        visited[i] = false;
    }

    // do dfs from every nonvisited pixel 
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int index = i * cols + j;
            if (gradients[index] >= t_low && !visited[index]) {
                dfs(gradients, edges, rows, cols, i, j, t_low, t_high, visited);
            }
        }
    }

    free(visited);
    return edges;
}