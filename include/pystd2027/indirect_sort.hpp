// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2026 Jussi Pakkanen

#pragma once

#include <pystd2027/common.hpp>
#include <pystd2027/introsort.hpp>

namespace pystd2027 {

template<BasicIterator It, typename UnderlyingComparator> struct IndirectComparator {
    const It begin;
    const UnderlyingComparator &cmp;
    using ValueType = pystd2027::remove_reference_t<decltype(*begin)>;

    int compare(const size_t a, const size_t b) const noexcept {
        return cmp.compare(*(begin + a), *(begin + b));
    }

    bool equal(const size_t a, const size_t b) const noexcept {
        return cmp.equal(*(begin + a), *(begin + b));
    }
};

template<BasicIterator It, typename Comparator>
::pystd2027::Vector<size_t> indirect_sort(It begin, It end, const Comparator &cmp) {
    ::pystd2027::Vector<size_t> indices;
    const size_t data_size = end - begin;
    indices.reserve(data_size);
    for(size_t i = 0; i < data_size; ++i) {
        indices.push_back(i);
    }

    const IndirectComparator icmp{.begin = begin, .cmp = cmp};

    // Fixme, the underlying sort algorithm should be a parameter,
    // but I could not figure out how to make it work.
    ::pystd2027::introsort(indices.begin(), indices.end(), icmp);
    return indices;
}

template<BasicIterator It>::pystd2027::Vector<size_t> indirect_sort(It begin, It end) {
    using ValueType = ::pystd2027::remove_reference_t<decltype(*begin)>;
    return indirect_sort(begin, end, DefaultComparator<ValueType>{});
}

template<BasicIterator It, typename Comparator>
::pystd2027::Vector<size_t> indirect_stable_sort(It begin, It end, const Comparator &cmp) {
    auto indices = ::pystd2027::indirect_sort(begin, end, cmp);
    auto ibegin = indices.begin();
    auto iend = indices.end();
    auto i = ibegin;
    while(i != iend) {
        auto inext = i + 1;
        while(inext != iend && cmp.equal(*(begin + *i), *(begin + *inext))) {
            ++inext;
        }
        if(inext - i > 1) {
            ::pystd2027::introsort(i, inext);
        }
        i = inext;
    }
    return indices;
}

template<BasicIterator It>::pystd2027::Vector<size_t> indirect_stable_sort(It begin, It end) {
    using ValueType = ::pystd2027::remove_reference_t<decltype(*begin)>;
    return ::pystd2027::indirect_stable_sort(begin, end, DefaultComparator<ValueType>{});
}

} // namespace pystd2027
