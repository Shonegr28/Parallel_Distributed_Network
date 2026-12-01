// OWNED BY GEORGE KUTTY RENJAN
// USED LECTURE SLIDES FROM Module 3 Chapter 2 Section 1-4 to help with the code
// I tried to use the same variables and functions as the serial code to make it easier to understand and compare the results

#include <stdio.h>
#include <stdlib.h> // for strtol
#include <string.h>
#include <mpi.h>

#define MAXCHAR 25
// #define BILLION  1000000000.0

int main (int argc, char *argv[])
{
    if( argc != 6)
    {
        printf("USE LIKE THIS: dotprod_serial vector_size vec_1.csv vec_2.csv result.csv time.csv\n");
        return EXIT_FAILURE;
    }
    // TODO: Add MPI calls here
    // Keep track of process rank and number of processes
    int my_rank=0;
    int comm_sz=0; 
    // Start MPI meaning no MPI calls after this
    MPI_Init(&argc, &argv); 
    // Get number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    // Get process rank
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    //NOTE: To split into equal elements for each process, we need to divide the vector size by the number of processes
     // Size
    int vec_size = strtol(argv[1], NULL, 10);
    //Get local vector size
    int local_vec_size = vec_size / comm_sz;


    

    // TODO: Initialize the files and vectors to NULL because all processes execute the same code, but only process 0 performs file I/O
    FILE* inputFile1 = NULL;
    FILE* inputFile2 = NULL;
    FILE* outputFile = NULL;
    FILE* timeFile = NULL;  
    double* vec_1 = NULL;
    double* vec_2 = NULL;

    
    
    if (my_rank == 0) {
        // Input files
        inputFile1 = fopen(argv[2], "r");
        inputFile2 = fopen(argv[3], "r");
        // Output files
        outputFile = fopen(argv[4], "w");
        timeFile = fopen(argv[5], "w");

        // If the files cannot be opened, abort the program using MPI_Abort
        if (inputFile1 == NULL || inputFile2==NULL || outputFile == NULL || timeFile == NULL){
            printf("Could not open file");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        } 
        // // To read in the vectors, we need to allocate memory for the vectors
        vec_1 = malloc(vec_size * sizeof(double));
        vec_2 = malloc(vec_size * sizeof(double));
        // If cant allocate memory for vectors, abort 
        if (vec_1 == NULL || vec_2 == NULL){
            printf("Could not allocate memory for vectors");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        }
        // Store values of vector
        int k = 0;
        char str[MAXCHAR];
        while (fgets(str, MAXCHAR, inputFile1) != NULL)
        {
            sscanf( str, "%lf", &(vec_1[k]) );
            k++;
        }
        fclose(inputFile1);
        // Store values of vector 
        k = 0;

        while (k < vec_size && fgets(str, MAXCHAR, inputFile2) != NULL) 
        {
            sscanf( str, "%lf", &(vec_2[k]) ); // Scan the string to store the value in the vector
            k++;
        }
        fclose(inputFile2); 
    }

    //T Allocate memory for the local vectors
    double *local_vec_1 = malloc(local_vec_size * sizeof(double));
    double *local_vec_2 = malloc(local_vec_size * sizeof(double));
    // If cant allocate memory for local vectors, abort
    if (local_vec_1 == NULL || local_vec_2 == NULL){
        printf("Could not allocate memory for local vectors");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
    }
    

    // Scatter the vectors to the processes
    MPI_Scatter(vec_1, local_vec_size, MPI_DOUBLE, local_vec_1, local_vec_size, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(vec_2, local_vec_size, MPI_DOUBLE, local_vec_2, local_vec_size, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    MPI_Barrier(MPI_COMM_WORLD); // Wait for all processes to finish scattering
    double local_start = MPI_Wtime(); // Get start time

    // Calculate the dot product
    double local_dot_product = 0.0;
    for (int i = 0; i < local_vec_size; i++)
    {
        local_dot_product += local_vec_1[i] * local_vec_2[i];
    }

    // Reduce the dot product to the main process
    double global_dot_product = 0.0;
    MPI_Reduce(&local_dot_product, &global_dot_product, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    // Get finish time
    double local_finish = MPI_Wtime();
    double local_elapsed = local_finish - local_start;

    // Send time to main proces
    double elapsed = 0.0;
    MPI_Reduce(&local_elapsed, &elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    // Write output
    if (my_rank == 0) {
        fprintf(outputFile, "%lf", global_dot_product);
        fprintf(timeFile, "%.20f", elapsed);
        fclose(outputFile);
        fclose(timeFile);
        free(vec_1);
        free(vec_2);
        
    }
    free(local_vec_1);
    free(local_vec_2);

    MPI_Finalize();
    return 0;
}