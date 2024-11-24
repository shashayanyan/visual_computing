#include <stdio.h>
#include <stdlib.h>
#include "Util.h"

typedef struct rgb_point{
    int red;
    int green;
    int blue;
    int cluster; // for points to be assigned to clusters
    int i;
    int j;
} rgb_cluster_point;


int assign_to_cluster(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers);
void get_cluster_centers(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers);
float distance3d(rgb_cluster_point p1, rgb_cluster_point p2);
float distance5d(rgb_cluster_point p1, rgb_cluster_point p2,int rows,int cols);
rgb_cluster_point *initialize_random_centers(int nb_center);
rgb_cluster_point *initialize_random_centers(int nb_center);
rgb_cluster_point *initialize_1_centers(int nb_center,int rows,int cols,int loc);
void print_WCSS(rgb_cluster_point *points,rgb_cluster_point *centers,int nb_points,int K,int rows, int cols);