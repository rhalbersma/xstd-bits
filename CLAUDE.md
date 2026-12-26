# CLAUDE.md

[CONTRIBUTING.md](CONTRIBUTING.md) is the authority on what a PR must pass, and
[`.clang-format`](.clang-format) on where the code sits on the page. This file is the authority on
how the code reads, which no gate checks. Code satisfies all three; nothing here licenses a
clang-format diff.

<!-- cpp-ci: begin comments -->
## Comments

What follows is about explanatory prose in hand-written C++. A license header, an `#endif` naming
its guard, the note saying what an `#include` was needed for, and a tool directive — `NOLINT`,
`IWYU pragma`, `GCOVR_EXCL_LINE`, `clang-format off` — are none of them prose, and none of them
bound by these rules. Other file types use their own comment syntax and are not covered at all.

- **One line each.** A comment is a single `//` line. Never continue it onto a second. A note that
  will not fit is carrying something that belongs in a name, a type, or a document; put it there
  rather than wrapping it across lines.
- **120 columns, indentation included.** This is a limit on a line that *is* a comment.
  `.clang-format` sets `ColumnLimit: 0` and will not wrap for you, so this is yours to hold. Code
  lines have no such limit and routinely run past it, and a comment trailing one inherits the room
  the code took: what is measured is the comment's own line, never the statement it annotates.
- **Self-contained.** Name no file in this repository, no issue or pull request, and no other
  comment — not design.md, not "as above", not "which X already records". A reader who has only the
  lines in front of them must be able to act on it. A standard clause, a paper number or another
  fixed outside citation is not a reference of that kind: it names the authority for a constraint
  the code cannot otherwise justify, and it stays valid wherever the line ends up.
- **Prefer a name.** Rename the variable, extract the function, or tighten the type before reaching
  for prose. The best comment is the one a good name made unnecessary.
- **Declarative, and about the code as it stands.** Say what the code does, not what it used to do
  or why it changed: no "used to", "no longer", "once answered", "now that X is gone". A reader
  cannot see the version you are contrasting with. History is in the commit logs.

Shorten to the claim the code cannot make for itself. A measurement, a standard citation or a
rejected alternative earns its line when it says why this code is the way it is; the reasoning that
led there belongs in a document or in the commit that made the change.
<!-- cpp-ci: end comments -->

## Include order

Three groups, in this order, with no blank line between them: this project's own `<xstd/...>`
headers, then third-party ones such as `<boost/...>` and `<absl/...>`, then the standard library.
Alphabetical by path within each group, so `<cstddef>` precedes `<functional>`, and
`<xstd/bits/detail/contiguous_bit_array.hpp>` precedes `<xstd/bits/detail/ownership.hpp>`.

`.clang-format` sets `SortIncludes: Never`, so nothing enforces this and nothing will reorder for
you. A file that already deviates is a file to fix, not the convention speaking.

**An umbrella header is the exception.** Where every include carries `IWYU pragma: export`, the
file publishes a surface rather than naming what it needs, and its order is the one a reader
should meet it in: a macro before what expands it, a type before the functions returning it, and
whatever grouping the comments mark. Alphabetizing that throws away the argument it was making.
An umbrella over the counterparts of one standard header follows that header's synopsis: a section
per subclause it mirrors, titled by the synopsis's own comment or the subclause's stable name, as
`// [comparisons], comparisons`, and its entries in the synopsis's order. A name with no counterpart
sits beside its nearest kin, and the title says so. Elsewhere, where no dependency orders a run of
peers, they are alphabetical.

A trailing `//` names what each include is for, and that comment, an `IWYU pragma` and a `NOLINT`
belong to the line rather than to the position: move the whole line or none of it. Reordering
changes which header is found first, so build and test afterwards rather than trusting that only
whitespace moved.

<!-- cpp-ci: begin trailing-return-types -->
## Trailing return types

Every function starts with `auto`. No leading return types, `main` included, which is
`auto main() -> int`. Constructors, destructors, conversion operators and deduction guides have no
return type of their own to write and are exempt.

Where the type is written it goes after the parameter list, never before it. Leaving it to
deduction is allowed, and is the better choice where the return statement states the type more
exactly than a written one would.

Where the arrow goes depends on what follows it.

