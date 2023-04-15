#include "matrixLib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


/*
 * @file BP3 Projesi
 * @description Programımda projede verilen adımları yerine getirdim.
Projede bizlerden, verilen ödevin kodlarını yazmamız isteniyordu verilen matematik fonksiyonlarını
kurallara uygun şekilde yazmamız ve bir sonuç almamız isteniyordu.
 * @assignment Ödev 1
 * @date 11.12.2022
 * @author Yunus Emre Coşkun
 */


int main()
{
    printf("mean vektor ornegi: \n");
    float *vec;
    vec = returnVector(5);
    vec[0] = 2.0;
    vec[1] = 4.0;
    vec[2] = 6.0;
    vec[3] = 8.0;
    vec[4] = 9.0;
    printf("Vektor = \n");
    printVector(vec, 5);

    float meanVector = mean(vec, 5);
    printf("mean vektor \n%f \n", meanVector);
    printf(" __________________________________ \n");

    /**************************************************************************/

    printf("korelasyon ornegi:");
    float *vec1;
    vec1 = returnVector(5);
    float *vec2;
    vec2 = returnVector(5);

    vec1[0] = 2.0;
    vec1[1] = 3.0;
    vec1[2] = 5.0;
    vec1[3] = 6.0;
    vec1[4] = 8.0;
    printf("ilk vektor \n");
    printVector(vec1, 5);

    vec2[0] = 8.0;
    vec2[1] = 7.0;
    vec2[2] = 1.0;
    vec2[3] = 6.0;
    vec2[4] = 10.0;
    printf("ikinci vektor \n");
    printVector(vec2, 5);

    float corr = correlation(vec1, vec2, 5);
    printf("korelasyon vektor  \n%f\n\n", corr);
    printf(" ------------------------------------------------ \n");

    /*************************************************************************/

    printf("\n kovaryans vektor: \n\n");
    float *vec3;
    vec3 = returnVector(5);
    float *vec4;
    vec4 = returnVector(5);

    vec3[0] = 1.0;
    vec3[1] = 2.0;
    vec3[2] = 3.0;
    vec3[3] = 4.0;
    vec3[4] = 5.0;
    printf("ilk vektor  \n");
    printVector(vec3, 5);

    vec4[0] = 6.0;
    vec4[1] = 7.0;
    vec4[2] = 8.0;
    vec4[3] = 9.0;
    vec4[4] = 10.0;
    printf("ikinci vektor  \n");
    printVector(vec4, 5);

    float covv = covariance(vec3, vec2, 5);
    printf("Covaryans vektor  \n%f\n\n", covv);
    printf(" -------------------------------------- \n");

    /*********************************************************************************/

    printf("\n multipication: \n\n");

    float **mat1;
    mat1 = returnMatrix(3, 3);
    float **mat2;
    mat2 = returnMatrix(3, 3);

    mat1[0][0] = -10.0;
    mat1[0][1] = -10.0;
    mat1[0][2] = -10.0;
    mat1[1][0] = 0.0;
    mat1[1][1] = 0.0;
    mat1[1][2] = 0.0;
    mat1[2][0] = 10.0;
    mat1[2][1] = 10.0;
    mat1[2][2] = 10.0;
    printf("ilk matrix  \n");
    printMatrix(mat1, 3, 3);

    mat2[0][0] = -10.0;
    mat2[0][1] = 0.0;
    mat2[0][2] = 10.0;
    mat2[1][0] = -10.0;
    mat2[1][1] = 0.0;
    mat2[1][2] = 10.0;
    mat2[2][0] = -10.0;
    mat2[2][1] = 0.0;
    mat2[2][2] = 10.0;
    printf("ikinci matriks \n");
    printMatrix(mat2, 3, 3);

    float **multiMat;
    multiMat = matrixMultiplication(mat1, mat2, 3, 3, 3, 3);

    printf("Multipication matriks \n");
    printMatrix(multiMat, 3, 3);
    printf(" ------------------------------------------ \n");

    /************************************************************************************/

    printf("\ntranspose: \n\n");
    float **A;
    A = returnMatrix(5, 3);

    A[0][0] = 1.0;
    A[0][1] = 2.0;
    A[0][2] = 3.0;
    A[1][0] = 2.0;
    A[1][1] = 2.0;
    A[1][2] = 3.0;
    A[2][0] = 3.0;
    A[2][1] = 3.0;
    A[2][2] = 3.0;
    A[3][0] = 1.0;
    A[3][1] = 1.0;
    A[3][2] = 3.0;
    A[4][0] = 2.0;
    A[4][1] = 2.0;
    A[4][2] = 3.0;
    printf("Matrix  \n");
    printMatrix(A, 5, 3);

    float **transMat;
    transMat = matrixTranspose(A, 5, 3);
    printf("Transpose of matrix \n");
    printMatrix(transMat, 3, 5);
    printf(" -------------------------------------- \n");

    /***************************************************************************************/

    printf("\n matriks row: \n\n");
    float **B;
    B = returnMatrix(5, 3);

    B[0][0] = 1.0;
    B[0][1] = 2.0;
    B[0][2] = 3.0;
    B[1][0] = 2.0;
    B[1][1] = 2.0;
    B[1][2] = 3.0;
    B[2][0] = 3.0;
    B[2][1] = 3.0;
    B[2][2] = 3.0;
    B[3][0] = 1.0;
    B[3][1] = 1.0;
    B[3][2] = 3.0;
    B[4][0] = 2.0;
    B[4][1] = 2.0;
    B[4][2] = 3.0;
    printf("Matrix  \n");
    printMatrix(B, 5, 3);

    float *means;
    means = rowMeans(A, 5, 3);
    printf("matriks row  \n");
    printVector(means, 3);
    printf(" ---------------------------------------- \n");

    /****************************************************************************************/

    printf("\n means column: \n\n");
    float **X;
    X = returnMatrix(5, 3);

    X[0][0] = 1.0;
    X[0][1] = 2.0;
    X[0][2] = 3.0;
    X[1][0] = 2.0;
    X[1][1] = 2.0;
    X[1][2] = 3.0;
    X[2][0] = 3.0;
    X[2][1] = 3.0;
    X[2][2] = 3.0;
    X[3][0] = 1.0;
    X[3][1] = 1.0;
    X[3][2] = 3.0;
    X[4][0] = 2.0;
    X[4][1] = 2.0;
    X[4][2] = 3.0;
    printf("Matrix \n");
    printMatrix(X, 5, 3);

    float *mean;
    mean = columnMeans(A, 5, 3);
    printf("Means column \n");
    printVector(mean, 5);
    printf(" ---------------------------------------- \n");

    /***************************************************************************************************/

    float **covarianceMatrix(float **mat, int row, int col)
    {
        float *means;
        means = returnVector(col);
        means = rowMeans(mat, row, col);

        float **matt;
        matt = returnMatrix(row, col);
        for (int i = 0; i < col; i++)
        {
            for (int j = 0; j < row; j++)
            {
                matt[j][i] = matt[j][i] - means[i];
            }
        }

        /***********************************************************************************/

        printf("\n determinant matriks \n\n");
        mat = returnMatrix(3, 3);
        mat[0][0] = 15.0;
        mat[0][1] = 2.0;
        mat[0][2] = 16.0;
        mat[1][0] = 35.0;
        mat[1][1] = 54.0;
        mat[1][2] = 87.0;
        mat[2][0] = 12.0;
        mat[2][1] = 56.0;
        mat[2][2] = 32.0;
        printf("Matriks \n");
        printMatrix(mat, 3, 3);

        float det = determinant(mat, 3);
        printf("Determinant \n");
        printf("%f \n\n", det);
        printf(" ------------------------------------ \n");

        /*****************************************************************************************************/

        printf("\nprint vektor \n\n");
        float *vec5;
        vec5 = returnVector(5);
        vec5[0] = 1.0;
        vec5[1] = 2.0;
        vec5[2] = 3.0;
        vec5[3] = 4.0;
        vec5[4] = 5.0;

        printf("Vektör \n");
        printVector(vec5, 5);
        printf(" ------------------------------------- \n");

        /**************************************************************************************************/

        printf("\nPrint matriks: \n\n");
        float **A;
        A = returnMatrix(5, 3);

        A[0][0] = 1.0;
        A[0][1] = 2.0;
        A[0][2] = 3.0;
        A[1][0] = 2.0;
        A[1][1] = 2.0;
        A[1][2] = 3.0;
        A[2][0] = 3.0;
        A[2][1] = 3.0;
        A[2][2] = 3.0;
        A[3][0] = 1.0;
        A[3][1] = 1.0;
        A[3][2] = 3.0;
        A[4][0] = 2.0;
        A[4][1] = 2.0;
        A[4][2] = 3.0;

        printf("Matriks \n");
        printMatrix(A, 5, 3);
        printf(" ------------------------------------ \n");
    }
}