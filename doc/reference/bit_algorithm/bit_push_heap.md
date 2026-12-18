# `<xstd/bits/bit_algorithm/bit_push_heap.hpp>`, `<xstd/bits/bit_algorithm/bit_pop_heap.hpp>`, `<xstd/bits/bit_algorithm/bit_is_heap.hpp>`, `<xstd/bits/bit_algorithm/bit_is_heap_until.hpp>`

## `bit_push_heap`, `bit_pop_heap`, `bit_is_heap`, `bit_is_heap_until`

As `ranges::push_heap`, `ranges::pop_heap`, `ranges::is_heap` and `ranges::is_heap_until` in
[[alg.heap.operations]](https://eel.is/c++draft/alg.heap.operations), `false` ordered before `true`, with:

- *Constraints:* For `bit_push_heap` and `bit_pop_heap`, `R` is a writable sequence of ours; for `bit_is_heap` and
  `bit_is_heap_until`, a sequence of ours. Windows are included.
- *Preconditions:* For `bit_push_heap`, `r` is not empty and its first `N - 1` positions are a heap; for
  `bit_pop_heap`, `r` is not empty and is a heap, as
  [[alg.heap.operations]](https://eel.is/c++draft/alg.heap.operations) requires. A range of `bool`s is a heap where
  no position that is `true` has a parent, at (`i` - 1)/2, that is `false`.
- *Effects:*
    - For `bit_push_heap`, a last position that is `true` rises past each `false` ancestor above it, as the
      standard's sift-up moves it; a last `false` already sits where a heap allows.
    - For `bit_pop_heap`, the root and the last position trade values, and where the last value was `false` it
      sinks from the root along `true` children, the first of two where both are `true`, until neither is.
- *Returns:*
    - For `bit_push_heap` and `bit_pop_heap`, `ranges::end(r)`.
    - For `bit_is_heap`, whether `r` is a heap.
    - For `bit_is_heap_until`, `ranges::begin(r) + i`, where `i` is the first position that is `true` under a parent
      that is `false`, or `ranges::size(r)` where none is.
- *Complexity:*
    - O(log `N`) positions read and written for `bit_push_heap` and `bit_pop_heap`, one per level of the heap.
    - O(`N`/`D`) for `bit_is_heap` and `bit_is_heap_until`: a block of `D`/2 parents at a time, each spread over the
      `D` children below it, stopping at the block that holds the first position out of place.
