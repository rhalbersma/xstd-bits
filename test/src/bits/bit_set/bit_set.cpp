//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/block_types.hpp>                       // all_block_types
#include <test/container/allocator.hpp>               // copy_propagating, ledger, ledger_allocator, propagating
#include <test/set/ascending.hpp>                     // yields_ascending_keys
#include <test/set/strong_index.hpp>                  // agrees_with_std_set_of_strong_indices, strong_index
#include <xstd/bits/bit_algorithm/bit_disjoint.hpp>   // bit_disjoint
#include <xstd/bits/bit_algorithm/bit_includes.hpp>   // bit_includes
#include <xstd/bits/bit_algorithm/bit_intersects.hpp> // bit_intersects
#include <xstd/bits/bit_set/hash.hpp>                 // IWYU pragma: keep; hash
#include <xstd/bits/bit_set/bit_fixed_set.hpp>        // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp>      // bit_key_mapping, bit_range_mapping
#include <xstd/bits/bit_set/bit_set.hpp>              // bit_set
#include <xstd/bits/bit_set/bit_set_view.hpp>         // bit_set_view
#include <xstd/bits/bit_set/detail/set_adaptor.hpp>   // set_adaptor
#include <xstd/bits/detail/bit_block_container.hpp>   // bit_block_container, set_bits_t
#include <xstd/bits/detail/ownership.hpp>             // owned_bits_t, storage
#include <boost/iterator/function_input_iterator.hpp> // make_function_input_iterator
#include <boost/test/unit_test.hpp>                   // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_THROW
#include <algorithm>                                  // equal, ranges::equal, ranges::set_difference, ranges::set_intersection, ranges::set_symmetric_difference, ranges::set_union
#include <array>                                      // array
#include <bitset>                                     // bitset
#include <compare>                                    // is_eq
#include <concepts>                                   // same_as
#include <cstddef>                                    // size_t
#include <cstdint>                                    // uint8_t
#include <format>                                     // format
#include <functional>                                 // greater, hash, less
#include <initializer_list>                           // initializer_list
#include <iterator>                                   // back_inserter, iter_value_t, ranges::distance, sentinel_for
#include <memory>                                     // allocator
#include <new>                                        // bad_alloc
#include <ranges>                                     // equal, filter, iota, reverse, to
#include <set>                                        // set
#include <span>                                       // dynamic_extent
#include <stdexcept>                                  // length_error
#include <type_traits>                                // is_constructible_v
#include <utility>                                    // move
#include <vector>                                     // vector

BOOST_AUTO_TEST_SUITE(BitSet)

using T = xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>;

// The flagship: the set reading over a heap of blocks, built on the set adaptor.
BOOST_AUTO_TEST_CASE(TheDynamicSetIsTheSetAdaptorOverAHeapOfBlocks)
{
        static_assert(std::derived_from<T, xstd::bits::detail::set_adaptor<xstd::bits::detail::set_bits_t<std::vector<std::uint8_t>>, xstd::bits::detail::storage::owned, T>>);
        static_assert(std::same_as<xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t, std::allocator<std::uint8_t>>, std::dynamic_extent, xstd::bit_key_mapping<std::size_t>, std::less<std::size_t>>, T>); // NOLINT(modernize-use-transparent-functors): the default comparator, spelled to reach the allocator
}

// [set.cons]'s allocator arguments, constructed rather than merely asked about in a requires-expression.
BOOST_AUTO_TEST_CASE(TheAllocatorConstructorsBuildWhatTheyName)
{
        using A         = T::allocator_type;
        auto const a    = A();
        auto const keys = std::array<std::size_t, 3>{1UZ, 3UZ, 5UZ};

        auto const x0 = T(a);
        BOOST_CHECK(x0.empty());

        auto const x1 = T(keys.begin(), keys.end(), a);
        BOOST_CHECK(std::ranges::equal(x1, keys));

        auto const x2 = T({1UZ, 3UZ, 5UZ}, a);
        BOOST_CHECK(x2 == x1);

        auto const x3 = T(x1, a);
        BOOST_CHECK(x3 == x1);

        auto y        = x1;
        auto const x4 = T(std::move(y), a);
        BOOST_CHECK(x4 == x1);

        BOOST_CHECK(x1.get_allocator() == a);
}

