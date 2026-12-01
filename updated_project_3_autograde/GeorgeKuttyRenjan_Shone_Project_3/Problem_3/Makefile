in=in.fna  # input file (override like: make run_baseline in=GRCh38_reduced_rna.fna)

# --------------------------------------------------------------------
# Compiler / OpenMP flags
#   - On Linux/Schooner: use gcc with -fopenmp
#   - On macOS (Darwin): use clang with Homebrew libomp
#       brew install libomp
# --------------------------------------------------------------------
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
	CC      := clang
	OMPFLAGS:= -Xpreprocessor -fopenmp -I/opt/homebrew/opt/libomp/include -L/opt/homebrew/opt/libomp/lib -lomp
else
	CC      := gcc
	OMPFLAGS:= -fopenmp
endif

CFLAGS  := -g -Wall -std=c99 $(OMPFLAGS)
LDLIBS  := -lm

all: make_starter make_baseline make_mapreduce


# Problem 3 starter
make_starter: compute_median_TF_Exp1_starter.c
	$(CC) $(CFLAGS) -o compute_median_TF_Exp1_starter compute_median_TF_Exp1_starter.c $(LDLIBS)

# Problem 3 experiment 1: baseline (parallelize loop 1 only)
make_baseline: compute_median_TF_Exp1_baseline.c
	$(CC) $(CFLAGS) -o compute_median_TF_Exp1_baseline compute_median_TF_Exp1_baseline.c $(LDLIBS)

# Problem 3 experiment 2: mapreduce (one parallel region, two omp for loops)
make_mapreduce: compute_median_TF_Exp2_mapreduce.c
	$(CC) $(CFLAGS) -o compute_median_TF_Exp2_mapreduce compute_median_TF_Exp2_mapreduce.c $(LDLIBS)


clean:
	$(RM) compute_median_TF_Exp1_starter compute_median_TF_Exp1_baseline compute_median_TF_Exp2_mapreduce


# -----------------------
# Run helpers
# -----------------------
run: run_starter

run_starter:
	./compute_median_TF_Exp1_starter $(in) OUTPUT_starter_1th.csv TIME_starter_1th.csv 1
	./compute_median_TF_Exp1_starter $(in) OUTPUT_starter_2th.csv TIME_starter_2th.csv 2
	./compute_median_TF_Exp1_starter $(in) OUTPUT_starter_4th.csv TIME_starter_4th.csv 4
	./compute_median_TF_Exp1_starter $(in) OUTPUT_starter_8th.csv TIME_starter_8th.csv 8

run_baseline:
	./compute_median_TF_Exp1_baseline $(in) OUTPUT_baseline_1th.csv TIME_baseline_1th.csv 1
	./compute_median_TF_Exp1_baseline $(in) OUTPUT_baseline_2th.csv TIME_baseline_2th.csv 2
	./compute_median_TF_Exp1_baseline $(in) OUTPUT_baseline_4th.csv TIME_baseline_4th.csv 4
	./compute_median_TF_Exp1_baseline $(in) OUTPUT_baseline_8th.csv TIME_baseline_8th.csv 8

run_mapreduce:
	./compute_median_TF_Exp2_mapreduce $(in) OUTPUT_mapreduce_1th.csv TIME_mapreduce_1th.csv 1
	./compute_median_TF_Exp2_mapreduce $(in) OUTPUT_mapreduce_2th.csv TIME_mapreduce_2th.csv 2
	./compute_median_TF_Exp2_mapreduce $(in) OUTPUT_mapreduce_4th.csv TIME_mapreduce_4th.csv 4
	./compute_median_TF_Exp2_mapreduce $(in) OUTPUT_mapreduce_8th.csv TIME_mapreduce_8th.csv 8