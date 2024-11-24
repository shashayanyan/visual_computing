#include <stdio.h>
#include <stdlib.h>
#include "segmentation.h"
#include "Util.h"
#include <math.h>
#include <time.h>


#define NB_CLUSTER_CENTERS 5
#define NB_k_MEANS_ITERATION 10

int main(int argc, char* argv[]){
    if (argc != 5){
        printf("Error -- Usage: segmentation file_in file_out initialization location\n");
        exit(0);
    }

    FILE *ifp, *ofp;
    int ich1, ich2, rows, cols, maxval;
    int i, j;
    int init=atoi(argv[3]);
    int loc=atoi(argv[4]);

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


    rgb_cluster_point *points = (rgb_cluster_point *)malloc(cols * rows * sizeof(rgb_cluster_point)); 

    for (i = 0; i < rows; i++){
        for (j = 0; j < cols; j++){
            points[i * cols + j].red = pm_getrawbyte(ifp);
            points[i * cols + j].green = pm_getrawbyte(ifp);
            points[i * cols + j].blue = pm_getrawbyte(ifp);
            if(loc)
            {
                points[i * cols + j].i=i;
                points[i * cols + j].j=j;
            }
            else
            {
                points[i * cols + j].i=0;
                points[i * cols + j].j=0;
            }
            
        }
    }
    fclose(ifp);

    // now lets define some Cluster centers to begin with
    int K = NB_CLUSTER_CENTERS;
    rgb_cluster_point *centers; 
    if(init==1)
        centers=initialize_1_centers(K,rows,cols,loc);
    else if(init == 2)
        centers=initialize_random_centers(K);
    else
        centers=initialize_1_centers(K,rows,cols,loc);
    clock_t start,end;
    start=clock();
    // now let's do some iterations
    //for (int i = 0; i < NB_k_MEANS_ITERATION; i++){
      //  assign_to_cluster(points, rows, cols, K, centers);
        //get_cluster_centers(points, rows, cols, K, centers);
    //}
    
    while (assign_to_cluster(points, rows, cols, K, centers))
        get_cluster_centers(points, rows, cols, K, centers);
    end=clock();
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", cpu_time_used);
    print_WCSS(points,centers,rows*cols,K,rows,cols);
    ofp = fopen(argv[2], "w");
    if (ofp == NULL){
        printf("error in opening file %s\n", argv[2]);
        exit(0);
    }

    // magic numbers and dimensions
    fprintf(ofp, "P3\n%d %d\n%d\n", cols, rows, maxval);
    int cluster_index,C_i,C_j,center;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++){
            cluster_index = points[i * cols + j].cluster;
            /*center=0;
            for (int c=0;c<K;c++)
            {
                
                C_i=i-centers[c].i;
                C_j=j-centers[c].j;
                if(-15<C_i && C_i<15 && -15<C_j && C_j<15)
                {
                    center=1;
                    fprintf(ofp, "%d ", 255);
                    fprintf(ofp, "%d ",255);
                    fprintf(ofp, "%d ", 255);
                    break;
                }
            }
            if(center) continue;*/
            fprintf(ofp, "%d ", (int)centers[cluster_index].red);
            fprintf(ofp, "%d ",(int) centers[cluster_index].green);
            fprintf(ofp, "%d ", (int)centers[cluster_index].blue);
        }
    }

    free(points);
    fclose(ofp);


    return 0;
}




float distance3d(rgb_cluster_point p1, rgb_cluster_point p2){
    return sqrt( pow(p1.red - p2.red, 2) + pow(p1.green - p2.green, 2) + pow(p1.blue - p2.blue, 2) );
}
float distance5d(rgb_cluster_point p1, rgb_cluster_point p2,int rows,int cols)
{
    
    //float x=sqrt(  pow( (p1.red - p2.red), 2) + pow((p1.green - p2.green), 2) + pow((p1.blue - p2.blue), 2) );
    //float y=sqrt(pow((p1.i-p2.i),2)+ pow((p1.j-p2.j),2));
    //printf("%f %f\n",x,y);
    //return sqrt(0.9*x*x + 0.1*y*y);
    float x=sqrt(  pow( (p1.red - p2.red), 2) + pow((p1.green - p2.green), 2) + pow((p1.blue - p2.blue), 2) + pow((p1.i-p2.i)*255./rows,2)+ pow((p1.j-p2.j)*255./cols,2) );
    return x;
}
int assign_to_cluster(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers){
    // points is all points, 
    // K is the number of clusters we want
    // centers contains the current K cluster centers
    int change=0;
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            int cluster = 0, index = i * cols + j;
            float dist = distance3d(points[index], centers[0]);
            for (int k = 1; k < K; k++) {
                float new_dist = distance5d(points[index], centers[k],rows,cols );
                if (new_dist < dist)
                {
                    cluster = k;
                    dist = new_dist;
                }
            }
            // once done, we assign the correct cluster for the point and move to the next one
            if(points[index].cluster!=cluster) change=1;
            points[index].cluster = cluster;
        }
    }
    
    return change;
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
            centers[cluster].i+=points[index].i;
            centers[cluster].j+=points[index].j; 
        }
    }
    // now we go through the centers again to take the means and finalize those values

    for (int k = 0; k < K; k++){
        if(!counts[k]) counts[k]=1;
        centers[k].red = centers[k].red / counts[k];
        centers[k].green = centers[k].green / counts[k];
        centers[k].blue = centers[k].blue / counts[k];
        centers[k].i/=counts[k];
        centers[k].j/=counts[k];
    }

    // and the update is done, we free counts
    free(counts);
}
rgb_cluster_point *initialize_random_centers(int nb_center)
{
    srand(time(0));
    rgb_cluster_point *res=(rgb_cluster_point *)malloc(sizeof(rgb_cluster_point) * nb_center);
    for (int i=0;i<nb_center;i++)
    {
        res[i].red=(int) ((((double)rand())/RAND_MAX)*255);
        res[i].green=(int) ((((double)rand())/RAND_MAX)*255);
        res[i].blue=(int) ((((double)rand())/RAND_MAX)*255);
        res[i].cluster=i;
        res[i].i=res[i].j=0;
    }
    return res;
}

rgb_cluster_point *initialize_1_centers(int nb_center,int rows,int cols,int loc)
{
    srand(time(0));
    rgb_cluster_point *centers=(rgb_cluster_point *)malloc(sizeof(rgb_cluster_point) * nb_center);
    
    for (int i=0;i<nb_center;i++)
    {
        centers[i].red = ((i%3)==0)*255; 
        centers[i].green = ((i%3)==1)*255;; 
        centers[i].blue = ((i%3)==2)*255;; 
        centers[i].cluster = i;
        if(loc)
        {    
            centers[i].i=rows/2;
            centers[i].j=cols/2;
        }
        else
        {    
            centers[i].i=0;
            centers[i].j=0;
        }
    }
    return centers;
}
void print_WCSS(rgb_cluster_point *points,rgb_cluster_point *centers,int nb_points,int K,int rows, int cols)
{
    float res;
    int i;
    for(i=0;i<nb_points;i++)
        res+=distance5d(points[i],centers[points[i].cluster],rows,cols);
    for(i=0;i<K;i++) printf("Location of clustrer %d : (%d %d);  Color : (%d %d %d)\n",i,centers[i].i,centers[i].j,centers[i].red,centers[i].green,centers[i].blue);
    printf("WCSS for %d cluster : %f\n",K,res/nb_points);
}