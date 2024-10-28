#include <stdio.h>
#include <stdlib.h>




gray * apply_scharr(gray * graymap, int rows, int cols, int coefs[]);
gray *apply_1D_kernel_hor(gray *graymap,int rows,int cols,int coefs[]);
gray *apply_1D_kernel_ver(gray *graymap,int rows,int cols,int coefs[]);
gray *magnitude(gray *Ix,gray *Iy,int rows,int cols);
gray direction(gray *Ix,gray *Iy,int rows,int cols);
gray *hysteresis_thresholding(gray *gradiants, int rows, int cols, int t_low, int t_high);
