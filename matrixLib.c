#include "matrixLib.h"
#include <stdlib.h>
#include <stdio.h>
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

/* vektöre yine kullanıcıdan aldığımız uzunluk kadar malloc ile yer açıp vektörü döndürdük */

float *returnVector(int size)
{
    float *vector;
    vector = (float *)malloc(sizeof(float) * size);
    return vector;
}

/*******************************************************************************************************/

/* matrixe kullanıcıdan aldığımız büyüklük kadar teker teker her satıra malloc ile yer açtık*/

float **returnMatrix(int row, int col)
{
    float **mat;
    mat = (float **)malloc(sizeof(float *) * row);
    for (int i = 0; i < row; i++)
        mat[i] = (float *)malloc(sizeof(float) * col);
    return mat;
}

/*******************************************************************************************************/

/* fonksiyonu geri silmek için free
fonksiyonunu kullanarak her bir satırını
ayrı ayrı yazıyoruz free*/

void freeMatrix(float **mat, int row)
{
    for (int i = 0; i < row; i++)
        free(mat[i]);
    free(mat);
}

/*******************************************************************************************************/

/* vektör ve uzunluğunu kullanarak
vektörün içinde bulunan değerlerin
ortalamasını hesaplıyoruz*/

float mean(float *vec, int size)
{
    float res = 0;
    for (int i = 0; i < size; i++)
    {
        res += vec[i]; // vektörün içinidolaşıp değerleri topluyoruz.
    }
    res = res / size; //  değeri vektörün içindek sayıya bölüp ortalamayı hesaplıyoruz.
    return res;
}

/*******************************************************************************************************/

/* vektörlerin korelasyonunu hesaplamak
için korelasyon formülünü kullanıyoruz*/

float correlation(float *vec, float *vec2, int size)
{

    float vec1 = 0, vec2s = 0, sum = 0;
    float squarevec = 0, squarevec2 = 0;

    // Vektörlerin içini dolaşarak vektörlerin toplamını, çarpımının toplamını ve karelerini hesaplıyoruz.

    for (int i = 0; i < size; i++)
    {
        vec1 += vec[i];
        vec2s += vec2[i];

        sum += vec[i] * vec2[i];

        squarevec += vec[i] * vec[i];
        squarevec2 += vec2[i] * vec2[i];
    }

    // korelasyon formülü

    float cor = (float)((size * sum) - (vec1 * vec2s)) / sqrt(((size * squarevec) - (vec1 * vec1)) *
                                                              ((size * squarevec2) - (vec2s * vec2s)));
    return cor;
}

/*******************************************************************************************************/

/* vektörlerin kovaryansını hesaplamak
 için kovaryans formülünü kullanıyoruz.*/

float covariance(float *vec1, float *vec2, int size)
{
    float top = 0;

    // vektör ortalamalarını mean fonksiyonuyla hesaplıyoruz.

    float m1 = mean(vec1, size);
    float m2 = mean(vec2, size);

    for (int i = 0; i < size; i++)
    {
        top = top + (vec1[i] - m1) * (vec2[i] - m2);
    }
    return top / (size - 1);
}

/*******************************************************************************************************/

/*Matrix çarpımını hesaplıyoruz sonrasında matris çarpımı geri döndürüyoruz dinamik olarak. */

float **matrixMultiplication(float **mat1, float **mat2, int row1, int col1, int row2, int col2)
{
    float **res;
    res = returnMatrix(row1, col2);

    if (col1 == row2)
    {
        for (int i = 0; i < row1; i++)
        {
            for (int j = 0; j < col2; j++)
            {
                res[i][j] = 0;
                for (int k = 0; k < col1; k++)
                {
                    res[i][j] += mat1[i][k] * mat2[k][j];
                }
            }
        }
    }
    return res;
}

/*******************************************************************************************************/

// 2 boyutlu matrisin geriye bu matrisin transpozunu döndürüyoruz.

float **matrixTranspose(float **mat, int row, int col)
{
    float **mtrans;
    mtrans = returnMatrix(col, row);

    for (int i = 0; i < col; i++)
    {
        for (int j = 0; j < row; j++)
        {
            mtrans[i][j] = mat[j][i];
        }
    }

    return mtrans;
}

/****************************************************************************************************/

// 2 boyutlu matrisin satır ortalamasını hesaplıyoruz mesela 5x3 lük matrisin ortalamasını tutan vektör 1x3 oluyor.

float *rowMeans(float **mat, int row, int col)
{
    float *rmeans;
    rmeans = returnVector(col);

    for (int k = 0; k < col; k++)
    {
        rmeans[k] = 0;
    }

    for (int i = 0; i < col; i++)
    {
        for (int j = 0; j < row; j++)
        {
            rmeans[i] += mat[j][i];
        }
    }

    for (int i = 0; i < col; i++)
    {
        rmeans[i] /= row;
    }
    return rmeans;
}

/*******************************************************************************************************/

// 2 boyutlu matrisin sütun ortalamasını hesaplıyoruz mesela 5x3 lük matrisin ortalamasını tutan vektör 5x1 oluyor.

float *columnMeans(float **mat, int row, int col)
{
    float *cmeans;
    cmeans = returnVector(row);

    for (int i = 0; i < row; i++)
    {
        cmeans[i] = 0;
    }

    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            cmeans[i] += mat[j][i];
        }
    }

    for (int i = 0; i < row; i++)
    {
        cmeans[i] /= col;
    }
    return cmeans;
}

/***********************************************************************************************/

// ilk önce sütun bazında varyans kovaryans matrisi döndürüyoruz ve return matrix fonksiyonundan da yararlanıyoruz.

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
            matt[j][i] = mat[j][i] - means[i];
        }
    }
}

/******************************************************************************************/

// 2 boyutlu 3x3 matrisin determinantını hesapladık. realloc ile yerini büyüttük formülü uygulamak için
// sonrasında return vector kullandık ve klasik formül ile determinant hesapladık

float determinant(float **mat, int row)
{

    for (int i = 0; i < row; i++)
    {
        mat[i] = realloc(mat[i], sizeof(float) * (row + 2));
    }
    for (int i = 0; i < row; i++)
    {
        for (int j = 3; j < row + 2; j++)
        {
            mat[i][j] = mat[i][j - 3];
        }
    }

    float *arti;
    arti = returnVector(3);
    float top = 1.0;

    for (int k = 0; k < row; k++)
    {
        top = 1.0;
        int z = k;
        for (int i = 0; i < row; i++)
        {
            top *= mat[i][z];
            z++;
        }
        arti[k] = top;
    }

    float *min;
    min = returnVector(3);

    for (int k = 0; k < row; k++)
    {
        top = 1.0;
        int z = k;
        for (int i = row - 1; i > -1; i--)
        {
            top *= mat[i][z];
            z++;
        }
        min[k] = top;
    }

    float res = 0;
    for (int i = 0; i < row; i++)
    {
        res += arti[i] - min[i];
    }

    return res;
    ;
}

/**********************************************************************************************/

// bir bouytlu vektörü ekrana yazdırdık.

void printVector(float *vec, int N)
{
    for (int i = 0; i < N; i++)
    {
        printf("%f", vec[i]);
    }
    printf("\n");
}

/**************************************************************************************************/

// 2 boyutlu matrisi ekrana matris olarak yazdırdık.

void printMatrix(float **mat, int row, int col)
{
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            printf("%f", mat[i][j]);
            if (j == col - 1)
                printf("\n");
        }
    }
    printf("\n");
}