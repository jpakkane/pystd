// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#pragma once

#include <pystd2026/variant.hpp>

// FIXME, only for FileDescriptor
#include <pystd2026/pathlib.hpp>

namespace pystd2026 {

struct CompletedProcess {
    ::pystd2026::Bytes stdout, stderr;
    int returncode;
};

struct ProcessParameters {
    ::pystd2026::Vector<::pystd2026::ZStringView> args;
    bool shell = false;
    bool capture_stdin = false;
    bool capture_stdout = false;
    bool capture_stderr = false;
};

class Popen {
public:
    Popen() noexcept;
    Popen(Popen &&) noexcept = default;
    ~Popen();

    // FIXME, incorrect, just here to get things started.
    Popen &operator=(Popen &&o) noexcept = default;

    ::pystd2026::Optional<int> poll();

    int wait();

    CompletedProcess communicate(::pystd2026::Span<const char> input = {});

    void send_signal(int signal_id);

    void terminate();
    void kill();

    int returncode();

    // This should return optional<Popen> but
    // that is currently invalid according to the language spec.
    //
    // You should not call this yourself, use launch_popen() below.
    static bool launch_helper(Popen &default_initialized_object,
                              const ::pystd2026::ProcessParameters &params);

private:
    void wait_for_child();

    bool capture_stdout;
    bool capture_stderr;
    bool capture_stdin;

    bool child_waited_for = false;
    pid_t child_pid = -1;

    ::pystd2026::FileDescriptor stdin_fd;
    ::pystd2026::FileDescriptor stdout_fd;
    ::pystd2026::FileDescriptor stderr_fd;
    int child_rc = -1;
};

::pystd2026::Optional<Popen> launch_popen(const ::pystd2026::ProcessParameters &params) noexcept;

::pystd2026::Expected<CompletedProcess, int>
run_subprocess(::pystd2026::ProcessParameters params) noexcept;

} // namespace pystd2026
