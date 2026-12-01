
#include <stdio.h>
#include <mpi.h>

int main(void) {
    int flag = 0;
    int my_rank, comm_sz;
    MPI_Comm comm;

    MPI_Init(NULL, NULL);
    comm = MPI_COMM_WORLD;
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    if (my_rank == 0) {
        printf("Proc %d of %d > Hello!\n", my_rank, comm_sz);
        MPI_Send(&flag, 1, MPI_INT, my_rank + 1, 0, comm);
    } else if (my_rank > 0 && my_rank < comm_sz - 1) {
        MPI_Recv(&flag, 1, MPI_INT, my_rank - 1, 0, comm,
                 MPI_STATUS_IGNORE);
        printf("Proc %d of %d > Hello!\n", my_rank, comm_sz);
        MPI_Send(&flag, 1, MPI_INT, my_rank + 1, 0, comm);
    } else {
        MPI_Recv(&flag, 1, MPI_INT, my_rank - 1, 0, comm,
                 MPI_STATUS_IGNORE);
        printf("Proc %d of %d > Hello!\n", my_rank, comm_sz);
    }

    MPI_Finalize();
    return 0;
}