// SPDX-License-Identifier: Apache-2.0 + LLVM exception
// Copyright 2025-2026 Jussi Pakkanen

// Include this to ensure that mixing pystd headers works.
#include <pystd2025/common.hpp>

#include <pystd2027/hashtable.hpp>
#include <pystd2027/variant.hpp>
#include <pystd2027/rotate.hpp>
#include <pystd2027/stablepartition.hpp>
#include <pystd2027/nth_element.hpp>
#include <pystd2027/tempfile.hpp>
#include <pystd2027/pathlib.hpp>
#include <pystd2027/fixedset.hpp>
#include <pystd2027/math_integer.hpp>
#include <pystd_testconfig.hpp>
#include <string.h>

namespace {

const char daikatana[] = "大刀";

}

struct CustomHashObject {
    pystd2027::CString str;
};

struct CustomHashObject2 {
    pystd2027::CString str;

    // Not a template.
    void feed_hash(pystd2027::HashFeedInterface &iface) const { str.feed_hash(iface); }
};

namespace pystd2027 {

// Template specialization to make hashing work for objects
// you can't edit.

template<typename Hasher> struct HashFeeder<Hasher, CustomHashObject> {
    void operator()(Hasher &h, const CustomHashObject &o) noexcept { o.str.feed_hash(h); }
};

} // namespace pystd2027

int breakpoint_opportunity(int number) { return number; }

#define ASSERT_WITH(statement, message)                                                            \
    if(!(statement)) {                                                                             \
        printf("%s:%d %s\n", __FILE__, __LINE__, message);                                         \
        return breakpoint_opportunity(1);                                                          \
    }

#define ASSERT(statement) ASSERT_WITH((statement), "Check failed.");

#define TEST_START printf("Test: %s\n", __PRETTY_FUNCTION__)

int test_cstring_strip() {
    TEST_START;
    pystd2027::CString input(" abc \t\n\r ");
    const pystd2027::CString correct("abc");
    pystd2027::CString all_whitespace(" ");

    ASSERT(input != correct);
    input.strip();
    ASSERT(input == correct);
    ASSERT(strlen(input.data()) == 3);

    all_whitespace.strip();
    ASSERT(all_whitespace.size() == 0);
    ASSERT(strlen(all_whitespace.data()) == 0);
    return 0;
}

int test_cstring_split() {
    TEST_START;
    pystd2027::CString source("  aa bb cc  ");
    auto parts = source.split();
    ASSERT(parts.size() == 3);
    ASSERT(parts[0] == "aa");
    ASSERT(parts[1] == "bb");
    ASSERT(parts[2] == "cc");
    return 0;
}

int test_cstring_splice() {
    TEST_START;
    pystd2027::CString text("This is short.");
    pystd2027::CString splice("not at all particularly ");
    pystd2027::CString result("This is not at all particularly short.");
    text.insert(8, splice.view());
    ASSERT(text == result);
    return 0;
}

int test_cstring_casing() {
    TEST_START;
    const pystd2027::CString START("heLlo!");
    const pystd2027::CString UPPER("HELLO!");
    const pystd2027::CString LOWER("hello!");

    auto str = START.upper();
    ASSERT(str == UPPER);

    str = str.lower();
    ASSERT(str == LOWER);
    return 0;
}

int test_cstringview_natural_order() {
    TEST_START;
    pystd2027::CStringView str1("abc");
    pystd2027::CStringView str2("def");

    pystd2027::CStringView num1("1");
    pystd2027::CStringView num2("2");

    pystd2027::CStringView zeronum1("01");
    pystd2027::CStringView zeronum2("02");

    ASSERT(str1.natural_order(str2) < 0);
    ASSERT(str1.natural_order(str1) == 0);
    ASSERT(str2.natural_order(str1) > 0);

    ASSERT(num1.natural_order(num2) < 0);
    // FIXME: maybe numbers with leading zeros should be sorted before ones without?
    ASSERT(num1.natural_order(zeronum1) == 0);
    ASSERT(num1.natural_order(zeronum2) < 0);
    ASSERT(zeronum1.natural_order(zeronum2) < 0);
    ASSERT(zeronum2.natural_order(zeronum1) > 0);
    ASSERT(zeronum2.natural_order(zeronum2) == 0);

    pystd2027::CStringView textnum1("abc10");
    pystd2027::CStringView textnum2("abc2");

    ASSERT(textnum1.natural_order(textnum2) > 0);
    ASSERT(textnum2.natural_order(textnum1) < 0);
    return 0;
}

