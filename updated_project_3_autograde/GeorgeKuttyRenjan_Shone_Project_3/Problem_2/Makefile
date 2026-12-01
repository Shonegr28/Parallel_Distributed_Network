in=in.fna # starter input file name, can set like "make run_starter in=other.fna"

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

all: make_starter make_critical make_atomic make_locks make_schedule



# Problem 2 starter
make_starter: compute_average_TF_Exp1_starter.c
	$(CC) $(CFLAGS) -o compute_average_TF_Exp1_starter compute_average_TF_Exp1_starter.c $(LDLIBS)

# Problem 2 experiment 1: critical
make_critical: compute_average_TF_Exp1_critical.c
	$(CC) $(CFLAGS) -o compute_average_TF_Exp1_critical compute_average_TF_Exp1_critical.c $(LDLIBS)

# Problem 2 experiment 1: atomic
make_atomic: compute_average_TF_Exp1_atomic.c
	$(CC) $(CFLAGS) -o compute_average_TF_Exp1_atomic compute_average_TF_Exp1_atomic.c $(LDLIBS)

# Problem 2 experiment 1: locks
make_locks: compute_average_TF_Exp1_locks.c
	$(CC) $(CFLAGS) -o compute_average_TF_Exp1_locks compute_average_TF_Exp1_locks.c $(LDLIBS)

# Problem 2 experiment 2: schedule
make_schedule: compute_average_TF_Exp2_schedule.c
	$(CC) $(CFLAGS) -o compute_average_TF_Exp2_schedule compute_average_TF_Exp2_schedule.c $(LDLIBS)


clean:
	$(RM) compute_average_TF_Exp1_starter compute_average_TF_Exp1_critical compute_average_TF_Exp1_atomic compute_average_TF_Exp1_locks compute_average_TF_Exp2_schedule


# Below are commands to help you run your program easily.
# You can extend these for your own testing.
run: run_starter

run_starter:
	./compute_average_TF_Exp1_starter $(in) OUTPUT_starter_1th.csv TIME_starter_1th.csv 1
	./compute_average_TF_Exp1_starter $(in) OUTPUT_starter_2th.csv TIME_starter_2th.csv 2
	./compute_average_TF_Exp1_starter $(in) OUTPUT_starter_4th.csv TIME_starter_4th.csv 4
	./compute_average_TF_Exp1_starter $(in) OUTPUT_starter_8th.csv TIME_starter_8th.csv 8