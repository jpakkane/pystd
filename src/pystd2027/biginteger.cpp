// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2027 Jussi Pakkanen

#include <pystd2027/biginteger.hpp>

namespace pystd2027 {

BigInteger::BigInteger() noexcept { data.push_back(0); }

BigInteger::BigInteger(uint64_t v) noexcept { data.push_back(v); }

BigInteger::BigInteger(int64_t v) noexcept {
    if(v < 0) {
        nonnegative = false;
        data.push_back(-v); // FIXME, does this work for - neg max?
    } else {
        nonnegative = true;
        data.push_back(v);
    }
}

BigInteger::operator bool() const { return !is_zero(); }

bool BigInteger::is_zero() const {
    if(data.is_empty()) {
        return true;
    }
    if(data.size() == 1 && data[0] == 0) {
        return true;
    }
    return false;
}

bool BigInteger::operator==(const BigInteger &o) const {
    if(data.size() != o.data.size()) {
        return false;
    }
    if(is_zero()) {
        if(o.is_zero()) {
            return true;
        }
        return false;
    }
    if(nonnegative != o.nonnegative) {
        return false;
    }
    for(size_t i = 0; i < data.size(); ++i) {
        if(data[i] != o.data[i]) {
            return false;
        }
    }
    return true;
}

} // namespace pystd2027
