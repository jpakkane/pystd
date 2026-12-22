// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd2026/subprocess.hpp>
#include <time.h>

void wait_one(::pystd2026::Vector<pystd2026::Popen> &running) {
    if(running.is_empty()) {
        return;
    }
    timespec delay;
    delay.tv_sec = 0;
    delay.tv_nsec = 100'000'000;
    while(true) {
        for(size_t i = 0; i < running.size(); ++i) {
            if(running[i].poll()) {
                running.remove_at(i);
                return;
            }
        }
        nanosleep(&delay, nullptr);
    }
}

void launch_one(::pystd2026::Vector<pystd2026::Popen> &running, int launch_id) {
    ::pystd2026::ProcessParameters params;
    char arg1[80];
    snprintf(arg1, 80, "%d", launch_id % 3);
    params.args.emplace_back("sleep");
    params.args.emplace_back(arg1);
    auto popen_o = ::pystd2026::launch_popen(params);
    running.push_back(::pystd2026::move(popen_o.value()));
}

int main(int, char **) {
    const int num_tasks = 100;
    const int num_cpus = 10;
    ::pystd2026::Vector<pystd2026::Popen> running;
    running.reserve(num_cpus);
    int launched = 0;
    while(launched < num_tasks) {
        wait_one(running);
        while(launched < num_tasks && running.size() < num_cpus) {
            launch_one(running, launched);
            ++launched;
            if(launched % 10 == 0) {
                printf("Launched %d processes.\n", launched);
            }
        }
    }

    // The destructor would do this automatically, but let's be explicit.
    for(auto &t : running) {
        t.wait();
    }
}
