#include <stdio.h>
#include <stdlib.h>
#include "Util.h"
#include "filter_application.h"

int coefs_2_2[9] = {1, 2, 1, 
                    2, 4, 2, 
                    1, 2, 1};
int coefs_5_5[25]={1, 4, 6, 4, 1,
        4, 16, 24, 16, 4,
        6, 24, 36, 24, 6,
        4, 16, 24, 16, 4,
        1, 4, 6, 4, 1};

int main(int argc, char *argv[])
{
    int *coefs=NULL;
    int i,j, ich1, ich2, rows, cols, maxval=255;
    if (argc < 3) 
    {
        printf("\nUsage: %s file_in  file_out smooth_type(optional) nb_times(optional)\n",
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
    int type,times;
    if(argc>3)
        type=atoi(argv[3]);
    else
        type=1;
    
    if(argc>4)
        times=atoi(argv[4]);
    else
        times=1;
    
    switch (type)
    {
    case 1:
        coefs=coefs_2_2;
        break;
    case 2:
        coefs=coefs_5_5;
        break;
    case 3:
        coefs=0;
        break;
    default:
        printf("\nUsage: %s file_in  file_out smooth_type(optional) nb_times(optional)\n",
            argv[0]);
        exit(0);
        break;
    }
    /*  Magic number reading */
    ich1 = getc( ifp );
    if ( ich1 == EOF ) {
        pm_erreur( "EOF / read error / magic number" );
    }

    ich2 = getc( ifp );
    if ( ich2 == EOF ) {
        pm_erreur( "EOF /read error / magic number" );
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

    fprintf(ofp, "P2\n");
    fprintf(ofp, "%d %d \n%d\n", cols, rows, maxval);

    //gray * res = median_filter(graymap, rows, cols, 3, 3);
    gray * res;
    if(coefs)
        res=smooth_n(graymap,rows,cols,3,3,times,coefs);
    else
         res= median_filter(graymap, rows, cols, 3, 3);
    //printf("%d   %d\n", rows, cols);

    
    int * histogram = (int *) malloc((maxval+1) * sizeof(int));
    for (int i = 0; i <= maxval; i++) histogram[i] = 0;
    fill_histogram_array(graymap, rows, cols, histogram);
    //for (int i = 0; i <= maxval; i++) printf("%d : %d\n", i, histogram[i]);

    write_array_to_csv("histogram.csv", histogram, maxval+1);
    int * stretched_hist = stretch_histogram(histogram, maxval);
    write_array_to_csv("histogram_stretched.csv", stretched_hist, maxval+1);
    int * equalized_hist = equalize_histogram(histogram, maxval);
    write_array_to_csv("histogram_equalized.csv", equalized_hist, maxval+1);
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++) 
            fprintf(ofp, "%d ", res[i*cols + j]);
    
    free(graymap);
    if(res!=graymap)
        free(res);
    free(stretched_hist);
    free(equalized_hist);

    fclose(ofp);

    return 0;
}


//in order to free the useless allocated memories, a temporary variable is used to point to the previous 
//smoothed image.
gray * smooth_n(gray * graymap, int rows, int cols, int n, int m,int t,int *coefs)
{
    
    gray *tmp=NULL;
    gray *res=graymap;
    for (int i=0;i<t;i++)
    {
        if (!tmp)
            free(tmp);
        tmp=res;
        res=apply_binomial (res,rows,cols,n,m,coefs);
    }
    
    return res;
}
gray * apply_binomial(gray * graymap, int rows, int cols, int n, int m,int *coefs){
    gray * res = (gray *) malloc(rows * cols * sizeof(gray));
    int horizontal_bound = ((int) (n / 2));
    int vertical_bound = ((int) (m / 2));
    //printf("%d    %d\n", horizontal_bound, vertical_bound);
    for (int i = 0; i < rows; i++){
        for (int j = 0;  j < cols; j++){
            int sum = 0;
            for (int k = -horizontal_bound; k <= horizontal_bound; k++){
                for (int l = -vertical_bound; l <= vertical_bound; l++){
                    // we ignore out of bounds, in other words assume them as 0
                    if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols){
                        sum += graymap[(i+k)*cols + (j+l)] * coefs[(k+horizontal_bound)*m + (l+vertical_bound)];
                    }
                }
            }
            res[i*cols + j] = sum / 16;
        }
    }
    return res;
    
}

gray * median_filter(gray * graymap, int rows, int cols, int n, int m){
    int * elements = (int *) malloc(n * m * sizeof(int));
    gray * res = (gray *) malloc(rows * cols * sizeof(gray));
    int len, med, horizontal_bound = ((int) (n/2)), vertical_bound = ((int) (m/2));
    //printf("%d    %d\n", horizontal_bound, vertical_bound);
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            len = 0;
            for (int k = -horizontal_bound; k <= horizontal_bound; k++){
                for (int l = -vertical_bound; l <= vertical_bound; l++){
                    // ignore out of bounds
                    if (i+k >= 0 && j+l >= 0 && i+k < rows && j+l < cols){
                        unique_sorted_insert(elements, graymap[(i+k)*cols + (j+l)], &len);   
                    }
                }
            }
            med = get_median(elements, len);
            res[i*cols + j] = med;
        }
    }


    free(elements);
    return res;
}


