//Answer#1
int x, i;
#pragma omp parallel for num_threads(thread_count) \
    private(x, i)
for (i = 0; i < N; i++) {
    x = Which_bin(data[i], bins, B);
    #pragma omp critical
    histogram[x]++;
}

//Answer#2
omp_lock_t lock[B];
for (int k = 0; k < B; k++)
    omp_init_lock(&lock[k]);

int x, i;
#pragma omp parallel for num_threads(thread_count) \
    private(x, i)
for (i = 0; i < N; i++) {
    x = Which_bin(data[i], bins, B);
    omp_set_lock(&lock[x]);
    histogram[x]++;
    omp_unset_lock(&lock[x]);
}

for (int i = 0; i < B; i++)
    omp_destroy_lock(&lock[i]);



    //Answer#3
int x, i;
#pragma omp parallel for num_threads(thread_count) \
    private(x, i)
for (i = 0; i < N; i++) {
    x = Which_bin(data[i], bins, B);
    #pragma omp atomic
    histogram[x]++;
}