#!/bin/bash
#SBATCH --partition=oucspdn_cpu
#SBATCH --nodes=1
#SBATCH --ntasks=4
#SBATCH --ntasks-per-node=4
#
#SBATCH --time=00:15:00
#SBATCH --job-name=hw5prob3_4same
#
# --------------------- Change the items below here! ---------------------
#
#SBATCH --mail-user=shone.gk.renjan@ou.edu
#SBATCH --mail-type=ALL
#
#SBATCH --chdir=/home/oucspdn020/project_5_autograde/GeorgeKuttyRenjan_Shone_Project_5/Problem_3
#SBATCH --output=/home/oucspdn020/project_5_autograde/GeorgeKuttyRenjan_Shone_Project_5/Problem_3/P5-3_4same_%j_stdout.txt
#SBATCH --error=/home/oucspdn020/project_5_autograde/GeorgeKuttyRenjan_Shone_Project_5/Problem_3/P5-3_4same_%j_stderr.txt

#################################################

echo "Working directory:"
pwd
echo ""

module load intel/2022.2
module load OpenMPI/4.1.4-GCC-11.3.0

make

VECDIR=/home/oucspdn020/project_5_autograde/test_data/Vectors

mpirun -n 4 ./merge_sort_MPI 262144 "${VECDIR}/vec1_2^18.csv" result_4_same_18.csv time_4_same_18.csv

mpirun -n 4 ./merge_sort_MPI 524288 "${VECDIR}/vec1_2^19.csv" result_4_same_19.csv time_4_same_19.csv

mpirun -n 4 ./merge_sort_MPI 1048576 "${VECDIR}/vec1_2^20.csv" result_4_same_20.csv time_4_same_20.csv