void unique_sorted_insert(int *elements, int number, int *len) {
    int i;

    // array is empty
    if (*len == 0) {
        elements[0] = number; 
        (*len)++;              
        return;
    }

    // number already exists
    for (i = 0; i < *len; i++) {
        if (elements[i] == number) {
            return;
        }
    }

    // correct position
    i = *len - 1;
    while (i >= 0 && elements[i] > number) {
        elements[i + 1] = elements[i];  // shift 
        i--;
    }

    // insert 
    elements[i + 1] = number;

    // update length
    (*len)++;
}


int get_median(int *elements, int len) {
    if (len % 2 == 1) {
        // Odd length, return the middle element
        return elements[len / 2];
    } else {
        int mid1 = elements[len / 2 - 1];
        int mid2 = elements[len / 2];
        return (mid1 + mid2) / 2;
    }
}

void fill_histogram_array(gray * graymap, int rows, int cols, int * histogram){
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            histogram[graymap[i*cols + j]] += 1;
        }
    }
}

void write_array_to_csv(const char *filename, int *array, int length) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return;
    }

    fprintf(file, "Index,Value\n");

    for (int i = 0; i < length; i++) {
        fprintf(file, "%d,%d\n", i, array[i]);
    }

    fclose(file);
}

int * stretch_histogram(int * histogram, int maxval){
    int max = -1, min = 10000;
    for (int i = 0; i <= maxval; i++){
        if (histogram[i]) {
            max = i; // if bigger value exists, its max for now
            if (min == 10000){
                min = i; // only the first non zero is needed for min 
            }
        }
    }

    if (max == -1 || min == 10000){
        printf("something went wrong!\n"); 
        return NULL;
    }

    if (max == min) {
        printf("can't strech currently!\n");
        return NULL;
    }

    int * temp_histogram = (int *)malloc ((maxval+1) * sizeof(int));
    // now get new values based on the formula
    for (int i = 0; i <= maxval; i++) temp_histogram[ (int) (i - min) * maxval / (max - min) ] = (histogram[i] > 0) ? histogram[i] : 0;

    return temp_histogram;
}

int * equalize_histogram(int * histogram, int maxval){
    int i, pixel_count = 0;

    // cumulative distribution funtion
    int * c_d_f = (int *) malloc((maxval+1) * sizeof(int));
    c_d_f[0] = histogram[0];
    for (i = 0; i <= maxval; i++) c_d_f[i] = c_d_f[i-1] + histogram[i];


    int * temp_histogram = (int *) malloc((maxval+1) * sizeof(int));
    for (i = 0; i <= maxval; i++) {
        temp_histogram[i] = 0; // initialize new values to 0
        pixel_count += histogram[i]; // count pixels in the image
    }
    float slope = (pixel_count / maxval);
    for (i = 0; i <= maxval; i++){
        // get new values based on the formulaa
        int i_star = c_d_f[i] / slope;
        temp_histogram[ i_star ] += (histogram[i] > 0) ? histogram[i] : 0;
    }
    
    for (i = 0; i <= maxval; i++) histogram[i] = temp_histogram[i];

    free(c_d_f);

    return temp_histogram;
}