int test_c_strings() {
    TEST_START;
    int failing_subtests = 0;
    failing_subtests += test_cstring_strip();
    failing_subtests += test_cstring_split();
    failing_subtests += test_cstring_splice();
    failing_subtests += test_cstring_casing();
    failing_subtests += test_cstringview_natural_order();
    return failing_subtests;
}

int test_fixed_c_string_basic() {
    TEST_START;
    pystd2027::FixedCString<16> empty;
    ASSERT(empty == "");
    ASSERT(empty != "abc");

    pystd2027::FixedCString<16> one("abc");
    pystd2027::FixedCString<16> two("def");

    ASSERT(one.size() == 3);
    ASSERT(one[1] == 'b');

    // There is no actual equality operator because GCC says it is not standards compliant
    // due to standardese shenanigans.
    ASSERT(one != two.view());

    two.pop_back();
    ASSERT(two == "de");
    ASSERT(two.size() == 2);
    ASSERT(!two.is_empty());
    two.pop_back();
    two.pop_back();
    ASSERT(two.is_empty());
    two = one;
    ASSERT(two == one.view());

    pystd2027::FixedCString<32> big;
    big = one;
    ASSERT(big == one.view());
    return 0;
}

int test_fixed_c_string_toobig() {
    TEST_START;
    pystd2027::FixedCString<8> small;
    bool exception_happened = false;
    try {
        small = "This is way too big for you to handle.";
    } catch(const pystd2027::PyException &) {
        exception_happened = true;
    }

    ASSERT(exception_happened);
    ASSERT(small.is_empty());
    return 0;
}

int test_fixed_c_strings() {
    TEST_START;
    int failing_subtests = 0;
    failing_subtests += test_fixed_c_string_basic();
    failing_subtests += test_fixed_c_string_toobig();
    return failing_subtests;
}

int test_u8string_simple() {
    TEST_START;
    pystd2027::U8String str("abc");
    ASSERT(str.size_bytes() == 3);
    ASSERT_WITH(strcmp("abc", str.c_str()) == 0, "String construction failed.");
    return 0;
}

int test_u8_iterator() {
    TEST_START;
    pystd2027::U8String ascii("abc");
    auto start = ascii.cbegin();
    auto end = ascii.cend();
    ASSERT_WITH(start != end, "Iterator construction fail.");
    ASSERT(*start == 'a');
    ++start;
    ASSERT(*start == 'b');
    start++;
    ASSERT(*start == 'c');
    ASSERT(start != end);
    ++start;
    ASSERT(start == end);
    return 0;
}

int test_u8_iterator_cjk() {
    TEST_START;
    pystd2027::U8String cjk(daikatana);
    auto it = cjk.cbegin();
    auto c1 = *it;
    ASSERT(c1 == 22823);
    ++it;
    auto c2 = *it;
    ASSERT(c2 == 20992);
    ++it;
    ASSERT(it == cjk.cend());
    return 0;
}

int test_u8_reverse_iterator() {
    TEST_START;
    pystd2027::U8String ascii("abc");
    ASSERT(ascii.size_bytes() == 3);
    auto start = ascii.crbegin();
    auto end = ascii.crend();
    ASSERT_WITH(start != end, "Iterator construction fail.");
    ASSERT(*start == 'c');
    ++start;
    ASSERT(*start == 'b');
    start++;
    ASSERT(*start == 'a');
    ASSERT(start != end);
    ++start;
    ASSERT(start == end);
    return 0;
}

int test_u8_reverse_iterator_cjk() {
    TEST_START;
    pystd2027::U8String cjk(daikatana);
    auto it = cjk.crbegin();
    auto c1 = *it;
    ASSERT(c1 == 20992);
    ++it;
    auto c2 = *it;
    ASSERT(c2 == 22823);
    ++it;
    ASSERT(it == cjk.crend());
    return 0;
}

int test_u8_split() {
    TEST_START;
    pystd2027::U8String source("  aa bb cc  ");
    auto parts = source.split_ascii();
    ASSERT(parts.size() == 3);
    ASSERT(parts[0] == "aa");
    ASSERT(parts[1] == "bb");
    ASSERT(parts[2] == "cc");
    return 0;
}

int test_u8_append() {
    TEST_START;
    pystd2027::U8String buf("aa");
    const pystd2027::U8String add("bb");

    buf += add;
    ASSERT(buf == "aabb");
    buf += buf;
    ASSERT(buf == "aabbaabb");
    return 0;
}