// A key is default-constructible, so the empty argument list is one of the lists emplace has to take.
BOOST_AUTO_TEST_CASE(TheEmptyArgumentListEmplacesTheZeroKey)
{
        auto s                    = T();
        auto const [it, inserted] = s.emplace();
        BOOST_CHECK(inserted);
        BOOST_CHECK_EQUAL(*it, 0UZ);
        BOOST_CHECK(s.contains(0UZ));

        auto const hinted = s.emplace_hint(s.begin());
        BOOST_CHECK_EQUAL(*hinted, 0UZ);
        BOOST_CHECK_EQUAL(s.size(), 1UZ);
}

// A key past the width grows the width: insert is the one operation a dynamic set cannot refuse.
BOOST_AUTO_TEST_CASE(InsertingPastTheWidthGrowsIt)
{
        auto s = T();
        BOOST_CHECK(s.empty());
        BOOST_CHECK_EQUAL(s.max_size(), xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>().max_size());

        auto const [where, inserted] = s.insert(100);
        BOOST_CHECK(inserted);
        BOOST_CHECK(*where == 100UZ);
        BOOST_CHECK(s.contains(100));
        BOOST_CHECK_EQUAL(s.size(), 1UZ);

        // Erasing never shrinks the width, and asking below or above it stays total.
        BOOST_CHECK_EQUAL(s.erase(100), 1UZ);
        BOOST_CHECK(not s.contains(100));
        BOOST_CHECK(not s.contains(1000));
        BOOST_CHECK(s.find(1000) == s.end()); // NOLINT(readability-container-contains)
}

// Built from a range as std::set is, iterated as std::set is, and ordered as std::set is.
BOOST_AUTO_TEST_CASE(ItIsBuiltAndOrderedLikeAStdSet)
{
        auto const s = std::views::iota(0UZ, 300UZ) | std::views::filter([](auto i) { return i % 7 == 0; }) | std::ranges::to<T>();
        auto const k = std::views::iota(0UZ, 300UZ) | std::views::filter([](auto i) { return i % 7 == 0; }) | std::ranges::to<std::set<std::size_t>>();
        BOOST_CHECK(std::ranges::equal(s, k));

        auto t = s;
        t.insert(1);
        BOOST_CHECK(t < s);
        BOOST_CHECK(xstd::ranges::bit_includes(t, s));
        BOOST_CHECK(xstd::ranges::bit_intersects(t, s));

        // The view over it refers into the owner's std::vector of blocks, as over every owner.
        auto const v = xstd::bit_set_view(t);
        BOOST_CHECK(*v.begin() == 0UZ);
        BOOST_CHECK_EQUAL(v.size(), t.size());
}

// The width is capacity, never value: two sets holding the same positions agree, whatever their widths.
BOOST_AUTO_TEST_CASE(TheWidthIsCapacityNotValue)
{
        auto const narrow = T({1, 3});
        auto wide         = T({1, 3});
        wide.insert(100);
        wide.erase(100);
        auto const digest = std::hash<T>();
        BOOST_CHECK(narrow == wide);
        BOOST_CHECK(std::is_eq(narrow <=> wide));
        BOOST_CHECK_EQUAL(digest(narrow), digest(wide));
        BOOST_CHECK(digest(narrow) != digest(T({1})));
        BOOST_CHECK(xstd::ranges::bit_includes(wide, narrow) and xstd::ranges::bit_includes(narrow, wide));
        BOOST_CHECK(xstd::ranges::bit_intersects(narrow, wide));
}