**Same line**, for a declaration with no compound-statement body — `= default` and `= delete`
included — and for every lambda:

```cpp
[[nodiscard]] friend auto operator==(T const&, T const&) -> bool = default;
auto operator=(T const&) -> T& = delete;
for_each_block(n, len, [&](std::size_t pos, block_type mask) -> void { block_at(pos, ones, mask); });
```

**Indented new line**, in a function definition, where a body follows:

```cpp
[[nodiscard]] constexpr auto offset() const noexcept
        -> std::size_t
{
        return m_offset;
}
```
<!-- cpp-ci: end trailing-return-types -->

## Template declarations

A template declaration is followed by a blank line before whatever comes next, as a definition is. The
`template<...>` head and the declaration it introduces read as one unit, and the next declaration starts another:

```cpp
template<bit_block_container_type OtherBits, storage OtherStore, class OtherDerived, class OtherKey, class OtherKeyTraits, class OtherCompare>
friend class set_adaptor;

friend class basic_reference<Value>;
```

`.clang-format` cannot insert this line, so it is yours to keep.

## Size parameters

A template's size parameter is one letter, and the letter is its unit: `N` counts bits, `K` counts blocks, and `E` is
an extent, which may be `std::dynamic_extent`. So `basic_bit_array<Block, N>` is `N` bits wide, and its guide from
`std::array<Block, K>` deduces `K` blocks of them. A second count of the same unit takes the next letter, as a
constructor's `M` beside `N`. A type parameter names what it holds, `Block` for one block, `Blocks` for a range of
them and `Bits` for either, and takes `Other…` where an enclosing template already has the name. A type
transformation's parameter names what it takes, `Owner` for the owning container whose block or width it changes.

<!-- cpp-ci: begin one-order -->
## One order for a type's parts

A class's data members, its constructor's parameters and its accessors come in one order. A reader who has met one
meets the others in the same sequence, and the constructor's initializer list then follows its parameter list line
for line, in the declaration order `-Wreorder` already holds it to:

```cpp
class node
{
        State m_state;
        std::optional<Action> m_action;
        node const* m_parent = nullptr;
        // ...

public:
        constexpr node(State s, Action a, node const& parent);
        [[nodiscard]] constexpr auto state() const noexcept -> State const&;
        [[nodiscard]] constexpr auto action() const noexcept -> std::optional<Action> const&;
        [[nodiscard]] constexpr auto parent() const noexcept -> node const*;
};
```

A member that no parameter sets, as a ply counted from the parent, keeps its place among the members, and a parameter
with no member of its own, as a step cost added into a running total, comes after those that have one.
<!-- cpp-ci: end one-order -->

<!-- cpp-ci: begin language-already-says -->
## What the language already says

Do not write out what a declaration already has.

`constexpr` is not written on a **defaulted or deleted** member. The standard admits it there only
where the function would have been implicitly `constexpr` anyway, so it never carries information.

```cpp
[[nodiscard]] friend auto operator==(T const&, T const&) -> bool = default;
auto operator=(T const&) -> T& = delete;
```

`noexcept` is not written on a **defaulted** member either. Its exception specification is deduced from
what the definition calls, and a guarantee worth having is asserted in a test, which proves the deduced
answer rather than imposing one that a throwing member would turn into `std::terminate`.

```cpp
[[nodiscard]] T() = default;
static_assert(std::is_nothrow_default_constructible_v<T>);
```

The exception is a member over a dependency that throws nothing without declaring so, such as
`std::vector`'s `==` or `boost::container::static_vector`'s `swap`. There the deduced answer is wrong,
so the right one is written, and a comment names the dependency.

**Equality is defaulted.** An owner keeps its value in one canonical form, so that memberwise `==` is its equality, and
the compiler's code for it is not second-guessed for speed. `==` is written out only where no default can answer: a
view over blocks it does not own, two different types, an elementwise `==` that returns an array, or a compiler that
crashes on the default, which a comment names.

A **lambda** is implicitly `constexpr` when it is eligible, so that is not written either. It is also
not implicitly `noexcept`: `static_assert(!noexcept(plain(1)))` holds for a lambda with nothing
written on it. Write `noexcept` on a lambda where it is wanted, and keep it where it is already
there.
<!-- cpp-ci: end language-already-says -->

