#pragma once

#include <cuda_runtime.h>
#include <stdio.h>
#include <stdlib.h>

#define cudaCheckError(code)                                                   \
    do {                                                                       \
        if ((code) != cudaSuccess) {                                           \
            fprintf(stderr, "CUDA failure %s:%d: '%s'\n", __FILE__, __LINE__,  \
                    cudaGetErrorString(code));                                 \
        }                                                                      \
    } while (0)