// The compound operators and predicates at two differing widths, against the answers over the elements.
BOOST_AUTO_TEST_CASE(TheSetOperationsIgnoreTheWidth)
{
        auto const a = T({1, 3, 200});
        auto const b = T({3, 5});
        BOOST_CHECK((a | b) == T({1, 3, 5, 200}));
        BOOST_CHECK((b | a) == T({1, 3, 5, 200}));
        BOOST_CHECK((a & b) == T({3}));
        BOOST_CHECK((b & a) == T({3}));
        BOOST_CHECK((a ^ b) == T({1, 5, 200}));
        BOOST_CHECK((b ^ a) == T({1, 5, 200}));
        BOOST_CHECK((a - b) == T({1, 200}));
        BOOST_CHECK((b - a) == T({5}));
        BOOST_CHECK(a < b);
        BOOST_CHECK(xstd::ranges::bit_includes(a | b, b) and not xstd::ranges::bit_includes(b, a | b));
        BOOST_CHECK(xstd::ranges::bit_intersects(a | b, b));
        BOOST_CHECK(not xstd::ranges::bit_includes(a, b) and not xstd::ranges::bit_includes(b, a));
        auto const both = a | b;
        BOOST_CHECK(xstd::ranges::bit_includes(both, b) and xstd::ranges::bit_includes(both, a) and not xstd::ranges::bit_includes(b, both));
        BOOST_CHECK(xstd::ranges::bit_disjoint(T({5}), a) and xstd::ranges::bit_disjoint(a, T({5})));
}

// Each operator keeps the count over operands of any two widths, an empty one among them, as std::set's algorithms do.
BOOST_AUTO_TEST_CASE(TheSetOperatorsKeepTheCountAtUnequalWidths)
{
        auto const multiples = [](std::size_t step, std::size_t width) -> std::set<std::size_t> {
                return std::views::iota(0UZ, width) | std::views::filter([=](std::size_t k) -> bool { return k % step == 0UZ; }) | std::ranges::to<std::set>();
        };
        for (auto const n : {0UZ, 1UZ, 64UZ, 65UZ, 200UZ, 1000UZ}) {
                for (auto const m : {0UZ, 1UZ, 64UZ, 65UZ, 200UZ, 1000UZ}) {
                        auto const x = multiples(2UZ, n);
                        auto const y = multiples(3UZ, m);
                        auto const a = xstd::bit_set(std::from_range, x);
                        auto const b = xstd::bit_set(std::from_range, y);

                        auto const agrees = [&](xstd::bit_set const& actual, auto algorithm) -> bool {
                                auto expected = std::vector<std::size_t>();
                                algorithm(x, y, std::back_inserter(expected));
                                return actual.size() == expected.size() and std::ranges::equal(actual, expected);
                        };
                        BOOST_CHECK(agrees(a | b, std::ranges::set_union));
                        BOOST_CHECK(agrees(a & b, std::ranges::set_intersection));
                        BOOST_CHECK(agrees(a ^ b, std::ranges::set_symmetric_difference));
                        BOOST_CHECK(agrees(a - b, std::ranges::set_difference));
                }
        }
}

// The shifts translate: left grows the width to hold the result, right empties past it, neither preconditioned.
BOOST_AUTO_TEST_CASE(TheShiftsTranslateWhateverTheWidth)
{
        auto const b = T({3, 5});
        BOOST_CHECK((b << 300) == T({303, 305}));
        BOOST_CHECK((b >> 4) == T({1}));
        BOOST_CHECK((b >> 300).empty());
        BOOST_CHECK((T() << 3).empty());
}

// A width that can grow keeps its key count beside the blocks, and a view over the set writes it as the owner does.
BOOST_AUTO_TEST_CASE(TheKeyCountIsKeptThroughEveryHandle)
{
        static_assert(xstd::bits::detail::owned_bits_t<T>::has_stored_count);
        static_assert(not xstd::bits::detail::owned_bits_t<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 200>>::has_stored_count);

        auto s = T({1, 3, 200});
        BOOST_CHECK_EQUAL(s.size(), 3UZ);
        auto const v = xstd::bit_set_view(s);
        static_cast<void>(v.insert(7));
        static_cast<void>(v.erase(1));
        BOOST_CHECK_EQUAL(s.size(), 3UZ);
        v |= xstd::bit_set_view(s);
        v -= xstd::bit_set_view(s);
        BOOST_CHECK(s.empty() and v.empty());
        s.insert_range(std::views::iota(10UZ, 40UZ));
        BOOST_CHECK_EQUAL(s.size(), 30UZ);
        s <<= 100;
        s >>= 120;
        BOOST_CHECK_EQUAL(s.size(), 20UZ);
}

