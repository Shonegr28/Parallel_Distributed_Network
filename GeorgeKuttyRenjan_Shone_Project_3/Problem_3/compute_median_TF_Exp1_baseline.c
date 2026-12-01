//NOTE: This Code is owned by Shone Renjan
// NOTE: This code I just copied the starter code replaced few lines with the parallelized code, and added comments to indicate the changes I made for the parallelization according to the instructions for experiment 1 and experiment 2.
// compute_median_TF_Exp1_starter.c//BUG: Bug1: bubble sort implementation is slow for large arrays,  I had to change the sorting algorithm to quicksort, merge sort or histogram-based median finding to handle large input sizes efficiently.
//Fixed: Bug 1: I replaced the bubble sort implementation with the qsort function, so input size is split evenly

#include <stdlib.h> 
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <omp.h>

#define MAX_LINE_LENGTH 1000000
#define GENE_ARRAY_SIZE 164000 
#define NUM_TETRANUCS   256
#define GENE_SIZE       10000
#define DEBUG           1


// Store gene-data here //
struct Genes {
    unsigned char* gene_sequences; // The gene-data
    int* gene_sizes;               // The gene lengths
    int  num_genes;                // The number of genes read in
}; // End Genes //




// Read Genes -------------------------- //
//      Reads in the gene-data from a file.
struct Genes read_genes(FILE* inputFile) {

    // return this
    struct Genes genes;
    genes.gene_sequences = (unsigned char*)malloc((GENE_ARRAY_SIZE * GENE_SIZE) * sizeof(unsigned char)); // array of genes
    genes.gene_sizes = (int*)malloc(GENE_ARRAY_SIZE * sizeof(int)); // array of gene lengths
    genes.num_genes = 0;                                            // number of existing genes

    // Remove the first header
    char line[MAX_LINE_LENGTH] = { 0 };
    fgets(line, MAX_LINE_LENGTH, inputFile);

    // Read in lines from the file while line exists
    int currentGeneIndex = 0;
    while (fgets(line, MAX_LINE_LENGTH, inputFile)) {

        // If the line is empty, exit loop.
        //      This if statment helps avoid errors.
        //      (strcmp returns 0 for equal strings)
        if (strcmp(line, "") == 0) {
            break;
        }

        // If line is a DNA sequence:
        //      Read in the nucleotides in order into an array
        else if (line[0] != '>') {

            int line_len = strlen(line);

            //#pragma parallel for
            for (int i = 0; i < line_len; ++i) {
                char c = line[i];
                if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
                    genes.gene_sequences[genes.num_genes * GENE_SIZE + currentGeneIndex] = c;  // put letter into gene
                    currentGeneIndex += 1;                                                     // increase currentGene size
                }
            }

        }

        // If line is a header:
        //      Reset for another gene-pass.
        else if (line[0] == '>') {
            // indicate we have another gene to read in
            genes.gene_sizes[genes.num_genes] = currentGeneIndex;
            genes.num_genes += 1;
            currentGeneIndex = 0;
        }
    }

    genes.gene_sizes[genes.num_genes] = currentGeneIndex;
    genes.num_genes += 1;


    // done
    return(genes);

} // End Read Genes //



// Process Tetranucs ------------------------ //
/* Input: A DNA sequence of length N for a gene
    Output: The TF of this gene, which is an integer array of length 256

    For each i between 0 and N-4:
            Get the substring from i to i+3 in the DNA sequence
            This substring is a tetranucleotide
            Convert this tetranucleotide to its array index, idx
            TF[idx]++
*/
void process_tetranucs(struct Genes genes, int* gene_TF, int gene_index) {

    // TODO: process the current gene array (Copy from problem 2)
    int gene_length = genes.gene_sizes[gene_index]; // current gene length
    if (gene_length < 4) return; // if the gene is too short to have tetranucs, return nothing

    unsigned char* current_gene = genes.gene_sequences + gene_index * GENE_SIZE; // current gene sequence

    for (int i = 0; i < gene_length - 3; i++) { // iterate through the gene sequence until the last tetranuc
        int a, b, c, d; // values for the 4 nucleotides in the tetranuc

        // map each genome character to a value in {0,1,2,3} for the 4 nucleotides in the tetranuc
        // A = 0, C = 1, G = 2, T = 3
        if (current_gene[i] == 'A') a = 0;
        else if (current_gene[i] == 'C') a = 1;
        else if (current_gene[i] == 'G') a = 2;
        else a = 3;

        if (current_gene[i + 1] == 'A') b = 0;
        else if (current_gene[i + 1] == 'C') b = 1;
        else if (current_gene[i + 1] == 'G') b = 2;
        else b = 3;

        if (current_gene[i + 2] == 'A') c = 0;
        else if (current_gene[i + 2] == 'C') c = 1;
        else if (current_gene[i + 2] == 'G') c = 2;
        else c = 3;

        if (current_gene[i + 3] == 'A') d = 0;
        else if (current_gene[i + 3] == 'C') d = 1;
        else if (current_gene[i + 3] == 'G') d = 2;
        else d = 3;
        int index = a * 64 + b * 16 + c * 4 + d;        
        gene_TF[index]++;
    }

} // End Process Tetranucs //



