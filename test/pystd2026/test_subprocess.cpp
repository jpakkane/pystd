// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd_testconfig.hpp>
#include <pystd2026/subprocess.hpp>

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

int test_subprocess_simple() {
    TEST_START;
    ::pystd2026::ProcessParameters params;
    params.args.push_back(::pystd2026::ZStringView("true"));

    auto rval = ::pystd2026::run_subprocess(::pystd2026::move(params));
    ASSERT(rval.has_value());
    auto &rc = rval.value();
    ASSERT(rc.returncode == 0);
    return 0;
}

int test_subprocess_simple2() {
    TEST_START;
    ::pystd2026::ProcessParameters params;
    params.args.push_back(::pystd2026::ZStringView("false"));

    auto rval = ::pystd2026::run_subprocess(::pystd2026::move(params));
    ASSERT(rval.has_value());
    auto &rc = rval.value();
    ASSERT(rc.returncode != 0);
    return 0;
}

int test_subprocesses() {
    printf("Testing running subprocesses.\n");
    int failing_subtests = 0;
    failing_subtests += test_subprocess_simple();
    failing_subtests += test_subprocess_simple2();
    return failing_subtests;
}

int test_popen_simple() {
    TEST_START;
    ::pystd2026::ProcessParameters params;
    params.args.push_back(::pystd2026::ZStringView("tee"));
    params.args.push_back(::pystd2026::ZStringView("/tmp/delete_me"));
    params.capture_stdin = true;
    params.capture_stdout = true;

    auto child_o = ::pystd2026::launch_popen(params);
    ASSERT(child_o);
    auto &child = child_o.value();
    const char *message = "this is some data entering the child process";
    const auto msg_len = strlen(message);
    ::pystd2026::Span<const char> data_in{message, msg_len};

    auto rc = child.communicate(data_in);

    ASSERT(rc.returncode == 0);
    ASSERT(rc.stderr.is_empty());
    ASSERT(rc.stdout.size() == msg_len);
    ASSERT(memcmp(message, rc.stdout.data(), msg_len) == 0);
    return 0;
}

int test_popen() {
    printf("Testing popen.\n");
    int failing_subtests = 0;
    failing_subtests += test_popen_simple();
    return failing_subtests;
}

int main(int argc, char **argv) {
    int total_errors = 0;
    try {
        total_errors += test_subprocesses();
        total_errors += test_popen();
    } catch(const pystd2026::PyException &e) {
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
