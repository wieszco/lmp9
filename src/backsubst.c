#include "backsubst.h"
#include <math.h>

int backsubst(Matrix *x, Matrix *mat, Matrix *b)
{
    int n = mat->r;

    for (int i = n - 1; i >= 0; i--) {
	double suma = b->data[i][0];

	for (int j = i + 1; j < n; j++) {
	    suma -= mat->data[i][j] * x->data[j][0];
	}

	if (fabs(mat->data[i][i]) < 0.000000001)
	    return 1;

	x->data[i][0] = suma / mat->data[i][i];
    }

    return 0;
}

