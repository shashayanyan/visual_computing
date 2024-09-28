/* Naive off reader for point cloud from .off file */
/* Only works for TP5 */
/* Point cloud is stored in points */
/* The size of points is N */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "imageFormationUtils.h"


struct point3d *readOff(char *fileName, int *N){
	struct point3d *points;

	FILE *ifp = fopen(fileName, "r");
	if (ifp == NULL) {
  		fprintf(stderr, "Can't open input file in.list!\n");
  		exit(1);
	}

	char fooChar[16];
	int N_v, fooInt;
	fscanf(ifp, "%s", fooChar);
	//printf("%s \n", fooChar);
	fscanf(ifp, "%d %d %d", &N_v, &fooInt, &fooInt);
	*N = N_v;
	points = (struct point3d *) malloc(N_v * sizeof(struct point3d));
	//printf("%d %d %d\n", N_v, fooInt, fooInt);
	int i = 0;
	for(i = 0; i < N_v; i++){
		fscanf(ifp, "%f %f %f %d %d %d %d", &(points[i].x), &(points[i].y), &(points[i].z), &(points[i].r), &(points[i].g), &(points[i].b), &fooInt);
		//printf("%f %f %f %d %d %d\n", points[i].x, points[i].y, points[i].z, points[i].r, points[i].g, points[i].b);
	}

	return points;
}

void centerThePCL(struct point3d *points, int N){
  int i = 0;
  float xMin = 100000, xMax = -1000000, yMin = 1000000, yMax = -10000000, zMin = 100000000, zMax = -10000000;
  //float sumX=0. , sumY=0,sumZ=0;
  for(i = 0; i < N; i++){
    if(points[i].x > xMax)
      xMax = points[i].x;
    else if (points[i].x < xMin)
      xMin = points[i].x;
    //sumX=sumX+points[i].x;
    //sumY=sumY+points[i].y;
    //sumZ=sumZ+points[i].z;
    if(points[i].y > yMax)
      yMax = points[i].y;
    else if (points[i].y < yMin)
      yMin = points[i].y;

    if(points[i].z > zMax)
      zMax = points[i].z;
    else if (points[i].z < zMin)
      zMin = points[i].z;
  }
  //sumX=sumX/N;
  //sumY=sumY/N;
  //sumZ=sumZ/N;
  float xMid = (xMin+xMax)/2, yMid = (yMin+yMax)/2, zMid = (zMin+zMax)/2;
  for(i = 0; i < N; i++){
    
    points[i].x = points[i].x-xMid;
    points[i].y = points[i].y-yMid;
    points[i].z = points[i].z-zMid;
    //printf("%f\n",points[i].x);
  }
}


void Rx(double alpha, float * R){

  int i = 0, j = 0;
  for(i = 0; i < 4; i++)
    for(j = 0; j < 4; j++)
      R[i*4+j] = 0;
    // 1      0     0    0
    //   0     cosA -sinA  0
    //   0     sinA  cosA  0
    //   0      0     0    1
      
  R[0] = 1;

  R[5] = cos(alpha);
  R[6] = -sin(alpha);

  R[9] = sin(alpha);
  R[10] = cos(alpha);

  R[15] = 1;

  return;
}

void Ry(float alpha, float *R){

  int i = 0, j = 0;
  for(i = 0; i < 4; i++)
    for(j = 0; j < 4; j++)
      R[i*4+j] = 0;
  /* cosA    0    sinA   0
      0      1     0     0
    -sinA    0    cosA   0
      0      0     0     1
      */
  R[0] = cos(alpha);
  R[2] = sin(alpha);

  R[5] = 1;

  R[8] = -sin(alpha);
  R[10] = cos(alpha);

  R[15] = 1;

  return;
}

void Rz(float alpha, float *R){

  int i = 0, j = 0;
  for(i = 0; i < 4; i++)
    for(j = 0; j < 4; j++)
      R[i*4+j] = 0;
  /* cosA  -sinA   0   0
     sinA   cosA   0   0
      0      0     1   0
      0      0     0   1
      */
  R[0] = cos(alpha);
  R[1] = -sin(alpha);

  R[4] = sin(alpha);
  R[5] = cos(alpha);

  R[10] = 1;
  R[15] = 1;

  return;
}

void matMul(float *A, float *B, float *result){
  //printf("hello from mm\n");
  float tmpA[16], tmpB[16];
  int i = 0, j = 0;
  for(i = 0; i < 4; i++){
    for(j = 0; j < 4; j++){
      tmpA[i*4+j] = A[i*4+j];
      tmpB[i*4+j] = B[i*4+j];
    }
  }
  for(i = 0; i < 4; i++){
    for(j = 0; j < 4; j++){
      result[i*4+j] = tmpA[i*4+0]*tmpB[0*4+j]+tmpA[i*4+1]*tmpB[1*4+j]+tmpA[i*4+2]*tmpB[2*4+j]+tmpA[i*4+3]*tmpB[3*4+j];
    }
  }
  return;
}

