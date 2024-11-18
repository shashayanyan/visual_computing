#include <stdio.h>
#include <stdlib.h>
#include "segmentation.h"
#include "Util.h"
#include <math.h>

int main(int argc, char* argv[]){
    if (argc != 3){
        printf("Error -- Usage: segmentation file_in file_out");
        exit(0);
    }

    FILE *ifp, *ofp;
    int ich1, ich2, rows, cols, maxval;
    int i, j;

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
    ich2 = getc( ifp );
    if ( ich2 == EOF ) {
        pm_erreur( "EOF /read error / magic number" );
    }

    /* Reading image dimensions */
    cols = pm_getint( ifp );
    rows = pm_getint( ifp );
    maxval = pm_getint( ifp );


    rgb_cluster_point* points = (rgb_cluster_point *)malloc(cols * rows * sizeof(rgb_cluster_point)); 

    for (i = 0; i < rows; i++){
        for (j = 0; j < cols; j++){
            points[i * cols + j].red = pm_getrawbyte(ifp);
            points[i * cols + j].green = pm_getrawbyte(ifp);
            points[i * cols + j].blue = pm_getrawbyte(ifp);
        }
    }
    fclose(ifp);



    return 0;
}




float distance3d(rgb_cluster_point p1, rgb_cluster_point p2){
    return sqrt( pow(p1.red - p2.red, 2) + pow(p1.green - p2.green, 2) + pow(p1.blue - p2.blue, 2) );
}

void assign_to_cluster(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers){
    // points is all points, 
    // K is the number of clusters we want
    // centers contains the current K cluster centers
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            int cluster = 0, index = i * cols + j;
            float dist = distance3d(points[index], centers[0]);
            for (int k = 1; k < K; k++) {
                float new_dist = distance3d(points[index], centers[k]);
                if (new_dist < dist){
                    cluster = k;
                    dist = new_dist;
                }
            }
            // once done, we assign the correct cluster for the point and move to the next one
            points[index].cluster = cluster;
        }
    }
}

void get_cluster_centers(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers){
    // points is all points, 
    // K is the number of clusters we want
    // centers contains the current K cluster centers
    int* counts = (int *)malloc(K * sizeof(int)); // to count the number of points in each cluster
    for (int k = 0; k < K; k++){
        // let's clear the centers first
        centers[k].red = centers[k].green = centers[k].blue = 0;
        counts[k] = 0;
    }

    // now we go through all the points update the rgb values for each cluster center 
    // while updating the counts, to compute the means in the end
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            int index = i * cols + j;
            int cluster = points[index].cluster;
            counts[cluster]++; // update count
            centers[cluster].red += points[index].red; // update red val
            centers[cluster].green += points[index].green; // update green val
            centers[cluster].blue += points[index].blue; // update blue val
        }
    }

    // now we go through the centers again to take the means and finalize those values
    for (int k = 0; k < K; k++){
        centers[k].red = centers[k].red / counts[k];
        centers[k].green = centers[k].green / counts[k];
        centers[k].blue = centers[k].blue / counts[k];
    }

    // and the update is done, we free counts
    free(counts);
}