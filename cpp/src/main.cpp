
#include <exception>
#include <toolbox/exceptions.hpp>
#include <toolbox/print.hpp>
#include <toolbox/math.hpp>
//#include <toolbox/profiler.hpp>

void foo() {
    throw toolbox::NotImplemented();
}

void doSomeOperations() noexcept {
    int j = 0;
    for(int i{0}; i < 1000; ++i) j = j + 1;
}

auto main() -> int {

    toolbox::print(
        "Testing print function with an integer ", 5,
        " and a real number ", 1.414,
        " as well as the frac function frac(22/7) = ", toolbox::frac<long double>(22, 7)
    );

    // toolbox::Profiler profiler;
    // profiler.measure("doSomeOperation", []() { doSomeOperations(); });
    // profiler.report();

    try {
        foo();
    } catch (const std::exception& except) {
        std::cerr << "Caught exception: " << except.what() << "\n"; // Todo: modify the print to use a general os operator
    }

    return 0;
}