#include <cassert>
#include <chrono>
#include <iostream>
#include <omp.h>  
using namespace std;

#define N 250
#define R 10
#define store false
#define verify true
// #define store true
// #define verify false

// #define doSimple true
#define doSimple false
// #define doSum true
#define doSum false
#define doParallel true
// #define doParallel false


void printMatrix(int matrix[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      std::cout << matrix[i][j] << " ";
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

int A[N][N], B[N][N], C[N][N], expected[N][N];

void multiplyMatricesSerialSimple(int A[N][N], int B[N][N], int C[N][N]) {
  // Perform multiplication
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      for (int k = 0; k < N; k++) {
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }
}

void multiplyMatricesSerialSum(int A[N][N], int B[N][N], int C[N][N]) {
  // Perform multiplication
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      int sum = 0;
      for (int k = 0; k < N; k++) {
        sum += A[i][k] * B[k][j];
      }
      C[i][j] = sum;
    }
  }
}

void multiplyMatricesParallel(int A[N][N], int B[N][N], int C[N][N]) {
   #pragma omp parallel for collapse(2)
   // #pragma omp parallel for
   for (int i = 0; i < N; i++) {
     for (int j = 0; j < N; j++) {
       int sum = 0;
       for (int k = 0; k < N; k++) {
         sum += A[i][k] * B[k][j];
       }
       C[i][j] = sum;
     }
   }
}


bool verifyMatrix(int A[N][N], int expected[N][N]) {
  bool isValid = true;
  // verify the result
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (C[i][j] != expected[i][j]) {
        isValid = false;
        break;
      }
    }
  }
  return isValid;
}

void initializeMatrices(int A[N][N], int B[N][N]) {
  srand(42);
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      A[i][j] = rand() % R + 1;
      B[i][j] = rand() % R + 1;
    }
  }
}

int loadExpectedMatrix(int expected[N][N]) {
  // load the matrix from a file
  FILE *file = fopen("result.txt", "rb");
  if (file == nullptr) {
    std::cerr << "Error opening expected matrix file." << std::endl;
    return 1;
  }
  fread(expected, sizeof(int), N * N, file);
  fclose(file);
  return 0;
}

int main() {

  initializeMatrices(A, B);

  if constexpr (verify) {
    if (loadExpectedMatrix(expected)) {
      return 1;
    }
  }

  chrono::time_point<chrono::system_clock, chrono::system_clock::duration> start;
  chrono::time_point<chrono::system_clock, chrono::system_clock::duration> end;

  if constexpr (doSimple) {
    printf("Starting simple matrix multiplication...\n");
    start =
        std::chrono::high_resolution_clock::now();

    multiplyMatricesSerialSimple(A, B, C);

    end = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double> durationSimple = end - start;
    std::cout << "Simple matrix multiplication completed in " << durationSimple.count() << " seconds." << std::endl;

    if constexpr (store) {
      // we want to store the simple method result as we know it to be correct
      // write the result to a file
      FILE *file = fopen("result.txt", "wb");
      if (file == nullptr) {
        std::cerr << "Error opening file for writing." << std::endl;
        return 1;
      }
      fwrite(C, sizeof(int), N * N, file);
      fclose(file);
    }

    if constexpr (verify) {
      if (verifyMatrix(C, expected)) {
        std::cout << "Matrix multiplication result is valid." << std::endl;
      } else {
        std::cerr << "Matrix multiplication result is invalid!" << std::endl;
        return 1;
      }
    }
  }

  if constexpr (doSum) {
    printf("Starting sum matrix multiplication...\n");
    start = std::chrono::high_resolution_clock::now();

    multiplyMatricesSerialSum(A, B, C);

    end = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double> durationSum = end - start;
    std::cout << "Sum matrix multiplication completed in " << durationSum.count() << " seconds." << std::endl;

    if constexpr (verify) {
      if (verifyMatrix(C, expected)) {
        std::cout << "Sum matrix multiplication result is valid." << std::endl;
      } else {
        std::cerr << "Sum matrix multiplication result is invalid!" << std::endl;
        return 1;
      }
    }
  }

  if constexpr (doParallel) {
    printf("Starting parallel matrix multiplication...\n");
    start = std::chrono::high_resolution_clock::now();

    multiplyMatricesParallel(A, B, C);

    end = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double> durationParallel = end - start;
    std::cout << "Parallel matrix multiplication completed in " << durationParallel.count() << " seconds." << std::endl;

    if constexpr (verify) {
      if (verifyMatrix(C, expected)) {
        std::cout << "Parallel matrix multiplication result is valid." << std::endl;
      } else {
        std::cerr << "Parallel matrix multiplication result is invalid!" << std::endl;
        return 1;
      }
    }
  }

  return 0;
}