int test_u8_join() {
    TEST_START;
    pystd2027::U8String separator(", ");
    pystd2027::Vector<pystd2027::U8String> entries;
    entries.push_back(pystd2027::U8String("aa"));
    entries.push_back(pystd2027::U8String("bb"));
    entries.push_back(pystd2027::U8String("cc"));
    auto joined = separator.join(entries);
    ASSERT(joined == "aa, bb, cc");

    return 0;
}

int test_u8_splice() {
    TEST_START;
    pystd2027::U8String text(daikatana);
    pystd2027::U8String splice("a");
    pystd2027::U8String result("大a刀");
    auto loc = text.cbegin();
    ++loc;
    text.insert(loc, splice.view());
    ASSERT(text == result);
    return 0;
}

int test_u8_remove() {
    TEST_START;
    pystd2027::U8String text("大a刀");
    pystd2027::U8String splice("a");
    pystd2027::U8String result(daikatana);

    auto start = text.cbegin();
    ++start;
    auto end = start;
    ++end;

    pystd2027::U8StringView to_remove(start, end);
    text.remove(to_remove);
    ASSERT(text == result);
    return 0;
}

int test_u8_pop() {
    TEST_START;
    pystd2027::U8String text("ab大");
    pystd2027::U8String r1("b大");
    pystd2027::U8String r2("b");

    text.pop_front();
    ASSERT(text == r1);

    text.pop_back();
    ASSERT(text == r2);
    return 0;
}

int test_u8_casing() {
    TEST_START;
    const pystd2027::U8String START("Aa-åÄö.487/-");
    const pystd2027::U8String UPPER("AA-ÅÄÖ.487/-");
    const pystd2027::U8String LOWER("aa-åäö.487/-");

    pystd2027::U8String str = START.upper();
    ASSERT(str == UPPER);

    str = str.lower();
    ASSERT(str == LOWER);

    return 0;
}

int test_u8_invalid() {
    TEST_START;
    const unsigned char bad_utf8[4] = {'a', 0xe4, 'b', 0};
    ::pystd2027::U8String expected("a�b");
    auto parse_result = pystd2027::U8String::decode((const char *)bad_utf8, -1);
    ASSERT(parse_result.num_replacements == 1);
    ASSERT(parse_result.str == expected);

    return 0;
}

int test_u8_strings() {
    TEST_START;
    int failing_subtests = 0;
    failing_subtests += test_u8string_simple();
    failing_subtests += test_u8_iterator();
    failing_subtests += test_u8_iterator_cjk();
    failing_subtests += test_u8_reverse_iterator();
    failing_subtests += test_u8_reverse_iterator_cjk();
    failing_subtests += test_u8_split();
    failing_subtests += test_u8_append();
    failing_subtests += test_u8_join();
    failing_subtests += test_u8_splice();
    failing_subtests += test_u8_remove();
    failing_subtests += test_u8_pop();
    failing_subtests += test_u8_casing();
    failing_subtests += test_u8_invalid();
    return failing_subtests;
}

int test_optional() {
    TEST_START;
    pystd2027::Optional<uint64_t> empty;
    pystd2027::Optional<uint64_t> filled(666);

    ASSERT(!empty);
    ASSERT(filled);
    ASSERT(*filled == 666);

    empty = pystd2027::move(filled);

    ASSERT(empty);
    ASSERT(!filled);
    ASSERT(*empty == 666);

    filled = 86;
    ASSERT(*filled == 86);
    filled = 1024;
    ASSERT(*filled == 1024);
    return 0;
}

int test_span_basic() {
    TEST_START;
    const int BUFSIZE = 5;
    const int buf[BUFSIZE] = {0, 1, 2, 3, 4};
    pystd2027::Span<int> empty_span;
    pystd2027::Span<const int> basic_span(buf, BUFSIZE);

    ASSERT(empty_span.is_empty());
    ASSERT(!basic_span.is_empty());

    ASSERT(basic_span[1] == 1);
    bool exception_happened = false;
    try {
        const auto nope = basic_span[BUFSIZE];
        (void)nope;
    } catch(const pystd2027::PyException &) {
        exception_happened = true;
    }
    ASSERT(exception_happened);

    return 0;
}

