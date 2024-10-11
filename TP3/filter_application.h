#include <stdio.h>
#include <stdlib.h>

// function to apply the binomial smoothing formula to all points available in graymap
// and create a new graymap as a result of this smooothing
gray * apply_binomial_2_2(gray * graymap, int rows, int cols, int n, int m);
gray * median_filter(gray * graymap, int rows, int cols, int n, int m);
void unique_sorted_insert(int *elements, int number, int *len);
int get_median(int *elements, int len);
void fill_histogram_array(gray * graymap, int rows, int cols, int * histogram);
void write_array_to_csv(const char *filename, int *array, int length);
int * stretch_histogram(int * histogram, int maxval);
int * equalize_histogram(int * histogram, int maxval);
void apply_histogram_to_graymap(gray * graymap, int rows, int cols, int * histogram);