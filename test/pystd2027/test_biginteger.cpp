// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2027 Jussi Pakkanen

#include <pystd_testconfig.hpp>
#include <pystd2027/biginteger.hpp>

namespace {

int breakpoint_opportunity(int number) { return number; }

} // namespace

#define ASSERT_WITH(statement, message)                                                            \
    if(!(statement)) {                                                                             \
        printf("%s:%d %s\n", __FILE__, __LINE__, message);                                         \
        return breakpoint_opportunity(1);                                                          \
    }

#define ASSERT(statement) ASSERT_WITH((statement), "Check failed.");

#define TEST_START printf("Test: %s\n", __PRETTY_FUNCTION__)

int test_bigint_basic() {
    TEST_START;

    ::pystd2027::BigInteger zero;
    ::pystd2027::BigInteger one(uint64_t{1});
    ::pystd2027::BigInteger one_two(uint64_t{1});
    ::pystd2027::BigInteger minus_one(int64_t{-1});

    ASSERT(!zero);
    ASSERT(one);

    ASSERT(zero != one)
    ASSERT(one_two == one)
    ASSERT(!(one == minus_one));

    return 0;
}

int test_bigint() {
    printf("Testing big integers.\n");
    int failing_subtests = 0;
    failing_subtests += test_bigint_basic();

    return failing_subtests;
}

int main(int argc, char **argv) {
    int total_errors = 0;
    try {
        total_errors += test_bigint();
    } catch(const pystd2027::PyException &e) {
        printf("Testing failed: %s\n", e.what().c_str());
        return 42;
    } catch(...) {
        printf("Testing failed due to unknown exception.\n");
        return 43;
    }

    if(total_errors) {
        printf("\n%d total errors.\n", total_errors);
    } else {
        printf("\nNo errors detected.\n");
    }
    return total_errors;
}
