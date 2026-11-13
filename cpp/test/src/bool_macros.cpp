#include <tbx/io/print.hpp>

int main() {
    #if TBX_TEST_VARIABLE
        tbx::io::print("Active!");
    #else
        tbx::io::print("Not active!");
    #endif
}