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
};

struct ProcessOutput {
    ::pystd2026::Bytes stdout, stderr;
};

class Popen {
public:
    Popen();
    ~Popen();

    ::pystd2026::Optional<int> poll();

    int wait();

    ProcessOutput communicate(::pystd2026::Span<const char> input = {});

    void send_signal(int signal_id);

    void terminate();
    void kill();

    int returncode();

private:
    void wait_for_child();

    bool capture_stdout;
    bool capture_stderr;
    bool capture_stdin;

    bool child_waited_for = false;
    pid_t child_pid = -1;

    int stdin_fd = -1;
    int stdout_fd = -1;
    int stderr_fd = -1;
    int rc = -1;
};

::pystd2026::Expected<CompletedProcess, int> run_subprocess(::pystd2026::ProcessParameters params);

} // namespace pystd2026
