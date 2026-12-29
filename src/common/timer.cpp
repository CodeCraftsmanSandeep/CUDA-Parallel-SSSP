#include "sssp/timer.hpp"

#include <stdio.h>
#include <sys/time.h>

double rtClock() {
    struct timeval tp;
    const int status = gettimeofday(&tp, nullptr);
    if (status != 0) {
        printf("Error return from gettimeofday: %d", status);
    }
    return tp.tv_sec + tp.tv_usec * 1.0e-6;
}
