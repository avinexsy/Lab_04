/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
        int i, j, k, l;
    int a, b, c, d, e, f, g, h;

    if (M == 32 && N == 32) {
        for (i = 0; i < N; i += 8) {
            for (j = 0; j < M; j += 8) {
                for (k = i; k < i + 8; k++) {
                    a = 0;
                    for (l = j; l < j + 8; l++) {
                        if (i == j && k == l)
                            a = A[k][l];
                        else
                            B[l][k] = A[k][l];
                    }
                    if (i == j)
                        B[k][k] = a;
                }
            }
        }
    } else if (M == 64 && N == 64) {
        /* 8x8 tiles, using 4x4 staging to reduce direct-map conflicts. */
        for (i = 0; i < 64; i += 8) {
            for (j = 0; j < 64; j += 8) {
                for (k = 0; k < 4; k++) {
                    a = A[i + k][j];
                    b = A[i + k][j + 1];
                    c = A[i + k][j + 2];
                    d = A[i + k][j + 3];
                    e = A[i + k][j + 4];
                    f = A[i + k][j + 5];
                    g = A[i + k][j + 6];
                    h = A[i + k][j + 7];

                    B[j][i + k] = a;
                    B[j + 1][i + k] = b;
                    B[j + 2][i + k] = c;
                    B[j + 3][i + k] = d;
                    B[j][i + k + 4] = e;
                    B[j + 1][i + k + 4] = f;
                    B[j + 2][i + k + 4] = g;
                    B[j + 3][i + k + 4] = h;
                }

                for (l = 0; l < 4; l++) {
                    a = A[i + 4][j + l];
                    b = A[i + 5][j + l];
                    c = A[i + 6][j + l];
                    d = A[i + 7][j + l];

                    e = B[j + l][i + 4];
                    f = B[j + l][i + 5];
                    g = B[j + l][i + 6];
                    h = B[j + l][i + 7];

                    B[j + l][i + 4] = a;
                    B[j + l][i + 5] = b;
                    B[j + l][i + 6] = c;
                    B[j + l][i + 7] = d;

                    B[j + l + 4][i] = e;
                    B[j + l + 4][i + 1] = f;
                    B[j + l + 4][i + 2] = g;
                    B[j + l + 4][i + 3] = h;
                }

                for (k = 4; k < 8; k++) {
                    a = A[i + k][j + 4];
                    b = A[i + k][j + 5];
                    c = A[i + k][j + 6];
                    d = A[i + k][j + 7];

                    B[j + 4][i + k] = a;
                    B[j + 5][i + k] = b;
                    B[j + 6][i + k] = c;
                    B[j + 7][i + k] = d;
                }
            }
        }
    } else {
        /* 16x16 blocking; boundary checks handle 61x67. */
        for (i = 0; i < N; i += 16) {
            for (j = 0; j < M; j += 16) {
                for (k = i; k < i + 16 && k < N; k++) {
                    for (l = j; l < j + 16 && l < M; l++)
                        B[l][k] = A[k][l];
                }
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