int test_span_sub() {
    TEST_START;
    const int BUFSIZE = 5;
    const int buf[BUFSIZE] = {0, 1, 2, 3, 4};
    pystd2027::Span<const int> basic_span(buf, BUFSIZE);

    auto subspan = basic_span.subspan(1, 2);
    ASSERT(subspan.size() == 2);
    ASSERT(subspan[0] == 1);

    subspan = basic_span.subspan(2);
    ASSERT(subspan.size() == 3);
    ASSERT(subspan[0] == 2);

    subspan = basic_span.subspan(0, 0);
    ASSERT(subspan.is_empty());
    return 0;
}

int test_span_write() {
    TEST_START;
    const int BUFSIZE = 5;
    int buf[BUFSIZE] = {0, 1, 2, 3, 4};
    pystd2027::Span<int> basic_span(buf, BUFSIZE);

    basic_span[2] = 666;
    ASSERT(buf[2] == 666);
    return 0;
}

int test_span() {
    printf("Testing Span.\n");
    int failing_subtests = 0;
    failing_subtests += test_span_basic();
    failing_subtests += test_span_sub();
    failing_subtests += test_span_write();
    return failing_subtests;
}

int test_range1() {
    TEST_START;
    pystd2027::Range r(3);

    auto n = r.next();
    ASSERT(*n == 0);
    n = r.next();
    ASSERT(*n == 1);
    n = r.next();
    ASSERT(*n == 2);
    n = r.next();
    ASSERT(!n);
    return 0;
}

int test_range2() {
    TEST_START;
    pystd2027::Range r(10);
    pystd2027::Vector<int64_t> result;
    for(auto &value : pystd2027::LoopView(r)) {
        result.push_back(value);
    }
    ASSERT(result.size() == 10);
    return 0;
}

int test_range3() {
    TEST_START;
    pystd2027::Vector<int64_t> result;
    for(auto &value : pystd2027::Loopsume(pystd2027::Range(10))) {
        result.push_back(value);
    }
    ASSERT(result.size() == 10);
    return 0;
}

int test_range4() {
    TEST_START;
    pystd2027::Range r(10);
    pystd2027::Loopsume loop(pystd2027::move(r));
    for(auto [i, value] : pystd2027::EnumerateView(loop)) {
        ASSERT(i == (size_t)value);
    }
    return 0;
}

int test_vector_simple() {
    TEST_START;
    pystd2027::U8String text("abcabcabc");
    pystd2027::Vector<pystd2027::U8String> v;

    ASSERT(v.size() == 0);
    v.push_back(text);
    ASSERT(v.size() == 1);
    ASSERT(v[0] == text);
    v.pop_back();
    ASSERT(v.size() == 0);

    return 0;
}

int test_vector_uptr() {
    pystd2027::U8String text("abcabcabc");
    pystd2027::Vector<pystd2027::unique_ptr<pystd2027::U8String>> v;

    ASSERT(v.size() == 0);
    v.emplace_back(pystd2027::unique_ptr<pystd2027::U8String>(new pystd2027::U8String(text)));
    ASSERT(v.size() == 1);
    ASSERT(*v[0] == text);
    v.pop_back();
    ASSERT(v.size() == 0);

    return 0;
}

int test_vector() {
    printf("Testing Vector.\n");
    int failing_subtests = 0;
    failing_subtests += test_vector_simple();
    return failing_subtests;
}

int test_range() {
    printf("Testing Range.\n");
    int failing_subtests = 0;
    failing_subtests += test_range1();
    failing_subtests += test_range2();
    failing_subtests += test_range3();
    failing_subtests += test_range4();
    return failing_subtests;
}

int test_hash_computation() {
    const char *original_text = "For testing purposes only.";
    pystd2027::CString str(original_text);

    pystd2027::Hasher h;
    h.feed_hash(str);
    const auto string_hash_value = h.get_hash_value();

    ASSERT(string_hash_value != 0);

    auto strview = str.view();
    h.reset();
    h.feed_hash(strview);

    const auto view_hash_value = h.get_hash_value();
    ASSERT(string_hash_value == view_hash_value);

    auto zview = str.zview();
    h.reset();
    h.feed_hash(zview);
    const auto zview_hash_value = h.get_hash_value();
    ASSERT(string_hash_value == zview_hash_value);

    pystd2027::U8String u8string(original_text);
    h.reset();
    h.feed_hash(u8string);
    const auto u8string_hash_value = h.get_hash_value();

    ASSERT(string_hash_value == u8string_hash_value);

    auto u8view = u8string.view();
    h.reset();
    h.feed_hash(u8view);
    const auto u8view_hash_value = h.get_hash_value();
    ASSERT(string_hash_value == u8view_hash_value);

    return 0;
}