// The largest key a growing set holds is no length error: inserting it fails, if it fails, for want of memory alone.
BOOST_AUTO_TEST_CASE(TheLargestKeyFailsOnlyForWantOfMemory)
{
        using S     = xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t, test::container::propagating<std::uint8_t>>>;
        auto book   = test::container::ledger();
        auto s      = S(test::container::ledger_allocator<S>(book));
        book.budget = 0;
        BOOST_CHECK_THROW(s.insert(s.max_size() - 1UZ), std::bad_alloc);
        BOOST_CHECK_THROW(s.insert(s.max_size()), std::length_error);
        book.budget = -1;
        BOOST_CHECK(s.empty());
}

// A copy refused under an allocator that propagates on copy alone leaves the set empty, its key count with it.
BOOST_AUTO_TEST_CASE(ARefusedCopyLeavesTheKeyCountWithTheBlocks)
{
        using S           = xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t, test::container::copy_propagating<std::uint8_t>>>;
        auto book         = test::container::ledger();
        auto x            = S({3}, test::container::ledger_allocator<S>(book, 0));
        auto const source = S({3, 500, 999}, test::container::ledger_allocator<S>(book, 1));
        book.budget       = 0;
        BOOST_CHECK_THROW(x = source, std::bad_alloc);
        book.budget = -1;
        BOOST_CHECK(x.empty() and std::ranges::distance(x) == 0);
}

// Ascending keys, whatever the insertion order: what makes this a set rather than a bag of positions.
BOOST_AUTO_TEST_CASE(ItYieldsAscendingKeys)
{
        auto c = T();
        test::set::yields_ascending_keys(c); // empty is trivially ascending

        // Inserted high to low and across block boundaries, so the ascending answer is the container's doing.
        for (auto const key : {70UZ, 64UZ, 63UZ, 9UZ, 1UZ, 0UZ}) {
                c.insert(key);
        }
        test::set::yields_ascending_keys(c);
}

// A run-time width has neither std::bitset conversion: a growing set has no single N to mean.
BOOST_AUTO_TEST_CASE(AStdBitsetIsNoConversionAtARunTimeWidth)
{
        static_assert(not std::is_constructible_v<xstd::bit_set, std::bitset<64>>);
        static_assert(not std::is_constructible_v<std::bitset<64>, xstd::bit_set>);
}

// std::set's guides: the block from the allocator where one is given, std::size_t where none is.
BOOST_AUTO_TEST_CASE(ItDeducesAsStdSetDoes)
{
        auto const keys  = std::vector<std::size_t>{3, 1, 4};
        auto const alloc = std::allocator<std::uint8_t>();

        auto const a = xstd::basic_bit_set(keys.begin(), keys.end());
        static_assert(std::same_as<decltype(a), xstd::bit_set const>);
        auto const b = xstd::basic_bit_set(keys.begin(), keys.end(), alloc);
        static_assert(std::same_as<decltype(b), xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>> const>);
        auto const c = xstd::basic_bit_set(std::from_range, keys);
        static_assert(std::same_as<decltype(c), xstd::bit_set const>);
        auto const d = xstd::basic_bit_set(std::from_range, keys, alloc);
        static_assert(std::same_as<decltype(d), xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>> const>);
        auto const e = xstd::basic_bit_set({3UZ, 1UZ, 4UZ});
        static_assert(std::same_as<decltype(e), xstd::bit_set const>);
        auto const f = xstd::basic_bit_set({3UZ, 1UZ, 4UZ}, alloc);
        static_assert(std::same_as<decltype(f), xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>> const>);
        auto const g = xstd::basic_bit_set(b, alloc);
        static_assert(std::same_as<decltype(g), xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>> const>);

        BOOST_CHECK(a == c and c == e);
        BOOST_CHECK(std::ranges::equal(b, a) and std::ranges::equal(d, a) and std::ranges::equal(f, a) and g == b);
}