## Loops

A counted loop tests with `<`, never `!=`: an index that overshoots its bound stops rather than runs on. Where
it costs nothing, it is not written as a counter at all.

**Ascending by one** is a range over `iota`, and a closed bound is written as the half-open one it is:

```cpp
for (auto const i : std::views::iota(0UZ, n)) { /* ... */ }
for (auto const i : std::views::iota(lo, hi + 1UZ)) { /* ... */ }
```

A loop that only repeats marks its unread counter `[[maybe_unused]]`, as `-Wunused-variable` asks.

**Strided** stays a raw loop. `views::stride` must never step past the end, so each increment computes
`min(stride, end - current)`, which GCC keeps in the loop and Clang keeps as two `cmov`s that stop it unrolling:

```cpp
for (auto k = 0UZ; k < n; k += digits) { /* ... */ }
```

**Descending** runs from `hi - 1` down to `lo` over `N = hi - lo` indices, and lets unsigned wraparound end it:
one step below `lo`, `i - lo` wraps to the maximum and the `<` test fails. It needs `lo <= hi`, and with `lo == 0`
it is the plain countdown. It runs zero times when `N == 0`.

```cpp
for (auto i = N - 1UZ; i < N; --i) { /* ... */ }
for (auto i = hi - 1UZ, N = hi - lo; i - lo < N; --i) { /* ... */ }
```

`views::reverse` over `iota` compiles to the same loop at `-O2`, but to 2.5–3.7× the code at `-O0` and in constant
evaluation, so it is not used. The wraparound is defined behaviour; only Clang's opt-in `-fsanitize=integer`
reports it. MSVC's `/analyze` does report it as C6293 in code outside a template, and CI fails on that: there,
walk backward with an algorithm such as `std::ranges::copy_backward` rather than suppress the warning.

Iterator loops (`first != last`) and searches that stop at a sentinel such as `npos` are not counted loops, and
compare as their types allow. A loop whose test carries a second condition stays raw.

## Growth

Storage grows only through its own `resize`, `push_back` or `append`, so the storage's growth policy picks the
capacity. The library has no growth factor of its own: a factor written here would sit beside the one `std::vector`
already has, and on MSVC disagree with it.

No `reserve` of a computed size inside an operation a caller can repeat. `reserve` allocates exactly what it is
asked for, so a `reserve(size() + count)` per call never leaves room for the next call, and every call that needs
another block reallocates and copies all of them. Correct in isolation, it fails only in a loop: `append_range`
once made 157 allocations for ten thousand one-bit appends, where `std::vector`'s makes 15. Where room must be made
before anything is written, as for a no-effects guarantee, resize to the new width and back:

```cpp
auto const width = size();
m_bits.resize(total); // the storage's own growth, or its refusal before anything is written
m_bits.resize(width);
```

One `reserve` before filling to a size known up front is fine, and so is the public `reserve` member, which
forwards the caller's own request as `std::vector`'s does. An allocation-counting test holds each growth path to
O(log n) allocations over n repetitions.

## `detail` is exposition-only

What sits in a `detail` namespace plays the part the standard gives an exposition-only name: it is specified by
the code that uses it, and no user spells it. Follow the standard's practice with it, and go no further.

- **No public header opens a `detail` namespace.** Machinery goes in a header under a `detail/` directory, and the
  public header includes it. `test/CMakeLists.txt` fails configuration on a public header that does otherwise.
- **A `detail` name may appear wherever the standard puts an exposition-only one:** as a base class, in a member's
  body, on the right-hand side of a concept, in a deduction guide, and in a constraint. `subrange` is constrained on
  *`convertible-to-non-slicing`*, `vector`'s `from_range` constructor on *`container-compatible-range`*, and
  `span`'s deduction guide returns through *`maybe-static-ext`*.
- **A default template argument is public where a user may set a later parameter,** since that spells every one
  before it: `less<Key>`, `char_traits<charT>`, `allocator<T>`, `dynamic_extent`. The standard's one exception,
  `basic_simd`'s *`native-abi<T>`*, sits on the last parameter, which users reach through the `simd<T, N>` alias.