int test_custom_hash() {
    const char *original_text = "For testing purposes only.";
    pystd2027::CString str(original_text);

    pystd2027::Hasher h;
    h.feed_hash(str);
    const auto string_hash_value = h.get_hash_value();

    CustomHashObject co{str};
    h.reset();
    h.feed_hash(co);
    const auto custom_hash_value = h.get_hash_value();
    ASSERT(string_hash_value == custom_hash_value);

    CustomHashObject2 co2{str};
    h.reset();
    h.feed_hash(co2);
    const auto custom_hash_value2 = h.get_hash_value();
    ASSERT(string_hash_value == custom_hash_value2);

    return 0;
}

int test_hashmap() {
    TEST_START;
    pystd2027::HashMap<int, int> map;
    const int NUM_ENTRIES = 32;
    ASSERT(map.is_empty());
    for(int i = 0; i < NUM_ENTRIES; ++i) {
        ASSERT(map.lookup(i) == nullptr);
        map.insert(i, NUM_ENTRIES - i);
        // All other entries must remain the same.
        for(int j = 0; j <= i; ++j) {
            ASSERT(*map.lookup(j) == NUM_ENTRIES - j);
        }
        for(int j = i + 1; j < NUM_ENTRIES; ++j) {
            ASSERT(!map.lookup(j));
        }
    }
    ASSERT(map.size() == NUM_ENTRIES);

    for(int i = 0; i < NUM_ENTRIES; ++i) {
        auto *l = map.lookup(i);
        ASSERT(l);
        ASSERT(*l == NUM_ENTRIES - i);
        map.remove(i);
        ASSERT(map.lookup(i) == nullptr);
        for(int j = 0; j < i; ++j) {
            ASSERT(!map.lookup(j));
        }
        for(int j = i + 1; j < NUM_ENTRIES; ++j) {
            ASSERT(*map.lookup(j) == NUM_ENTRIES - j);
        }
    }
    ASSERT(map.is_empty());

    return 0;
}

int test_hashset() {
    TEST_START;
    pystd2027::HashSet<int> set;
    ASSERT(set.size() == 0);
    ASSERT(!set.contains(10));
    set.insert(10);
    ASSERT(set.size() == 1);
    ASSERT(set.contains(10));
    ASSERT(!set.contains(11));

    set.insert(10);
    ASSERT(set.size() == 1);
    ASSERT(set.contains(10));
    ASSERT(!set.contains(11));

    set.insert(11);
    ASSERT(set.size() == 2);
    ASSERT(set.contains(10));
    ASSERT(set.contains(11));

    set.remove(10);
    ASSERT(set.size() == 1);
    ASSERT(!set.contains(10));
    ASSERT(set.contains(11));

    set.remove(11);
    ASSERT(set.size() == 0);
    ASSERT(!set.contains(10));
    ASSERT(!set.contains(11));

    return 0;
}

int test_hashing() {
    int total_errors = 0;
    total_errors += test_hash_computation();
    total_errors += test_custom_hash();
    total_errors += test_hashmap();
    total_errors += test_hashset();
    return total_errors;
}

int test_fixed_set_simple() {
    ::pystd2027::FixedSet<int, 4> fset;
    ASSERT(fset.is_empty());
    ASSERT(!fset.is_full());

    fset.insert(0);
    ASSERT(!fset.is_empty());
    fset.insert(1);
    fset.insert(2);
    fset.insert(3);
    ASSERT(fset.is_full());
    ASSERT(!fset.try_insert(4));
    ASSERT(fset.try_insert(3));

    ASSERT(!fset.erase(66));

    ASSERT(fset.contains(2));
    ASSERT(fset.size() == 4);
    fset.erase(2);
    ASSERT(fset.size() == 3);
    ASSERT(fset.contains(0));
    ASSERT(fset.contains(1));
    ASSERT(fset.contains(3));

    fset.erase(3);
    fset.erase(0);
    fset.erase(1);

    ASSERT(fset.is_empty());

    ASSERT(!fset.erase(66));

    return 0;
}

int test_fixed_set() {
    int total_errors = 0;
    total_errors += test_fixed_set_simple();
    return total_errors;
}

int test_variant1() {
    TEST_START;
    pystd2027::Variant<int32_t, int64_t> v;

    ASSERT(v.contains<int32_t>());
    ASSERT(!v.contains<int64_t>());
    ASSERT(v.get<int32_t>() == 0);

    v.insert(int64_t(33));
    ASSERT(!v.contains<int32_t>());
    ASSERT(v.contains<int64_t>());

    ASSERT(v.get<int64_t>() == 33);
    return 0;
}

