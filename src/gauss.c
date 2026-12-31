#include "gauss.h"
#include <math.h>
#include <stddef.h>

int eliminate(Matrix *mat, Matrix *b)
{
    if (mat == NULL || b == NULL)
        return 1;

    if (mat->r != mat->c || b->r != mat->r || b->c != 1)
        return 1;

    int n = mat->r;

    for (int k = 0; k < n; k++) {
        int p = k;

        for (int i = k + 1; i < n; i++) {
            if (fabs(mat->data[i][k]) > fabs(mat->data[p][k]))
                p = i;
        }

        if (fabs(mat->data[p][k]) < 0.000000001)
            return 1;

        if (p != k) {
            for (int j = 0; j < n; j++) {
                double temp = mat->data[k][j];
                mat->data[k][j] = mat->data[p][j];
                mat->data[p][j] = temp;
            }

            double temp = b->data[k][0];
            b->data[k][0] = b->data[p][0];
            b->data[p][0] = temp;
        }

        for (int i = k + 1; i < n; i++) {
            double m = mat->data[i][k] / mat->data[k][k];

            mat->data[i][k] = 0;

            for (int j = k + 1; j < n; j++) {
                mat->data[i][j] -= m * mat->data[k][j];
            }

            b->data[i][0] -= m * b->data[k][0];
        }
    }

    return 0;
}
