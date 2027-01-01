// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2027 Jussi Pakkanen

#include <pystd2027/common.hpp>

namespace pystd2027 {

class BigInteger final {
public:
    BigInteger() noexcept;
    explicit BigInteger(uint64_t v) noexcept;
    explicit BigInteger(int64_t v) noexcept;

    BigInteger(BigInteger &&o) noexcept;
    BigInteger(const BigInteger &o) noexcept = default;

    BigInteger &operator=(BigInteger &&o) noexcept;

    bool from_string(::pystd2027::CStringView view);
    ::pystd2027::CString to_string() noexcept;

    operator bool() const;

    bool operator==(const BigInteger &o) const;

    void add(uint64_t value);
    void multiply(uint64_t value);

    ::pystd2027::Optional<uint64_t> nth(size_t i) const;

    void reserve(size_t num_u64);

    void left_shift_by(size_t u64_units);

private:
    bool is_zero() const;
    void assign_zero();

    void normalize();

    void add_at_location(uint64_t value, size_t shift_amount);
    ::pystd2027::Vector<uint64_t> data;
    bool nonnegative;
};

} // namespace pystd2027