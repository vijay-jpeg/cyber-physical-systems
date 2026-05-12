#define CATCH_CONFIG_MAIN  // This tells Catch to provide a main() - only do this once per test-runner!

#include "catch.hpp"
#include "src/groundSteeringRequestAlgorithm.hpp"


TEST_CASE("Test cases are set up correctly") {
    GsrAlgorithm gsr;
    REQUIRE(gsr.testPasser()); // Purely a placeholder until the algorithm starts being written.
}