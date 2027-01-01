// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd2027/threading.hpp>
#include <pystd2027/thread_executor.hpp>
#include <pystd_testconfig.hpp>

int breakpoint_opportunity(int number) { return number; }

#define ASSERT_WITH(statement, message)                                                            \
    if(!(statement)) {                                                                             \
        printf("%s:%d %s\n", __FILE__, __LINE__, message);                                         \
        return breakpoint_opportunity(1);                                                          \
    }

#define ASSERT(statement) ASSERT_WITH((statement), "Check failed.");

#define TEST_START printf("Test: %s\n", __PRETTY_FUNCTION__)

int test_mutex() {
    TEST_START;

    pystd2027::Mutex m;

    ASSERT(m.try_lock());
    ASSERT(!m.try_lock());
    m.unlock();

    {
        pystd2027::LockGuard<pystd2027::Mutex> guard(m);
        ASSERT(!m.try_lock());
    }
    ASSERT(m.try_lock());
    m.unlock();
    return 0;
}

struct SharedState {
    int x{0};
    ::pystd2027::Mutex m;
};

class IncrementerThread : public pystd2027::ThreadInterface {
public:
    IncrementerThread(SharedState &c) : ctx{c} {}
    virtual ~IncrementerThread() = default;

    void *run() override {
        for(int i = 0; i < 1000; ++i) {
            pystd2027::LockGuard<pystd2027::Mutex> lg(ctx.m);
            ++ctx.x;
        }
        return nullptr;
    }

private:
    SharedState &ctx;
};

int test_thread() {
    TEST_START;
    SharedState ctx;

    {
        pystd2027::Thread th1(::pystd2027::move(
            ::pystd2027::unique_ptr<::pystd2027::ThreadInterface>(new IncrementerThread{ctx})));
        pystd2027::Thread th2(
            ::pystd2027::unique_ptr<::pystd2027::ThreadInterface>(new IncrementerThread{ctx}));
        pystd2027::Thread th3(
            ::pystd2027::unique_ptr<::pystd2027::ThreadInterface>(new IncrementerThread{ctx}));
        pystd2027::Thread th4(
            ::pystd2027::unique_ptr<::pystd2027::ThreadInterface>(new IncrementerThread{ctx}));
    }
    ASSERT(ctx.x == 4000);

    return 0;
}

int test_futures() {
    /*
    TEST_START;
    auto pair = ::pystd2027::Future::create_future_pair();

    // This does not actually test any behaviour yet, but
    // at least it should not leak memory.
    pair.p.set();
    pair.f.get();
*/
    return 0;
}

int test_futures2() {
    TEST_START;

    auto pair = ::pystd2027::Future<int>::create_future_pair();

    // This does not actually test any behaviour yet, but
    // at least it should not leak memory.
    int in_value = 3;
    pair.p.set(in_value);
    int out_value = pair.f.get();

    ASSERT(in_value == out_value);
    auto voidpair = ::pystd2027::Future<void>::create_future_pair();

    voidpair.p.set();
    voidpair.f.get();
    return 0;
}

int test_threading() {
    printf("Testing threading.\n");
    int failing_subtests = 0;
    failing_subtests += test_mutex();
    failing_subtests += test_thread();
    failing_subtests += test_futures();
    failing_subtests += test_futures2();
    return failing_subtests;
}

int main(int argc, char **argv) {
    int total_errors = 0;
    try {
        total_errors += test_threading();
    } catch(const pystd2027::PyException &e) {
        printf("Testing failed: %s\n", e.what().c_str());
        return 42;
    }

    if(total_errors) {
        printf("\n%d total errors.\n", total_errors);
    } else {
        printf("\nNo errors detected.\n");
    }
    return total_errors;
}
