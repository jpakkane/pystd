// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2027 Jussi Pakkanen

#include <pystd2027/biginteger.hpp>
#include <pystd2027/rotate.hpp>

namespace pystd2027 {

namespace {

void split_integer(uint64_t value, uint64_t &high, uint64_t &low) {
    high = value >> 32;
    low = value & 0xFFFFFFFF;
}

} // namespace

BigInteger::BigInteger() noexcept { assign_zero(); }

BigInteger::BigInteger(uint64_t v) noexcept {
    data.push_back(v);
    nonnegative = true;
}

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

BigInteger::BigInteger(BigInteger &&o) noexcept {
    data = ::pystd2027::move(o.data);
    nonnegative = o.nonnegative;
    o.assign_zero();
}

BigInteger &BigInteger::operator=(BigInteger &&o) noexcept {
    if(this != &o) {
        data = ::pystd2027::move(o.data);
        nonnegative = o.nonnegative;
        o.assign_zero();
    }
    return *this;
}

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

bool BigInteger::from_string(::pystd2027::CStringView view) {
    BigInteger counter;
    if(view.is_empty()) {
        return false;
    }
    // FIXME, validate minus and plus characters and the like.
    for(size_t i = view.size() - 1; i < view.size(); --i) {
        const auto curchar = view[i];
        if(curchar < '0' || curchar > '9') {
            return false;
        }
        const uint64_t v = curchar - '0';
        counter.multiply(10);
        if(v != 0) {
            counter.add(v);
        }
    }
    *this = ::pystd2027::move(counter);
    return true;
}

void BigInteger::reserve(size_t num_u64) { data.reserve(num_u64); }

::pystd2027::CString BigInteger::to_string() noexcept {
    fprintf(stderr, "Not implemented yet.\n");
    abort();
}

void BigInteger::assign_zero() {
    data.clear();
    data.push_back(0);
    nonnegative = true;
}

void BigInteger::add(uint64_t value) { add_at_location(value, 0); }

void BigInteger::multiply(uint64_t value) {
    uint64_t multiplier_low;
    uint64_t multiplier_high;
    if(value == 0) {
        assign_zero();
    }
    if(value == 1) {
        return;
    }
    split_integer(value, multiplier_high, multiplier_low);
    BigInteger counter;
    counter.reserve(data.size() + 1);
    for(size_t i = 0; i < data.size(); ++i) {
        uint64_t current = data[i];
        uint64_t current_high, current_low;
        split_integer(current, current_high, current_low);
        counter.add_at_location(current_low * multiplier_low, i);
        counter.add_at_location(current_high * multiplier_high, i + 1);

        // cross terms straddle over two underlying values
        const uint64_t straddle1 = multiplier_high * current_low;
        const uint64_t straddle2 = multiplier_low * current_high;

        uint64_t straddle1_lo, straddle1_hi, straddle2_lo, straddle2_hi;
        split_integer(straddle1, straddle1_hi, straddle1_lo);
        split_integer(straddle2, straddle2_hi, straddle2_lo);
        counter.add_at_location(straddle1_lo << 32, i);
        counter.add_at_location(straddle2_lo << 32, i);
        counter.add_at_location(straddle1_hi, i + 1);
        counter.add_at_location(straddle2_hi, i + 1);
    }
    counter.normalize();
    *this = ::pystd2027::move(counter);
}

void BigInteger::normalize() {
    while(data.size() > 1 && data.back() == '0') {
        data.pop_back();
    }
}

void BigInteger::add_at_location(uint64_t value, size_t shift_amount) {
    if(value == 0) {
        return;
    }
    while(data.size() < shift_amount) {
        data.push_back(0);
    }
    const auto old_value = data[shift_amount];
    const auto new_value = old_value + value;

    data[shift_amount] = new_value;
    if(new_value < value || new_value < old_value) {
        add_at_location(1, shift_amount + 1);
    }
}

::pystd2027::Optional<uint64_t> BigInteger::nth(size_t i) const {
    if(i >= data.size()) {
        return {};
    }
    return data[i];
}

void BigInteger::left_shift_by(size_t u64_units) {
    const size_t num_entries = data.size();
    for(size_t i = 0; i < u64_units; ++i) {
        data.push_back(0);
    }
    ::pystd2027::rotate(data.begin(), data.begin() + num_entries, data.end());
}

} // namespace pystd2027
