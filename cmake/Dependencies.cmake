include_guard(GLOBAL)

# Aggregates the dependency-fetch macros under dependencies/. Only defines
# macros here — nothing is fetched until the consumer calls one explicitly.
include(dependencies/Catch2)
include(dependencies/GoogleBenchmark)
include(dependencies/Eigen)
include(dependencies/NlohmannJson)