// Boost's function_input_iterator has no default constructor, so no sentinel_for, yet std::set takes it.
BOOST_AUTO_TEST_CASE(ItTakesACpp17InputIteratorPairAsStdSetDoes)
{
        auto multiples_of_three = [k = 0UZ] mutable -> std::size_t { return 3UZ * k++; };
        auto const first        = boost::make_function_input_iterator(multiples_of_three, 0);
        auto const last         = boost::make_function_input_iterator(multiples_of_three, 4);
        static_assert(not std::sentinel_for<decltype(first), decltype(first)>);

        auto s = xstd::basic_bit_set(first, last);
        static_assert(std::same_as<decltype(s), xstd::bit_set>);
        BOOST_CHECK(s == (xstd::bit_set{0UZ, 3UZ, 6UZ, 9UZ}));

        auto ones = [] -> std::size_t { return 1UZ; };
        s.insert(boost::make_function_input_iterator(ones, 0), boost::make_function_input_iterator(ones, 2));
        BOOST_CHECK(s == (xstd::bit_set{0UZ, 1UZ, 3UZ, 6UZ, 9UZ}));

        auto const t = xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>(boost::make_function_input_iterator(ones, 0), boost::make_function_input_iterator(ones, 1), std::allocator<std::uint8_t>());
        BOOST_CHECK(std::ranges::equal(t, std::array{1UZ}));
        auto const u = xstd::bit_fixed_set<8>(boost::make_function_input_iterator(ones, 0), boost::make_function_input_iterator(ones, 1));
        BOOST_CHECK(std::ranges::equal(u, std::array{1UZ}));
}

// A strong index keys the set through bit_key_mapping, and the set answers as std::set<strong_index> does.
BOOST_AUTO_TEST_CASE(AStrongIndexKeysItAsStdSetIsKeyed)
{
        using X = xstd::basic_bit_set<test::set::strong_index, std::vector<std::uint8_t>>;
        static_assert(std::same_as<X::key_type, test::set::strong_index>);
        static_assert(std::same_as<X::value_type, test::set::strong_index>);
        static_assert(std::same_as<X::key_mapping_type, xstd::bit_key_mapping<test::set::strong_index>>);
        static_assert(std::same_as<std::iter_value_t<X::iterator>, test::set::strong_index>);
        static_assert(not std::is_constructible_v<X, std::initializer_list<std::size_t>>);

        test::set::agrees_with_std_set_of_strong_indices<X>({}, 0UZ, 20UZ);
        test::set::agrees_with_std_set_of_strong_indices<X>({0UZ, 7UZ, 8UZ, 19UZ}, 0UZ, 20UZ);
        test::set::agrees_with_std_set_of_strong_indices<X>({3UZ, 5UZ, 300UZ}, 0UZ, 310UZ);
}

// One key at a time through the operators: a union makes room for a key past the last block, a difference needs none.
BOOST_AUTO_TEST_CASE(TheOneKeyOperatorsTakeAKeyPastTheLastBlock)
{
        using X          = xstd::basic_bit_set<test::set::strong_index, std::vector<std::uint8_t>>;
        auto const near  = test::set::strong_index{.value = 3UZ};
        auto const lower = test::set::strong_index{.value = 5UZ};
        auto const far   = test::set::strong_index{.value = 300UZ};

        auto x = X();
        x |= near;
        x |= lower;
        x |= far;
        BOOST_CHECK(std::ranges::equal(x, std::array{near, lower, far}));
        x -= far;
        x -= far;
        x -= lower;
        BOOST_CHECK(std::ranges::equal(x, std::array{near}));
}

