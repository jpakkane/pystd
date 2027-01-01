// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#pragma once

#include <pystd2027/nth_element.hpp>
#include <pystd2027/introsort.hpp>

namespace pystd2027 {

template<BasicIterator It, typename Comparator>
It partial_sort(It begin, It end, size_t nth, const Comparator &cmp) {
    auto ppoint = ::pystd2027::nth_element(begin, end, nth, cmp);
    ::pystd2027::introsort(begin, ppoint, cmp);
    return ppoint;
}

template<BasicIterator It> It partial_sort(It begin, It end, size_t nth) {
    using ValueType = ::pystd2027::remove_reference_t<decltype(*begin)>;
    return ::pystd2027::partial_sort(begin, end, nth, DefaultComparator<ValueType>{});
}

} // namespace pystd2027
