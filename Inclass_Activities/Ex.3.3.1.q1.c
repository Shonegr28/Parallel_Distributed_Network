#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(void) {
    int my_rank, comm_sz;
    int N = 1000;
    float min = 0.0f;
    float max = 100.0f;

    float* data = NULL;
    float* local_data = NULL;
    int local_n;

    MPI_Init(NULL, NULL);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    local_n = N / comm_sz;

    if (my_rank == 0) {
        data = malloc(N * sizeof(float));
        srandom(1);

        for (int i = 0; i < N; i++) {
            data[i] = min + (max - min) * random() / ((double) RAND_MAX);
        }
    }

    local_data = malloc(local_n * sizeof(float));

    MPI_Scatter(data, local_n, MPI_FLOAT,
                local_data, local_n, MPI_FLOAT,
                0, MPI_COMM_WORLD);

    free(local_data);
    if (my_rank == 0) {
        free(data);
    }

    MPI_Finalize();
    return 0;
}