#pragma once
void LSD_decode_outall(int* u, int** paths_extend, float* y, int** G, int* A, int N, int L, int* n_paths);
void LSD_decode_outall_step(int* u, int** paths_extend, float* y, int** G, int* A, int N, int L, int* n_paths, int step);
void calc_npaths(int* A, int N, int* n_paths, int L);
bool judgeSame_append(int t, int* u, int* x, int** G, int N, int bit_append);
void mySort(float* arr, int* idx_sort, int N);