// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#pragma once

#include <pystd2027/variant.hpp>

// FIXME, only for FileDescriptor
#include <pystd2027/pathlib.hpp>

namespace pystd2027 {

struct CompletedProcess {
    ::pystd2027::Bytes stdout, stderr;
    int returncode;
};

struct ProcessParameters {
    ::pystd2027::Vector<::pystd2027::ZStringView> args;
    bool shell = false;
    bool capture_stdin = false;
    bool capture_stdout = false;
    bool capture_stderr = false;
};

class Popen {
public:
    Popen() noexcept;
    Popen(Popen &&) noexcept;
    ~Popen();

    Popen &operator=(Popen &&o) noexcept;

    ::pystd2027::Optional<int> poll();

    int wait();

    CompletedProcess communicate(::pystd2027::Span<const char> input = {});

    void send_signal(int signal_id);

    void terminate();
    void kill();

    int returncode();

    // This should return optional<Popen> but
    // that is currently invalid according to the language spec.
    //
    // You should not call this yourself, use launch_popen() below.
    static bool launch_helper(Popen &default_initialized_object,
                              const ::pystd2027::ProcessParameters &params);

private:
    void wait_for_child();

    void swipe(::pystd2027::Popen &o) noexcept;

    bool capture_stdout;
    bool capture_stderr;
    bool capture_stdin;

    bool child_waited_for = true;
    pid_t child_pid = -1;

    ::pystd2027::FileDescriptor stdin_fd;
    ::pystd2027::FileDescriptor stdout_fd;
    ::pystd2027::FileDescriptor stderr_fd;
    int child_rc = -1;
};

::pystd2027::Optional<Popen> launch_popen(const ::pystd2027::ProcessParameters &params) noexcept;

::pystd2027::Expected<CompletedProcess, int>
run_subprocess(::pystd2027::ProcessParameters params) noexcept;

} // namespace pystd2027