// TODO: Compare function for qsort 
// Note: (used stack overflow to remeber the compare fuction for qsort)
int compare_numeric(const void *a, const void *b) {
    int aa = *(const int *)a;
    int bb = *(const int *)b;
    return aa - bb;
}

// Find Median ------------------------ //
/* Find the median of an unsorted array */
double find_median(int* freqs, int num_genes) {

    // TODO: sort the frequencies
    // TODO: decied to use quick sort.
    qsort(freqs, num_genes, sizeof(int), compare_numeric); 

    // TODO: median if even
    if (num_genes % 2 == 0) {
        int middle_index_gene = num_genes / 2; 
        return ((double)freqs[middle_index_gene - 1] + (double)freqs[middle_index_gene]) / 2.0;
    }

    // TODO: median if odd
    else {
        return (double)freqs[num_genes / 2];
    }
}// End Find Median //



// Main Program -------------------- //
//      Processes the tetranucleotides.
int main(int argc, char* argv[]) {
    // Check for console errors
    if (argc != 5) {
        printf("USE LIKE THIS:\ncompute_average_TF_Exp1 input.fna average_TF.csv time.csv\n");
        exit(-1);
    }

    // Get the input file
    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("ERROR: Could not open file %s!\n", argv[1]);
        exit(-2);
    }

    // Get the output file
    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("ERROR: Could not open file %s!\n", argv[2]);
        fclose(inputFile);
        exit(-3);
    }

    // Get the time file
    FILE* timeFile = fopen(argv[3], "w");
    if (outputFile == NULL) {
        printf("ERROR: Could not open file %s!\n", argv[3]);
        fclose(inputFile);
        fclose(outputFile);
        exit(-4);
    }

    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ //

    // Below is a data structure to help you access the gene-file's data:
    //      access gene like: genes.genes[gene_index*GENE_SIZE + char_index]
    //      access each gene's size like: genes.gene_sizes[gene_index]
    //      access the total number of genes like: genes.num_genes
    struct Genes genes = read_genes(inputFile);

    // Store each gene's TF array here
    int** gene_TF_counts = (int*)malloc(genes.num_genes * sizeof(int*));

    // Get the start time
    double start = omp_get_wtime();
    /*  1) Tetranuc computation
            For each gene in the list:
                Compute this gene�s TF
                Add this gene�s TF to the running total TF

    */ // TODO: parallelize the computations for each gene for exp 1 and exp 2.
    // Experiment 1: parallelize loop 1 only (per-gene TF computation)
    #pragma omp parallel for default(none) shared(genes, gene_TF_counts) //set default has none, and shared genes and gene_TF_counts
    for (int gene_index = 0; gene_index < genes.num_genes; ++gene_index) { // iterate through each gene
        int* gene_TF = (int*)calloc(NUM_TETRANUCS, sizeof(int)); 
        process_tetranucs(genes, gene_TF, gene_index);
        gene_TF_counts[gene_index] = gene_TF;
    }


    // 2) Find the medians (as a double!)
    // // TODO: parallelize the computations for each median for exp 2 only
    // double* median_TF = (double*)calloc(NUM_TETRANUCS, sizeof(double));
    // for (int tet = 0; tet < NUM_TETRANUCS; ++tet) {
    //     int num_genes = genes.num_genes;
        
    //     // save all frequencies of TF here
    //     int* freqs = (int*)calloc(num_genes, sizeof(int));
    //     for (int gene = 0; gene < num_genes; ++gene)
    //         freqs[gene] = gene_TF_counts[gene][tet];

    //     // find median frequency
    //     median_TF[tet] = find_median(freqs, num_genes);
    //     free(freqs);
    // }
    #pragma omp for
    for (int tet = 0; tet < NUM_TETRANUCS; ++tet) {
        for (int g = 0; g < genes.num_genes; ++g) {
            freqs[g] = gene_TF_counts[g][tet];
        }

        median_TF[tet] = find_median(freqs, genes.num_genes);
    }

    free(freqs);
}


    // Get the passed time
    double end = omp_get_wtime();

    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ //


    // Print the median tetranucs
    for (int i = 0; i < NUM_TETRANUCS; ++i) {
        fprintf(outputFile, "%f", median_TF[i]);
        if (i < NUM_TETRANUCS - 1) fprintf(outputFile, "\n");
    }

    // Print the output time
    double time_passed = end - start;
    fprintf(timeFile, "%f", time_passed);


    // Cleanup
    fclose(timeFile);
    fclose(inputFile);
    fclose(outputFile);

    for (int g = 0; g < genes.num_genes; ++g)
        free(gene_TF_counts[g]);
    free(gene_TF_counts);

    free(median_TF);
    free(genes.gene_sizes);
    free(genes.gene_sequences);

    // done
    return 0;

} // End Main //
