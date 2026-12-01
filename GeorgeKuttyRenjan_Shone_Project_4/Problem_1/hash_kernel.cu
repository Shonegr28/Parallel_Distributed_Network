
/* Hash Kernel --------------------------------------
*       Generates an array of hash values from nonces.
*/
__global__
void hash_kernel(unsigned int* hash_array, unsigned int* nonce_array, unsigned int array_size, unsigned int* transactions, unsigned int n_transactions, unsigned int mod) {

    unsigned int index = blockDim.x * blockIdx.x + threadIdx.x;
    if (index >= array_size)
        return;

    unsigned int nonce = nonce_array[index];
    unsigned int mult = index + 1;

    unsigned int hash = (nonce + transactions[0] * mult) % mod;
    for (unsigned int j = 1; j < n_transactions; j++) {
        hash = (hash + transactions[j] * mult) % mod;
    }
    hash_array[index] = hash;

} // End Hash Kernel //