// Any unsigned key, narrower or wider than std::size_t, keys the set as std::set<Key> is keyed, in either direction.
BOOST_AUTO_TEST_CASE_TEMPLATE(AnUnsignedKeyKeysItAsStdSetIsKeyed, Key, test::all_block_types)
{
        using X = xstd::basic_bit_set<Key, std::vector<std::uint8_t>>;
        using Y = xstd::basic_bit_set<Key, std::vector<std::uint8_t>, std::dynamic_extent, xstd::bit_key_mapping<Key>, std::greater<>>;
        static_assert(std::same_as<typename X::key_type, Key>);
        static_assert(std::same_as<std::iter_value_t<typename X::iterator>, Key>);

        auto const keys  = std::vector<Key>{Key(200), Key(0), Key(7), Key(8), Key(3)};
        auto const model = std::set<Key>(keys.begin(), keys.end());
        auto x           = X(std::from_range, keys);
        BOOST_CHECK(std::ranges::equal(x, model));
        BOOST_CHECK(std::ranges::equal(Y(std::from_range, keys), model | std::views::reverse));
        BOOST_CHECK((x | std::ranges::to<std::set<Key>>()) == model);

        for (auto const i : std::views::iota(0UZ, 210UZ)) {
                auto const k = static_cast<Key>(i);
                BOOST_CHECK_EQUAL(x.contains(k), model.contains(k));
                BOOST_CHECK_EQUAL(x.lower_bound(k) == x.end(), model.lower_bound(k) == model.end());
                BOOST_CHECK(x.lower_bound(k) == x.end() or *x.lower_bound(k) == *model.lower_bound(k));
        }

        auto m = model;
        BOOST_CHECK_EQUAL(x.insert(Key(9)).second, m.insert(Key(9)).second);
        BOOST_CHECK_EQUAL(x.erase(Key(7)), m.erase(Key(7)));
        BOOST_CHECK_EQUAL(x.erase(Key(7)), m.erase(Key(7)));
        BOOST_CHECK(std::ranges::equal(x, m));
}

// A signed key through an offset keys a fixed set as std::set<int> is keyed, negative keys first, in either direction.
BOOST_AUTO_TEST_CASE(ASignedKeyThroughAnOffsetKeysItAsStdSetIsKeyed)
{
        using mapping = xstd::bit_range_mapping<int, -50, 100UZ>;
        using X       = xstd::basic_bit_fixed_set<int, std::uint64_t, 100, mapping>;
        using Y       = xstd::basic_bit_fixed_set<int, std::uint64_t, 100, mapping, std::greater<>>;
        static_assert(std::same_as<X::key_type, int>);
        static_assert(std::same_as<std::iter_value_t<X::iterator>, int>);

        auto const keys  = std::vector<int>{49, -50, 0, -1, 7, -13};
        auto const model = std::set<int>(keys.begin(), keys.end());
        auto x           = X(std::from_range, keys);
        BOOST_CHECK(std::ranges::equal(x, model));
        BOOST_CHECK(std::ranges::equal(Y(std::from_range, keys), model | std::views::reverse));
        BOOST_CHECK(x.front() == -50 and x.back() == 49);

        for (auto const k : std::views::iota(-50, 50)) {
                BOOST_CHECK_EQUAL(x.contains(k), model.contains(k));
                BOOST_CHECK_EQUAL(x.lower_bound(k) == x.end(), model.lower_bound(k) == model.end());
                BOOST_CHECK(x.lower_bound(k) == x.end() or *x.lower_bound(k) == *model.lower_bound(k));
        }

        auto m = model;
        BOOST_CHECK_EQUAL(x.insert(-2).second, m.insert(-2).second);
        BOOST_CHECK_EQUAL(x.erase(-13), m.erase(-13));
        BOOST_CHECK(std::ranges::equal(x, m));
        BOOST_CHECK_EQUAL(std::format("{}", x), "{-50, -2, -1, 0, 7, 49}");
}

BOOST_AUTO_TEST_SUITE_END()
