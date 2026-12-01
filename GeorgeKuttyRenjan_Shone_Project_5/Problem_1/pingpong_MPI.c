// OWNED BY GEORGE KUTTY RENJAN
// USED LECTURE SLIDES FROM Module 3 Chapter 2 Section 1-4 to help with the code
// So Easy 1 be sure state the bugs you fixed
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include "mpi.h"

int main(int argc, char* argv[]) {
    // Catch console errors
    if (argc != 3)
    {
        printf("USE LIKE THIS: pingpong_MPI n_items time_prob1_MPI.csv\n");
        return EXIT_FAILURE;
    }

    /* Read in command line items */
    int n_items = strtol(argv[1], NULL, 10);
    FILE* outputFile = fopen(argv[2], "w");

    /* Start up MPI */
    int my_rank; int comm_sz;
    // TODO: finish setting up MPI
    // Start MPI meaning no MPI calls after this
    MPI_Init(&argc, &argv); 
    // Get number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    // Get process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    int* ping_array = (int*)malloc(n_items * sizeof(int));
    if (ping_array == NULL) {
        if (my_rank == 0)
            printf("Allocating memory failed\n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }



    // Start time
    double starttime;
    starttime = MPI_Wtime();


    // TODO: Create your MPI program.
    if (my_rank == 0) {

    
        // Fill array with incremental values
        for (int i = 0; i < n_items; i++)
            ping_array[i] = i;
        // Send the array to the next process
        MPI_Send( ping_array, n_items, MPI_INT, 1, 0, MPI_COMM_WORLD);
        // Receive the array from the previous process
        MPI_Recv( ping_array, n_items, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        

        // End time
        double endtime = MPI_Wtime();
        // TODO: output
        fprintf(outputFile, "%lf", endtime - starttime);
        fclose(outputFile);
    }
    else {

        // TODO: if my rank not 0
        // Receive the array from the previous process
        MPI_Recv( ping_array, n_items, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        // Send the array to the next process
        MPI_Send( ping_array, n_items, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    return 0;
} /* main */

