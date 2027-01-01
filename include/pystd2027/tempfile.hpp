// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#pragma once

#include <pystd2027/common.hpp>

namespace pystd2027 {

class Path;

::pystd2027::File TemporaryFile();

class TemporaryDirectory {
public:
    TemporaryDirectory();
    ~TemporaryDirectory();

    ::pystd2027::Path get_path() const;

private:
    CString directory;
};

} // namespace pystd2027
