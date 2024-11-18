#include <stdio.h>
#include <stdlib.h>
#include "Util.h"

typedef struct rgb_point{
    int red;
    int green;
    int blue;
    int cluster; // for points to be assigned to clusters
} rgb_cluster_point;


void assign_to_cluster(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers);
void get_cluster_centers(rgb_cluster_point* points, int rows, int cols, int K, rgb_cluster_point* centers);
float distance3d(rgb_cluster_point p1, rgb_cluster_point p2);