int test_variant2() {
    TEST_START;
    pystd2027::Variant<int32_t, int64_t> v1, v2;

    v1.insert(999);
    v2.insert(int64_t{6});

    ASSERT(v1.contains<int32_t>());
    ASSERT(v1.get<int32_t>() == 999);

    v1 = pystd2027::move(v2);

    ASSERT(v1.contains<int64_t>());
    ASSERT(v1.get<int64_t>() == 6);

    return 0;
}

int test_variant3() {
    TEST_START;
    pystd2027::Variant<int32_t, pystd2027::U8String> v1, v2;

    v1.insert(999);
    v2.insert(pystd2027::U8String("String"));
    ASSERT(v1.contains<int32_t>());
    ASSERT(v1.get<int32_t>() == 999);
    ASSERT(v2.contains<pystd2027::U8String>());
    ASSERT(v2.get<pystd2027::U8String>() == "String");

    v1 = pystd2027::move(v2);

    ASSERT(v1.contains<pystd2027::U8String>());
    ASSERT(v1.get<pystd2027::U8String>() == "String");

    return 0;
}

int test_variant4() {
    TEST_START;
    pystd2027::Variant<int32_t, pystd2027::U8String> v1(666);
    pystd2027::Variant<int32_t, pystd2027::U8String> v2(pystd2027::U8String("bob"));

    ASSERT(v1.contains<int32_t>());
    ASSERT(v1.get<int32_t>() == 666);

    ASSERT(v2.contains<pystd2027::U8String>());
    ASSERT(v2.get<pystd2027::U8String>() == "bob");

    return 0;
}

int test_variant5() {
    TEST_START;
    int32_t number = 666;
    pystd2027::Variant<int32_t, pystd2027::U8String> v1(number);
    pystd2027::Variant<int32_t, pystd2027::U8String> v2(pystd2027::U8String("bob"));

    ASSERT(v1.contains<int32_t>());
    ASSERT(v1.get<int32_t>() == number);

    ASSERT(v2.contains<pystd2027::U8String>());
    ASSERT(v2.get<pystd2027::U8String>() == "bob");

    v2 = 777;
    ASSERT(v2.contains<int32_t>());
    ASSERT(v2.get<int32_t>() == 777);

    return 0;
}

int test_variant() {
    printf("Testing variants.\n");
    int failing_subtests = 0;
    failing_subtests += test_variant1();
    failing_subtests += test_variant2();
    failing_subtests += test_variant3();
    failing_subtests += test_variant4();
    failing_subtests += test_variant5();
    return failing_subtests;
}

int test_format1() {
    TEST_START;
    auto str = pystd2027::cformat("Number is %d.", 86);
    ASSERT(str == "Number is 86.");
    return 0;
}

int test_format2() {
    TEST_START;
    pystd2027::CString output("prefix: ");

    pystd2027::format_append(output, "Number is %d.", 86);
    ASSERT(output == "prefix: Number is 86.");
    return 0;
}

int test_format() {
    printf("Testing format.\n");
    int failing_subtests = 0;
    failing_subtests += test_format1();
    failing_subtests += test_format2();
    return failing_subtests;
}

void sort_init(pystd2027::Vector<int> &buf) {
    buf.clear();
    buf.push_back(3);
    buf.push_back(2);
    buf.push_back(1);
    buf.push_back(0);
}

int test_rotate() {
    TEST_START;
    int arr1[10] = {7, 8, 9, 0, 1, 2, 3, 4, 5, 6};
    int arr2[10] = {4, 5, 6, 7, 8, 9, 0, 1, 2, 3};
    int arr3[10] = {5, 6, 7, 8, 9, 0, 1, 2, 3, 4};
    auto ppoint = pystd2027::rotate(arr1, arr1 + 3, arr1 + 10);

    ASSERT(*ppoint == 7);

    for(int i = 0; i < 10; ++i) {
        ASSERT(arr1[i] == i);
    }
    auto ppoint2 = pystd2027::rotate(arr2, arr2 + 6, arr2 + 10);

    ASSERT(*ppoint2 == 4);

    for(int i = 0; i < 10; ++i) {
        ASSERT(arr2[i] == i);
    }

    pystd2027::Span<int> sp3{arr3, 10};
    auto ppoint3 = pystd2027::rotate(sp3, 5);

    ASSERT(*ppoint3 == 5);

    for(int i = 0; i < 10; ++i) {
        ASSERT(arr3[i] == i);
    }

    return 0;
}

