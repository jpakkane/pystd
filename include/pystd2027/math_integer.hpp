// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#pragma once

#include <pystd2027/common.hpp>

namespace pystd2027 {

// In practice these would require arbitrary precision
// integers.
//::pystd2027::Optional<size_t> comb(size_t n, size_t k);
//::pystd2027::Optional<size_t> perm(size_t n, size_t k);

::pystd2027::Optional<size_t> factorial(size_t n);

size_t isqrt(size_t n);

size_t gcd(size_t a, size_t b);

size_t lcm(size_t a, size_t b);

} // namespace pystd2027
