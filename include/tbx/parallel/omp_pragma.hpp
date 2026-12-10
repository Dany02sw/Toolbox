#pragma once

// Emits an OpenMP pragma only when compiling with OpenMP enabled
// (_OPENMP is predefined by the compiler under -fopenmp / /openmp);
// expands to nothing otherwise, avoiding -Wunknown-pragmas.
#ifdef _OPENMP
    #define TBX_PRAGMA_OMP(...) _Pragma(#__VA_ARGS__)
#else
    #define TBX_PRAGMA_OMP(...)
#endif


namespace tbx::parallel {

    // Mirrors the _OPENMP check above, exposed as a usable constant.
    #ifdef _OPENMP
        inline constexpr bool kOmpEnabled = true;
    #else
        inline constexpr bool kOmpEnabled = false;
    #endif

} // namespace tbx::parallel
