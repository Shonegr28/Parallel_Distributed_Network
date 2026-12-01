#!/bin/bash
#SBATCH --partition=oucspdn_cpu
#SBATCH --ntasks=2
#SBATCH --ntasks-per-node=2
#SBATCH --nodes=1
#SBATCH --time=00:15:00

#SBATCH --mail-user=shone.gk.renjan@ou.edu
#SBATCH --mail-type=ALL

#SBATCH --job-name=hw5prob1_same

#SBATCH --chdir=/home/oucspdn020/project_5_autograde/GeorgeKuttyRenjan_Shone_Project_5/Problem_1
#SBATCH --output=/home/oucspdn020/project_5_autograde/GeorgeKuttyRenjan_Shone_Project_5/Problem_1/P5-1_same_%J_stdout.txt
#SBATCH --error=/home/oucspdn020/project_5_autograde/GeorgeKuttyRenjan_Shone_Project_5/Problem_1/P5-1_same_%J_stderr.txt

echo "Working directory:"
pwd
echo ""

module purge
module load intel/2022.2
module load OpenMPI/4.1.4-GCC-11.3.0

mpicc -g -Wall -o pingpong_MPI pingpong_MPI.c 

mpirun -n 2 ./pingpong_MPI 1000 time_1K_same.csv
mpirun -n 2 ./pingpong_MPI 10000 time_10K_same.csv
mpirun -n 2 ./pingpong_MPI 100000 time_100K_same.csv
mpirun -n 2 ./pingpong_MPI 1000000 time_1M_same.csv
mpirun -n 2 ./pingpong_MPI 10000000 time_10M_same.csv