- **A constraint becomes a public concept when users have a reason to name it**, as `bit_convertible_to` names what
  `bit_convert` takes. A public concept carries semantics: do not promote one to keep a `detail` name out of a
  signature, and do not merge two to save a name.

## Blocks are xstd-ints' business

xstd-ints owns every operation on an integer and on a range of whole blocks read as one wide integer: `<bit>`'s
counts, shifts, rotations, reversals and permutations, in `xstd::` for one block and in `xstd::ranges::` for a range.
xstd-bits gives the standard library's interfaces over bit-packed containers, iterators and algorithms, and builds
them on those operations rather than beside them. A loop over blocks that computes what an xstd-ints function
computes is a duplicate: call the function, or make the xstd-ints one fast and call that.

A window of bits splits into three: a head up to the first block boundary, a middle of whole blocks, and a tail.
The head and tail are one block each, masked, and take the `xstd::` form; the middle is a `subspan` and takes the
`xstd::ranges::` form; what remains is glue, the positions, lengths and masks that join them. A rename is glue too,
as `find_first` over `xstd::ranges::countr_zero`.

On a block, call the `xstd::` form, never the `std::` one: `std::popcount` and its kin take only the standard unsigned
types, while a block may be `unsigned __int128`, a `_BitInt` or Boost's and Abseil's 128-bit types.

A storage of one or two blocks known at compile time may keep an arm of its own where the range form does not compile
to the same instructions; such an arm is measured, not assumed.

## Push implementation down, pull interface up

A definition lives at the lowest folder that every user of it can reach, and a public header is a front over
it. The folders under `include/xstd/bits/` stack in three kinds:

- **The shared `detail/` is the bottom.** It holds every definition more than one folder needs: the block kernels,
  the storage, the readings' adaptors, and the definitions behind the foundation names such as `bit_blocks`,
  `bit_blocks_extent_v` and `from_blocks`. It includes no public xstd-bits header.
- **The layers above it are fronts.** `bit_concepts/`, `bit_type_traits/`, `bit_ranges/` and `bit_utility/`, then
  `bit/`, `bit_iterator/`, `bit_algorithm/` and `bit_functional/`: each public header re-exports what `detail/`
  defines, or builds on the layers below it, and never on one above.
- **The container families are the top,** one folder each, and no family includes another: delete any of them and
  every other still builds. Where two families share a template, as `bit_vector` and `bit_inplace_vector` share
  `basic_bit_vector`, the template is in `detail/` and each family's header is a front over it, carrying only what
  is that family's own, such as its alias. `ext/` builds on whichever family it extends.

Two rules make every header deletable on its own, and every folder too:

- **A public header is a leaf.** Only an umbrella or `ext/` includes it. The library's own headers include the
  definition under `detail/` instead, in the shared one where another folder needs it and in the folder's own where
  only its neighbours do, as `bit_enum_set` builds on `bit_set/detail/bit_fixed_set.hpp`, not on the public header.
- **A folder's own `detail/` is private to it.** What a second folder needs moves to the shared `detail/`.

cpp-ci's layering action, in the Audit workflow and `tools/ci-local.sh audit`, checks all of it from the `#include`
lines, with each folder's kind in `tools/layering.toml`, and fails on a folder that file does not classify, so a new
folder says which kind it is before it lands. A public header keeps its path when its definition moves down: users
include the front, and the front stays where it was.

## Tests: Murphy, not Machiavelli

Easy to use and hard to misuse holds in the tests too. Test a concept, and any other functionality, against the
cases users will meet and the pitfalls they will fall into, never against a construction built to break a clause.

- **Existing types only:** the standard library's, Boost's, Abseil's, and those of this library and its sibling xstd
  libraries. A test defines no type merely to satisfy or violate a concept.
- **Positives are real models:** the types users will pass, such as `bit_flag_mapping<std::byte>` for
  `bit_mask_mapping`.
- **Negatives are the mistakes users will make:** a near-miss a reader would expect to qualify, such as
  `bit_flag_mapping<std::byte>` keyed by `std::uint8_t`, the same bits under another type. A type that is plainly
  not one, such as `int`, proves nothing and is left out.
- **An unexpected clause names its pitfall.** A clause in a concept or a function's constraint that a reader would
  not expect carries a one-line comment naming the real-world mistake it guards against, and a near-miss test shows
  an existing type it turns away. Where no existing type makes that mistake, the definition alone states the clause.

