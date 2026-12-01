// OWNED BY GEORGE KUTTY RENJAN
// USED LECTURE SLIDES FROM Module 3 Chapter 2 Section 1-4 to help with the code 
// used stack overflow to help with the combine_two_sorted_arrays function


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "mpi.h"

#define MAXLINE 25
#define DEBUG   0

// to read in file
float* read_input(FILE* inputFile, int n_items);
int cmpfloat(const void* a, const void* b);

// combine/merge two sorted arrays
static void combine_two_sorted_arrays(const float* left_arr, int left_size, const float* right_arr, int right_size,float* merged_arr)
{
    int left_index = 0;
    int right_index = 0;
    int merged_index = 0;

    // combine the two sorted arrays
    while (left_index < left_size && right_index < right_size) {
        if (left_arr[left_index] <= right_arr[right_index])
            merged_arr[merged_index++] = left_arr[left_index++];
        // if the left array is greater than the right array, add the right array to the merged array
        else
            merged_arr[merged_index++] = right_arr[right_index++];
    }

    // add the remaining elements of the left array to the merged array
    while (left_index < left_size)
        merged_arr[merged_index++] = left_arr[left_index++];

    // add the remaining elements of the right array to the merged array
    while (right_index < right_size)
        merged_arr[merged_index++] = right_arr[right_index++];
}


/* Main Program -------------- */
int main (int argc, char *argv[])
{
    if( argc != 5)
    {
        printf("USE LIKE THIS: merge_sort_MPI n_items input.csv output.csv time.csv\n");
        return EXIT_FAILURE;
    }

    // input file and size
    int  n_items = strtol(argv[1], NULL, 10);

    // Start MPI
    int my_rank, comm_size;
    MPI_Init(NULL, NULL);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_size);

    int local_size = n_items / comm_size;

    // arrays to use
    // TODO: initialize your arrays here
    FILE* inputFile = NULL;

    float* global_array = NULL;
    float* local_array = NULL;
    float* global_sorted_array = NULL;
    float* final_sorted_array = NULL;

    // Allocate memory for local array
    local_array = (float*)malloc(local_size * sizeof(float));
    if (local_array == NULL)// abort if allocation fails
    {
        printf("Allocation error in local array\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);    
    }

    // if process 0, read input file
    if (my_rank == 0) {
        inputFile = fopen(argv[2], "r");
        if (inputFile == NULL)
        {
            printf("Error: cannot open input file\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        }
        // read input file into global array
        global_array = read_input(inputFile, n_items); 
        fclose(inputFile);
        

        if (global_array == NULL)// abort if allocation fails
        {
            printf("Allocation error in global array\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        }
        // allocate memory for global sorted array and final sorted array
        global_sorted_array = (float*)malloc(n_items * sizeof(float));
        final_sorted_array = (float*)malloc(n_items * sizeof(float));
        if (global_sorted_array == NULL || final_sorted_array == NULL)// abort if allocation fails
        {
            printf("Allocation error in global sorted array or final sorted array\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        }

    }
    



    // get start time
    double local_start, local_finish, local_elapsed, elapsed;
    MPI_Barrier(MPI_COMM_WORLD);
    local_start = MPI_Wtime();

    
    // evenly distribute the items to each process
    if (n_items % comm_size != 0) {
        if (my_rank == 0)
            printf("Error: n_items must be divisible by comm_size\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
    }

    // scatter the global array to the local array
    MPI_Scatter(global_array,local_size, MPI_FLOAT, local_array, local_size, MPI_FLOAT, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {// free global array if process 0
        free(global_array);
        global_array = NULL;
    }

    // NOTE: put the local array in ascending order
    qsort(local_array, (size_t)local_size, sizeof(float), cmpfloat);

    int local_n = local_size;
    for (int step = 1; step < comm_size; step *= 2) {
        // NOTE: if the process is not the first process, send the local size and array to the partner process
        if (my_rank % (2 * step) == step) {
            // send the local size to the partner process
            MPI_Send(&local_n, 1, MPI_INT, my_rank - step, 0, MPI_COMM_WORLD);
            // send the local array to the partner process
            MPI_Send(local_array, local_n, MPI_FLOAT, my_rank - step, 1, MPI_COMM_WORLD);
            
            free(local_array);
            local_array = NULL;
            local_n = 0;
            break;

        // one MPI process receive a sorted chunk from a partner process and combines it with its own sort
        } else if (my_rank % (2 * step) == 0) {
            // get the partner rank
            int partner_rank = my_rank + step;
        
            if (partner_rank >= comm_size)
                continue;
        
            int received_n;
            // receive the local size from the partner process
            MPI_Recv(&received_n, 1, MPI_INT, partner_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
            // allocate memory for the received array
            float* received_arr = (float*)malloc((size_t)received_n * sizeof(float));
            if (received_arr == NULL) {
                printf("Allocation error in received array\n");
                MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            }
        
            // receive the array from the partner process
            MPI_Recv(received_arr, received_n, MPI_FLOAT, partner_rank, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
            // allocate memory for the merged array
            float* merged_arr = (float*)malloc((size_t)(local_n + received_n) * sizeof(float));
            if (merged_arr == NULL) {
                printf("Allocation error in merged array\n");
                MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
            }
        
            // combine the two sorted arrays
            combine_two_sorted_arrays(local_array, local_n, received_arr, received_n, merged_arr);
        
            free(local_array);
            free(received_arr);
        
            // free the local array and received array
            local_array = merged_arr;
            local_n += received_n;
        }
    }

    // get elapsed time
    local_finish  = MPI_Wtime();
    local_elapsed = local_finish-local_start;

    // send time to main process
    MPI_Reduce(
        &local_elapsed, 
        &elapsed, 
        1, 
        MPI_DOUBLE,
        MPI_MAX, 
        0, 
        MPI_COMM_WORLD
    );

    // Write output (Step 5)
    if (my_rank == 0) {
        FILE* outputFile = fopen(argv[3], "w");
        FILE* timeFile = fopen(argv[4], "w");

        //TODO: output
        if (outputFile == NULL || timeFile == NULL) { // abort if output or time file cannot be opened
            printf("Error: cannot open output or time file\n");
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        }
        for (int i = 0; i < n_items; i++) { // write the local array to the output file
            fprintf(outputFile, "%.6f\n", local_array[i]);
        }
        fprintf(timeFile, "%.17g\n", elapsed);

        fclose(outputFile);
        fclose(timeFile);

        free(global_sorted_array);
        free(final_sorted_array);
        global_sorted_array = NULL;
        final_sorted_array = NULL;
        free(local_array);
        local_array = NULL;
    } else if (local_array != NULL) {
        free(local_array);
        local_array = NULL;
    }

    MPI_Finalize();

    if(DEBUG) printf("Finished!\n");
    return 0;
} // End Main //



// read the input file into an array
float* read_input(FILE* inputFile, int n_items) {
    // allocate memory for the array
    float* arr = (float*)malloc(n_items * sizeof(float));
    char line[MAXLINE] = {0};
    int i = 0;
    while (fgets(line, MAXLINE, inputFile)) {
        sscanf(line, "%f", &(arr[i]));
        ++i;
    }
    return arr;
} // Read Input //



/* Cmp Int ----------------------------- */
// use this for qsort
// source: https://stackoverflow.com/questions/3886446/problem-trying-to-use-the-c-qsort-function
int cmpfloat(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    return (fa > fb) - (fa < fb);
} // Cmp Int //