enum class ErrorCode : int32_t {
    NoError,
    DynamicError,
};

int test_fixedvector1() {
    TEST_START;
    pystd2027::FixedVector<int, 5> fv;
    fv.push_back(1);
    ASSERT(fv.size() == 1);
    ASSERT(!fv.is_full());
    fv.insert(0, 0);
    fv.push_back(3);
    fv.insert(3, 4);
    fv.insert(2, 2);
    ASSERT(fv.is_full());
    int i = 0;
    for(const auto &value : fv) {
        ASSERT(value == i);
        ++i;
    }

    ASSERT(!fv.try_push_back(42));
    ASSERT(fv.size() == 5);
    fv.pop_back();
    ASSERT(fv.size() == 4);
    fv.delete_at(0);
    ASSERT(fv.size() == 3);
    ASSERT(fv[0] == 1);
    ASSERT(fv[1] == 2);
    ASSERT(fv[2] == 3);

    fv.delete_at(1);
    ASSERT(fv.size() == 2);
    ASSERT(fv[0] == 1);
    ASSERT(fv[1] == 3);

    return 0;
}

int test_fixedvector() {
    printf("Testing FixedVector.\n");
    int failing_subtests = 0;
    failing_subtests += test_fixedvector1();
    return failing_subtests;
}

int test_partition1() {
    TEST_START;
    int buf[6] = {1, 3, 1, 3, 3, 1};
    auto midpoint = pystd2027::partition(buf, buf + 6, [](const int i) -> bool { return i < 2; });

    ASSERT(midpoint - buf == 3);
    ASSERT(buf[0] == 1);
    ASSERT(buf[1] == 1);
    ASSERT(buf[2] == 1);
    ASSERT(buf[3] == 3);
    ASSERT(buf[4] == 3);
    ASSERT(buf[5] == 3);
    return 0;
}

struct StableItem {
    bool is_true;
    size_t x;
};

int test_stable_partition() {
    TEST_START;
    pystd2027::Vector<StableItem> items;

    items.emplace_back(false, 5);
    items.emplace_back(true, 9);
    items.emplace_back(false, 4);
    items.emplace_back(false, 3);
    items.emplace_back(true, 8);
    items.emplace_back(false, 2);
    items.emplace_back(false, 1);
    items.emplace_back(true, 7);
    items.emplace_back(true, 6);
    items.emplace_back(false, 0);

    auto partition_point = pystd2027::stable_partition(
        items.begin(), items.end(), [](const StableItem &i) { return i.is_true; });
    for(auto it = items.begin(); it != partition_point; ++it) {
        ASSERT(it->is_true);
    }
    for(auto it = partition_point; it != items.end(); ++it) {
        ASSERT(!it->is_true);
    }
    for(size_t i = 0; i < items.size(); ++i) {
        ASSERT(items[i].x == items.size() - i - 1);
    }
    return 0;
}

int test_nth_element() {
    TEST_START;
    const size_t NUM_ENTRIES = 20;
    int table[NUM_ENTRIES] = {6, 2, 1, 9, 3, 16, 12, 11, 19, 13, 10, 14, 15, 17, 18, 0, 4, 5, 7, 8};

    int *begin = table;
    int *end = begin + NUM_ENTRIES;

    auto nth_point = pystd2027::nth_element(begin, end, 7);
    ASSERT(*nth_point == 7);
    for(auto it = begin; it != nth_point; ++it) {
        ASSERT(*it < *nth_point);
    }
    for(auto it = nth_point + 1; it != end; ++it) {
        ASSERT(*it > *nth_point);
    }
    return 0;
}

int test_algorithms() {
    printf("Testing sort.\n");
    int failing_subtests = 0;
    failing_subtests += test_rotate();
    failing_subtests += test_partition1();
    failing_subtests += test_stable_partition();
    failing_subtests += test_nth_element();
    return failing_subtests;
}

int test_uppercasing() {
    TEST_START;
    auto rc = pystd2027::uppercase_unicode('c');
    ASSERT(rc.codepoints[0] == 'C');
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::uppercase_unicode('C');
    ASSERT(rc.codepoints[0] == 'C');
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::uppercase_unicode(223); // ß
    ASSERT(rc.codepoints[0] == 'S');
    ASSERT(rc.codepoints[1] == 'S');
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::uppercase_unicode(958); // ξ
    ASSERT(rc.codepoints[0] == 926);        // Ξ
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::uppercase_unicode(33333);
    ASSERT(rc.codepoints[0] == 33333);
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    return 0;
}

