__host__ float reduceArray(float* array, unsigned int size){
    // global sum
    float result = 0;

    // Compute the number of blocks needed
    // This is also the number of partial sums to be generated,
    // because one block of threads generates one partial sum
    unsigned int numBlocks = ceil( size / (float)(BLOCK_SIZE*2.0) );

    // Allocate device memory
    float* input_d;
    cudaMalloc((void**)& input_d, size*sizeof(float));

    float* output_d;     // output array on the device
    cudaMalloc((void**)& output_d, numBlocks*sizeof(float) );

    // Copy the input array to device memory
    cudaMemcpy(input_d, array, size*sizeof(float), cudaMemcpyHostToDevice);

    // Launch kernel to reduce the array
    reductionTree<<<numBlocks, BLOCK_SIZE>>>(input_d, output_d, size);

    // Copy the output array to system memory
    float* partial_sum_h = (float*)malloc(numBlocks*sizeof(float));
    cudaMemcpy(partial_sum_h, output_d, numBlocks*sizeof(float), cudaMemcpyDeviceToHost);

    // Compute the global result
    for(int i = 0; i < numBlocks; i++) {
        result += partial_sum_h[i];
    }

    // Clean up
    free(partial_sum_h);
    cudaFree(input_d);
    cudaFree(output_d);
    return result;
}