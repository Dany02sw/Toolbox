#pragma once

// Emits an OpenMP pragma only when compiling with OpenMP enabled
// (_OPENMP is predefined by the compiler under -fopenmp / /openmp);
// expands to nothing otherwise, avoiding -Wunknown-pragmas.
#ifdef _OPENMP
    #define TBX_PRAGMA_OMP(...) _Pragma(#__VA_ARGS__)
#else
    #define TBX_PRAGMA_OMP(...)
#endif
