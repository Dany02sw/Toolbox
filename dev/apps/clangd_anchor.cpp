// Catch2-free TU, excluded from the default build target.
// Only purpose: give clangd a plain compile command for include/,
// instead of falling back to a Catch2-linked test target.
#include <tbx/io/output/detail/array_descriptor.hpp>
int main() {}
