//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TEST_COMPOUND_ASSIGNMENT_HPP
#define TEST_COMPOUND_ASSIGNMENT_HPP

// NDK r30's clang 21 crashes, rather than answering false, when asked for a compound assignment a set does not take.
#if defined(__ANDROID__) && defined(__clang__) && __clang_major__ < 22

#define TEST_CRASHES_REJECTING_COMPOUND_ASSIGNMENT

#endif

namespace test {

#ifdef TEST_CRASHES_REJECTING_COMPOUND_ASSIGNMENT

inline constexpr bool crashes_rejecting_compound_assignment = true;

#else

inline constexpr bool crashes_rejecting_compound_assignment = false;

#endif

} // namespace test

#endif // TEST_COMPOUND_ASSIGNMENT_HPP
