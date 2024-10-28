#include <stdio.h>
#include <stdlib.h>




int * apply_scharr(int * graymap, int rows, int cols, int coefs[]);
int *apply_1D_kernel_hor(int *graymap,int rows,int cols,int coefs[]);
int *apply_1D_kernel_ver(int *graymap,int rows,int cols,int coefs[]);
gray *magnitude(int *Ix,int *Iy,int rows,int cols);
gray *direction(int *Ix,int *Iy,int rows,int cols);
gray *non_maximal_elim(gray *graymap, gray *directions,int rows,int cols );
gray *hysteresis_thresholding(gray *gradiants, int rows, int cols, int t_low, int t_high);