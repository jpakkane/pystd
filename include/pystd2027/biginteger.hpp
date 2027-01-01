// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2027 Jussi Pakkanen

#include <pystd2027/common.hpp>

namespace pystd2027 {

class BigInteger final {
public:
    BigInteger() noexcept;
    explicit BigInteger(uint64_t v) noexcept;
    explicit BigInteger(int64_t v) noexcept;

    BigInteger(BigInteger &&o) noexcept = default;

    BigInteger &operator=(BigInteger &&o) noexcept = default;

    bool from_string(::pystd2027::CStringView view);
    ::pystd2027::CString to_string() noexcept;

    operator bool() const;

    bool operator==(const BigInteger &o) const;

private:
    bool is_zero() const;

    ::pystd2027::Vector<uint64_t> data;
    bool nonnegative = true;
};

} // namespace pystd2027