// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#include <pystd2026/math_integer.hpp>
#include <math.h>

namespace pystd2026 {

//::pystd2026::Optional<size_t> comb(size_t n, size_t k) { return {}; }

::pystd2026::Optional<size_t> factorial(size_t n) {
    if(n == 0) {
        return 0;
    }
    size_t cumulative = 1;
    size_t previous_cumulative = 1;
    for(size_t i = 2; i <= n; ++i) {
        cumulative *= i;
        if(previous_cumulative >= cumulative || cumulative == 0) {
            // Integer overflow
            return {};
        }
        previous_cumulative = cumulative;
    }
    return cumulative;
}

size_t isqrt(size_t n) {
    // Cheater McCheaterface
    return (size_t)(sqrt((double)n));
}

size_t gcd(size_t a, size_t b) {
    if(a == b) {
        return a;
    }
    if(a == 0) {
        return b;
    }
    if(b == 0) {
        return a;
    }
    while(true) {
        if(b > a) {
            ::pystd2026::swap(a, b);
        }
        const size_t times = a / b;
        const size_t c = a - times * b;
        if(c == 0) {
            return b;
        }
        b = a;
        a = c;
    }
}

size_t lcm(size_t a, size_t b) {
    if(a == 0 || b == 0) {
        return 0;
    }
    const auto divisor = ::pystd2026::gcd(a, b);
    return b * (a / divisor);
}

//::pystd2026::Optional<size_t> perm(size_t n, size_t k) { return {}; }

} // namespace pystd2026
