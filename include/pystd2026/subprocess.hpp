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

::pystd2026::Expected<CompletedProcess, int> run_subprocess(::pystd2026::ProcessParameters params);

} // namespace pystd2026