A fixture that runs a component over a user-shaped argument such as `test::set::strong_index` and its
`offset_mapping` probes no concept, and stays.

## Where tests live

Everything that checks the code lives under `test/`: the unit tests in `test/src/`, whose `bits/` mirrors
`include/xstd/bits/` and whose `spec/` follows the standard's clauses, their shared helpers in `test/include/`, and each
suite with a CMake option or a workflow of its own in a directory beside them, as `test/consumer/`, `test/fuzz/` and
`test/hardened/` are. A new suite goes there too, never at the top level. What measures or demonstrates rather than
passes or fails, as `benchmark/` and `examples/` do, stays outside. `changes.yml` counts a path under `test/` as built,
so a suite that no compiler ladder builds is listed there as unbuilt, as `test/fuzz/` is, or each change to it runs the
full matrix.

## The relation table

The reference's relation table, in `doc/reference/index.md`, relates every public entity to the working draft, a row
per entity or family. Its rules are the same across the xstd libraries, so that a reader of one table can read the
others:

- **Clause first.** The Counterpart cell leads with the clause of the draft that specifies the counterpart, as
  `[[set]](https://eel.is/c++draft/set)`, then says only how the entity extends or generalizes it. The clause already
  names the standard facility, so the cell does not name it again. Several clauses go in the draft's order.
- **The draft's order.** Rows follow the draft's numbering of their leading clause, as eel.is shows it, and the names
  within a row follow the draft's order of their counterparts: `bit_all_of`, `bit_any_of`, `bit_none_of`, not the
  alphabet. A row with no counterpart sits beside its nearest kin, citing the kin's clause where one is shared, and
  its names are alphabetical.
- **One clause for a family.** Where a family's counterparts share a tight parent subclause, it is cited once, as
  `[alg.set.operations]` and `[numarray]` are. The algorithms split by the sections their umbrella cites.
- **Permission is no counterpart.** A clause cited only as a license, such as `[namespace.std]` for a `formatter`
  specialization, stays in the description and decides nothing about the row's place.
- **Customization is new.** A standard-named type generalizes its counterpart; the `basic_` templates and the other
  storages that choose its block type, storage or allocator take a row of their own, of kind New, led by the same
  clause.
- **Standard backends only.** The storages related are the ones a standard container provides: fixed over `array`,
  inplace over `inplace_vector`, and dynamic over `vector`. An alias over another library's container, under `ext/`,
  takes no row; its own reference page relates it, and the `basic_` template it instantiates already has its row.
- **Words kept for elsewhere.** `bitset` belongs to the migration guide, not this table, and "bit string" is kept for
  a future `bit_string`.

## Checking your work

Break things here, not on CI's runners, where a push waits hours for its first result. Two scripts make that
possible, and the work relies on them rather than on whatever happens to be installed:

- [`tools/setup-toolchain.sh`](tools/setup-toolchain.sh) installs what CI builds with: every rung of
  [README.md](README.md)'s matrix, clang-tidy for each of the three clangs, the format gate's clang-format 22, the
  coverage job's gcovr, the CMake the workflows pin and the Boost CI resolves. Run it once per container; it is
  idempotent.
- [`tools/ci-local.sh`](tools/ci-local.sh) runs the ladders' Linux legs on that toolchain. Run the legs a change can
  break while iterating and again before a push, and push only what they report green: CI is there to confirm, not
  to discover. Add the rest of the legs where the full run can finish. Where it cannot, as in a container that may
  not outlive its hours, the legs the change can break are the bar, and CI runs the others.

Never build with whatever `g++` or `clang++` happen to resolve to. Ubuntu 24.04 ships GCC 13, which rejects
`-std=c++2c` outright, so the default compiler cannot build this library at all, and a check that quietly falls
back to a cut-down reproduction proves less than it appears to. What `ci-local.sh` cannot cover, MSVC, clang-cl,
MinGW, Apple Clang, Emscripten, s390x, Android, iOS, CodeQL, the libc++ legs of the two newer rungs, and the sanitizer,
consumption, fuzzing and mutation jobs, is CI's alone; say so rather than claim it was checked.