int test_lowercasing() {
    TEST_START;
    auto rc = pystd2027::lowercase_unicode('C');
    ASSERT(rc.codepoints[0] == 'c');
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::lowercase_unicode('c');
    ASSERT(rc.codepoints[0] == 'c');
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::lowercase_unicode(304); // İ
    ASSERT(rc.codepoints[0] == 105);
    ASSERT(rc.codepoints[1] == 775);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::lowercase_unicode(926); // Ξ
    ASSERT(rc.codepoints[0] == 958);        // ξ
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    memset(&rc, 42, sizeof(rc));
    rc = pystd2027::lowercase_unicode(33333);
    ASSERT(rc.codepoints[0] == 33333);
    ASSERT(rc.codepoints[1] == 0);
    ASSERT(rc.codepoints[2] == 0);

    return 0;
}

int test_unicode() {
    printf("Testing partition.\n");
    int failing_subtests = 0;
    failing_subtests += test_uppercasing();
    failing_subtests += test_lowercasing();
    return failing_subtests;
}

int test_std_mixing() {
    printf("Testing mixing std versions.\n");
    int failing_subtests = 0;
    pystd2025::CString str1("abc");
    pystd2027::CString str2("abc");

    ASSERT(str1 == str2.c_str());
    return failing_subtests;
}

int test_tempfile_simple() {
    ::pystd2027::File tfile = ::pystd2027::TemporaryFile();
    ASSERT(tfile.tell() == 0);
    const char *s1 = "Hello";
    const char *s2 = ", world!";
    const char *s3 = "Hello, world!";

    tfile.write_bytes(s1, strlen(s1));
    ASSERT(tfile.tell() == strlen(s1));
    tfile.write_bytes(s2, strlen(s2));
    ASSERT(tfile.tell() == strlen(s1) + strlen(s2));

    tfile.seek(0, SEEK_SET);
    auto file_contents = tfile.read_bytes(strlen(s3));
    ASSERT(memcmp(file_contents.data(), s3, strlen(s3)) == 0);

    return 0;
}

int test_tempdir_simple() {
    pystd2027::Path tmp_dir;
    {
        pystd2027::TemporaryDirectory td;
        tmp_dir = td.get_path();
        ASSERT(tmp_dir.is_dir());
        auto testfile = tmp_dir / "filename.txt";
        testfile.write_bytes("hello", 5);
        ASSERT(testfile.is_file());
        auto testdir = tmp_dir / "directory_name";
        ASSERT(!testdir.is_dir());
        testdir.mkdir();
        ASSERT(testdir.is_dir());
    }
    ASSERT(!tmp_dir.is_dir());

    return 0;
}

int test_tempfile() {
    printf("Testing tempfile\n");

    int failing_subtests = 0;
    failing_subtests += test_tempfile_simple();
    failing_subtests += test_tempdir_simple();
    return failing_subtests;
}

int test_imath_simple() {
    ASSERT(::pystd2027::factorial(10).value() == 3628800);

    ASSERT(::pystd2027::gcd(1071, 462) == 21)

    ASSERT(::pystd2027::lcm(21, 6) == 42);

    ASSERT(::pystd2027::isqrt(25) == 5);

    return 0;
}

int test_imath() {
    printf("Testing tempfile\n");

    int failing_subtests = 0;
    failing_subtests += test_imath_simple();
    return failing_subtests;
}

int main(int argc, char **argv) {
    int total_errors = 0;
    try {
        total_errors += test_c_strings();
        total_errors += test_fixed_c_strings();
        total_errors += test_u8_strings();
        total_errors += test_optional();
        total_errors += test_span();
        total_errors += test_range();
        total_errors += test_vector();
        total_errors += test_hashing();
        total_errors += test_fixed_set();
        total_errors += test_variant();
        total_errors += test_format();
        total_errors += test_algorithms();
        total_errors += test_fixedvector();
        total_errors += test_unicode();
        total_errors += test_std_mixing();
        total_errors += test_tempfile();
        total_errors += test_imath();
    } catch(const pystd2027::PyException &e) {
        printf("Testing failed: %s\n", e.what().c_str());
        return 42;
    }

    if(total_errors) {
        printf("\n%d total errors.\n", total_errors);
    } else {
        printf("\nNo errors detected.\n");
    }
    return total_errors;
}