void computeTrans(float gama, float beta, float alpha, float T_x, float T_y, float T_z, float *result){
  float R_x[16], R_y[16], R_z[16];
  Rx(gama, R_x);
  Ry(beta, R_y);
  Rz(alpha, R_z);

  matMul(R_y, R_z, result);
  matMul(R_x, result, result);
  result[3] = T_x;
  result[7] = T_y;
  result[11] = T_z;
  return;
}

float * vMM(float *M,float *p)
{
  float *res=(float *)malloc(sizeof(float)*4);

  for (int i=0;i<4;i++)
  {
    res[i]=0;
    for (int j=0;j<4;j++)
    {
      res[i]=res[i]+M[i*4+j]*p[j];
    }
  }
  return res;
}
struct point3d image_projection(struct point3d p,float f)
{
  //printf("hello from image projection\n");
  float P[16]={1,0,0,0,\
            0,1,0,0,\
            0,0,0,0,\
            0,0,1/f,1};
  float X[4]={p.x,p.y,p.z,1.0};
  float * result=vMM(P,X);
  struct point3d res;
  res.x= result[0]/result[3]; res.y=result[1]/result[3];
  res.z=p.z;
  res.r=p.r;
  res.g=p.g;
  res.b=p.b;
  free(result);
  return res;
} 
void uv_p(struct point3d *p,float alpha,float betha,int u0,int v0)
{
    //printf("hello from uv_p\n");
    printf(" %f \n",p->z);
    p->x= (p->x/alpha) + u0;
    p->y= (p->y/betha) + v0;
    float alphaZ=(alpha+betha)/2;
    int z0=(u0+v0)/2;
    p->z=(p->z/alphaZ)+z0;

}

gray * create_graymap(struct point3d *p,int N,int rows,int cols)
{
  
  gray * res=(gray *)malloc(sizeof(gray)*rows*cols*3);
  for (int i=0;i<rows*cols*3;i++) res[i]=0;
  int index;
  
  for (int i=0;i<N;i++)
  {
    if(p[i].x>=rows || p[i].y >=cols) continue;
    index=((int)(((int)p[i].x)*rows)+ (int)p[i].y)*3;
    printf(" %f, %f \n",p[i].x,p[i].y);
    res[index]= p[i].r;
    res[index+1]= p[i].g;
    res[ index+2]= p[i].b;
  }
  
  return res;
}


// Function to project point cloud to a P3 image
void projectToImage(struct point3d* pcl, int N, int alpha, int beta, FILE *ofp,int occulsion,float threshold) {
    // Initialize a blank image 
    int *image = (int *)calloc(alpha * beta * 3, sizeof(int));
    
    if (image == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    // Project each 3D point onto the 2D image
    for (int i = 0; i < N; ++i) {
        int imgX = (int)pcl[i].x; 
        int imgY = (int)pcl[i].y;
        
        // Ensure the coordinates are within the image bounds
        if (imgX >= 0 && imgX < alpha && imgY >= 0 && imgY < beta && (!occulsion || pcl[i].z<threshold)) {
            int index = (imgX * alpha + imgY) * 3;
            image[index] = pcl[i].r;     // Red channel
            image[index + 1] = pcl[i].g; // Green channel
            image[index + 2] = pcl[i].b; // Blue channel
        }
    }
    
    // Write the image in P3 format to the output file
    fprintf(ofp, "P3\n");
    fprintf(ofp, "%d %d\n", alpha, beta);
    fprintf(ofp, "255\n"); // Max color value
    
    // Output pixel data
    for (int i = 0; i < alpha * beta * 3; i += 3) {
        fprintf(ofp, "%d %d %d ", image[i], image[i + 1], image[i + 2]);
        if ((i / 3 + 1) % alpha == 0) { // New line after each row of pixels
            fprintf(ofp, "\n");
        }
    }

    // Free the allocated memory
    free(image);
}

void rotate_naive(struct point3d *p, float *TransMatrix){
  float vect[4];
  vect[0] = p->x; // [x]
  vect[1] = p->y; // [y]
  vect[2] = p->z; // [z]
  vect[3] = 1 ;   // [1]
  
  float * mul_res = vMM(TransMatrix, vect);
  p->x = mul_res[0];
  p->y = mul_res[1];
  p->z = mul_res[2];
}