MSVC is the one CI's alone that can still be asked first. [`tools/msvc-check.py`](tools/msvc-check.py) compiles test
sources on Compiler Explorer's MSVC, VS 2022 and the newest, with the ladder's flags: `--changed` takes the tests a
branch touches and those mirroring its headers. Run it before a push that changes a header, beside the legs; a pass
there covers the tests it compiled, not the whole ladder, and the pull request says which.

Run every job that takes more than a moment in the background: the setup script, a build, a test run, a `ci-local.sh`
leg, clang-tidy, a mutation pass. A leg takes tens of minutes and the full run hours, and a conversation blocked on
one cannot answer the question asked meanwhile. Start the job detached, logging to a file, take up the next thing or
the question, and read the log when the job reports back; never sleep in a loop waiting on it.

A comment or formatting change is not exempt, because two gates read lines rather than syntax. `NOLINT` and
`GCOVR_EXCL_LINE` suppress the line they sit on, so a formatter that splits that line leaves the marker behind on
the wrong half, where it goes silent with nothing to say it has. Check that the code is byte-identical when a
change is meant to be comment-only, and that every marker still sits on the line it names.

<!-- cpp-ci: begin ci-queue -->
## CI queue

cpp-ci, xstd-misc, xstd-ints, xstd-bits, ludi-geom, ludi-tree, ludi-dctl and ludi-egdb share one account's runners.
A push to a pull request runs dozens of jobs, and pull requests whose CI runs side by side finish no sooner for it:
each waits longer for its first result, and every merge makes the others' runs stale. CI is therefore a queue, one
pull request long, and one steward session opens, drives and merges every pull request in it. **Workers never open a
pull request.** The queue is the pinned [CI queue](https://github.com/rhalbersma/cpp-ci/issues/142) issue in cpp-ci:
its table is the single source of truth, and its body names the steward session. Where any other text in this file or
a skill tells you to open or merge a pull request, this section governs instead.

- **A pull request is what merges or reverts as one.** Changes that touch the same files, or that are only tests or
  only documentation, go on one branch rather than one per issue.
- **Branch off `main`, and neither stack nor fan out.** The steward merges `main` into a branch when its turn comes,
  never rebasing, so its one run is against the `main` it will land on.
- **Push once per round.** Reproduce a failure and fix it locally, and enqueue again when everything passes: a push
  to an open pull request cancels the run before it, but not the jobs that already took their slots.

To enqueue a branch:

1. Get `tools/ci-local.sh` green, the full run and not `--quick`. In a repository without that script, run its own
   local tests instead.
2. Run `tools/enqueue.sh`, with `--depends` for what the entry waits on, such as `--depends "xstd-ints v0.6.0
   tagged"`. It refuses a `HEAD` the full run did not record as green, pushes the branch, which runs no CI by itself,
   and comments on the queue issue. Without the script, push the branch and comment there with the repo, branch,
   head sha, your session id, `ci-local full: green` and the dependency.
3. Wake the steward, which the script prints, with `send_message`: a comment alone wakes no session.

The steward merges `main` into the branch, opens the pull request as a draft and hands it to auto-merge, which
squash-merges it once the required checks pass; where a repository has no required checks yet, the steward merges it
by hand on green. A real failure comes back to you with the failing job, a log excerpt and a diagnosis. Fix it, get
the full local run green again, and re-enqueue.
<!-- cpp-ci: end ci-queue -->

<!-- cpp-ci: begin nodiscard -->
## `[[nodiscard]]`

Every function that returns a value carries it. Two kinds do not.

**A reference handed back for chaining.** `operator@=` and anything else returning `*this` is meant to
be used or dropped as the caller pleases.

**A by-product the caller may reasonably ignore.** These return something worth having, and calling
them for their effect alone is ordinary use:

- `operator++(int)` and `operator--(int)`, whose old value `it++;` discards by design
- `insert`, `insert_range`, `emplace`, `emplace_hint` and `erase`, whose iterator or
  `pair<iterator, bool>` is a by-product of the modification
- `emplace_back` and the `unchecked_` and `try_` doors, whose reference or `optional<reference>` most
  callers never look at
- `test_set`, whose previous bit is useful and routinely dropped

A function returning `void` needs nothing: there is no result to discard.
<!-- cpp-ci: end nodiscard -->
