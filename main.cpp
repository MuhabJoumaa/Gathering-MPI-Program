#include <iostream>
#include <mpi.h>
#include <cstdlib>
#include <ctime>

int main(int argc, char** argv)
{
    MPI_Init(&argc, &argv);
    int size, rank;
    MPI_Status status;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    const int m = 4, n = m * size;
    int x_local[m];
    int* x_global = nullptr;
    printf("\n");
    if (rank == size - 1)
    {
        srand(time(NULL) + size - 1);
        for (int i = 0; i < m; i++)
        {
            x_local[i] = rand() % 19 - 9; // случайное число от -9 до 9
        }
        printf("On process %d: \n", size - 1);
        for (int i = 0; i < m; i++)
        {
            if (i != m - 1)
            {
                printf("%d, ", x_local[i]);
            }
            else
            {
                printf("%d", x_local[i]);
            }
        }
        printf("\n\n");
        x_global = new int[n];
        MPI_Sendrecv(&x_local, 4, MPI_INT, size - 1, 0, x_global + n - m, 4, MPI_INT, size - 1, 0, MPI_COMM_WORLD, &status);
        for (int i = 0; i < size - 1; i++)
        {
            MPI_Recv(&x_local, m, MPI_INT, i, 0, MPI_COMM_WORLD, &status);
            for (int j = 0; j < m; j++)
            {
                x_global[i * m + j] = x_local[j];
            }
        }
        printf("On process %d: \n", size - 1);
        for (int i = 0; i < n; i++)
        {
            if (i != n - 1)
            {
                printf("%d, ", x_global[i]);
            }
            else
            {
                printf("%d", x_global[i]);
            }
        }
        delete[] x_global;
    }
    else
    {
        srand(time(NULL) + rank);
        for (int i = 0; i < m; i++)
        {
            x_local[i] = rand() % 19 - 9; // случайное число от -9 до 9
        }
        printf("On process %d: \n", rank);
        for (int i = 0; i < m; i++)
        {
            if (i != m - 1)
            {
                printf("%d, ", x_local[i]);
            }
            else
            {
                printf("%d", x_local[i]);
            }
        }
        MPI_Send(&x_local, m, MPI_INT, size - 1, 0, MPI_COMM_WORLD);
    }
    MPI_Finalize();
    return 0;
}
