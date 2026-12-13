#          Copyright Rein Halbersma 2014-2025.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

set(Boost_USE_STATIC_LIBS ON)
find_package(
    Boost CONFIG REQUIRED COMPONENTS
    unit_test_framework
)
find_package(range-v3 CONFIG REQUIRED)

# The opt-in hash headers' one dependency, which the tests link as a consumer of those headers would.
find_package(boost_hash2 CONFIG REQUIRED)

# The inplace column's storage below C++26, which a test outside Boost.Test links as a consumer of that column would.
find_package(boost_container CONFIG REQUIRED)

# Temporary diagnostic: MSVC's AddressSanitizer over the tests, which /RTC refuses to share a build with.
option(XSTD_BITS_TEST_MSVC_ASAN "Build the tests with MSVC's AddressSanitizer" OFF)
if(MSVC AND XSTD_BITS_TEST_MSVC_ASAN)
    string(REGEX REPLACE "/RTC[1csu]+" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
    add_compile_options(/fsanitize=address)
    # Boost.Test comes from vcpkg without the sanitizer, so the STL's container annotations must not demand it.
    add_compile_definitions(_DISABLE_VECTOR_ANNOTATION _DISABLE_STRING_ANNOTATION)
    add_link_options(/INCREMENTAL:NO)
endif()

set(cxx_compile_definitions
    BOOST_ALL_NO_LIB
    BOOST_CONFIG_SUPPRESS_OUTDATED_MESSAGE
    BOOST_TEST_MAIN
    BOOST_CONTAINER_DISABLE_FORCEINLINE   # a forced inline puts static_vector's asserting operator[] branch on the library's own line under coverage
    META_NO_STD_FORWARD_DECLARATIONS      # range-v3's forward declarations of the std containers spell libc++'s _LIBCPP_TEMPLATE_VIS, which Xcode 27 drops
    $<$<CXX_COMPILER_ID:MSVC>:
        _SCL_SECURE_NO_WARNINGS
    >
)

set(cxx_compile_options_warnings
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4
        /permissive-
        /bigobj
    >
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<BOOL:${${project_id}_is_clang_cl}>>>:
        -pedantic-errors
    >
    $<$<CXX_COMPILER_ID:Clang>:
        -Weverything
        -Wno-unknown-warning-option         # forward compatibility for new Clang warnings
        -Wno-lifetime-safety-intra-tu-suggestions             # Clang trunk (23-SVN); suggests [[clang::lifetimebound]] across xstd::bits::detail::bidirectional_bit_iterator - not yet acted on
        -Wno-lifetime-safety-intra-tu-constructor-suggestions # ditto, for constructors
        -Wno-lifetime-safety-invalidation                     # ditto; false positive on a.clear() in test/include/test/set/primitives.hpp treating the container itself as invalidated
        -Wno-lifetime-safety-experimental-invalidation        # ditto, the name trunk gives it from 2026-10-21
        -Wno-lifetime-safety-experimental-field-origin-escape # Clang trunk (24-SVN); indirect_selection::index() returns a lambda over the indices its array refers to, as [template.indirect.array] specifies
        -Wno-experimental-lifetime-safety-field-origin-escape # ditto, the name trunk gave it before 2026-10-21
        -Wno-c++98-compat
        -Wno-c++98-compat-pedantic
        -Wno-c++20-compat
        -Wno-c++20-compat-pedantic
        -Wno-nrvo
        -Wno-unsafe-buffer-usage
        -Wno-disabled-macro-expansion       # triggered by Boost.Test
        -Wno-global-constructors            # triggered by Boost.Test
        -Wno-used-but-marked-unused         # triggered by Boost.Test
        -Wno-c2y-extensions                 # triggered by Boost.Test's use of __COUNTER__
        -Wno-ctad-maybe-unsupported         # std::reverse_iterator(it) uses the standard's own deduction guide
        -Wno-zero-as-null-pointer-constant  # triggered by <=> comparisons against 0
    >
    # Four-byte pointers beside 64-bit members pad the test fixtures, whose layout nothing reads; 64-bit legs keep the check.
    $<$<AND:$<CXX_COMPILER_ID:Clang>,$<EQUAL:${CMAKE_SIZEOF_VOID_P},4>>:
        -Wno-padded
    >
    $<$<CXX_COMPILER_ID:GNU>:
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion                        # NOTE: possibly triggered by range-v3 views::zip overload resolution
        -Wnrvo
        -Wshadow
        -Wsign-compare
        -Wsign-conversion
        -Wsign-promo
    >
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<CONFIG:Release>>:
        -Wno-array-bounds                   # triggered by Boost.DynamicBitset for gcc >= 12 in Release mode
        -Wno-stringop-overflow              # triggered by Boost.DynamicBitset for gcc >= 12 in Release mode
        -Wno-maybe-uninitialized            # false positive on detail::array's std::array member (WinLibs gcc 15.3.0, Release mode)
        -Wno-restrict                       # false positive on std::vector's copy inside bit_block_container's, inlined into the adaptors' non-member operators (gcc 17-SVN, Release mode)
        -Wno-stringop-overread              # the same copy inlined into set_adaptor's non-member operators, under the name gcc 17-SVN gives it there (Release mode)
        -Wno-aggressive-loop-optimizations  # false positive on std::next's backward loop, on a path jump threading makes where its count is 1 (gcc 15, Release mode)
    >
    $<$<AND:$<BOOL:${${project_option_prefix}_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/WX>
    $<$<AND:$<BOOL:${${project_option_prefix}_WARNINGS_AS_ERRORS}>,$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>>:-Werror>
)

set(cxx_compile_options_optimization
    # The build machine's processor only where the tests run on it: a cross build, such as Emscripten's, has no native.
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<BOOL:${CMAKE_CROSSCOMPILING}>>>:
        -march=${${project_option_prefix}_TEST_ARCH}
    >
    # MinGW emits 32-byte stores to a 16-byte aligned stack; the assembler rewrites them unaligned (#54, GCC PR target/54412).
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:
        -Wa$<COMMA>-muse-unaligned-vector-move
    >
)

# Load-bearing in every configuration: without it two of three MinGW rungs cannot assemble these objects at all (#47).
set(cxx_compile_options_mbig_obj
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:
	    -Wa,-mbig-obj
    >
)

# Each public header compiled as its own translation unit, proving it self-sufficient; this is what Clang-Tidy analyzes.
set(public_header_dir ${PROJECT_SOURCE_DIR}/include)
file(
    GLOB_RECURSE public_headers
    CONFIGURE_DEPENDS
    RELATIVE ${public_header_dir}
    ${public_header_dir}/xstd/*.hpp
)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/header_self_sufficiency)

foreach(h ${public_headers})
    string(REPLACE "/" "." header_test_id ${h})
    string(REGEX REPLACE "[.]hpp$" "" header_test_id ${header_test_id})
    set(header_test_source ${CMAKE_CURRENT_BINARY_DIR}/header_self_sufficiency/${header_test_id}.cpp)
    # An IWYU pragma because clang-tidy runs misc-include-cleaner over these generated sources too, and the one include is by construction unused; a trailing return type because modernize-use-trailing-return-type flags "int main()".
    file(
        WRITE ${header_test_source}
        "#include <${h}> // IWYU pragma: keep\nauto main() -> int {}\n"
    )

    add_executable(header.${header_test_id} ${header_test_source})

    # Boost::headers because the ext/ self-sufficiency units adapt a header-only Boost library, and Boost::hash2 for the opt-in hash headers.
    target_link_libraries(
        header.${header_test_id} PRIVATE
        xstd::bits
        Boost::hash2
        Boost::headers
    )

    target_compile_definitions(
        header.${header_test_id} PRIVATE
        ${cxx_compile_definitions}
    )

    target_compile_options(
        header.${header_test_id} PRIVATE
        ${cxx_compile_options_warnings}
        ${cxx_compile_options_optimization}
        ${cxx_compile_options_mbig_obj}
    )

    add_test(NAME header.${header_test_id} COMMAND header.${header_test_id})
endforeach()

# The umbrellas leave Boost.Hash2 out, compiled against a boost/hash2/ whose every header is an #error ahead of the real one.
find_path(${project_id}_hash2_root boost/hash2/hash_append.hpp REQUIRED)
file(
    GLOB_RECURSE hash2_headers
    RELATIVE ${${project_id}_hash2_root}
    ${${project_id}_hash2_root}/boost/hash2/*.hpp
)
foreach(h ${hash2_headers})
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/without_hash2/${h} "#error \"<${h}> is for the opt-in hash headers, which no umbrella includes\"\n")
endforeach()
file(
    WRITE ${CMAKE_CURRENT_BINARY_DIR}/without_hash2/umbrellas.cpp
    "#include <xstd/bits.hpp>           // IWYU pragma: keep\n#include <xstd/bits/ext/boost.hpp> // IWYU pragma: keep\nauto main() -> int {}\n"
)
add_executable(umbrellas_without_hash2 ${CMAKE_CURRENT_BINARY_DIR}/without_hash2/umbrellas.cpp)
target_include_directories(umbrellas_without_hash2 BEFORE PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/without_hash2)
target_link_libraries(
    umbrellas_without_hash2 PRIVATE
    xstd::bits
    Boost::headers
)
target_compile_definitions(umbrellas_without_hash2 PRIVATE ${cxx_compile_definitions})
target_compile_options(
    umbrellas_without_hash2 PRIVATE
    ${cxx_compile_options_warnings}
    ${cxx_compile_options_optimization}
    ${cxx_compile_options_mbig_obj}
)
add_test(NAME umbrellas_without_hash2 COMMAND umbrellas_without_hash2)

# Nor does xstd/bits.hpp need Boost.Container or Boost.ContainerHash, compiled without Boost against an #error ahead of each of their headers.
find_path(${project_id}_container_root boost/container/static_vector.hpp REQUIRED)
file(
    GLOB_RECURSE container_headers
    RELATIVE ${${project_id}_container_root}
    ${${project_id}_container_root}/boost/container/*.hpp
    ${${project_id}_container_root}/boost/container_hash/*.hpp
)
foreach(h ${container_headers})
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/without_container/${h} "#error \"<${h}> is for the ext column, the opt-in hash headers and the inplace column below C++26\"\n")
endforeach()
file(
    WRITE ${CMAKE_CURRENT_BINARY_DIR}/without_container/umbrella.cpp
    "#include <xstd/bits.hpp> // IWYU pragma: keep\nauto main() -> int {}\n"
)
add_executable(umbrella_without_container ${CMAKE_CURRENT_BINARY_DIR}/without_container/umbrella.cpp)
target_include_directories(umbrella_without_container BEFORE PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/without_container)
target_link_libraries(
    umbrella_without_container PRIVATE
    xstd::bits
)
target_compile_definitions(umbrella_without_container PRIVATE ${cxx_compile_definitions})
target_compile_options(
    umbrella_without_container PRIVATE
    ${cxx_compile_options_warnings}
    ${cxx_compile_options_optimization}
    ${cxx_compile_options_mbig_obj}
)
add_test(NAME umbrella_without_container COMMAND umbrella_without_container)

# Every public header is answered by one test source at the same path, detail/ excepted; enforced here so it cannot drift. detail/ is excepted because a detail header has no contract to mirror. Where such a test exists all the same -- and the two proxy headers have one each -- it is white-box: it names what nobody outside the library names, and may be rewritten whenever the internals are. The contract those types do carry is asserted through the containers that hand them out, in the Standard clauses under test/src/spec/.
file(
    GLOB_RECURSE mirrored_headers
    CONFIGURE_DEPENDS
    RELATIVE ${public_header_dir}
    ${public_header_dir}/xstd/*.hpp
)
list(FILTER mirrored_headers EXCLUDE REGEX "/detail/")

set(unmirrored_headers)
foreach(h ${mirrored_headers})
    # xstd/bits/bit_set/bit_set_view.hpp is answered by test/src/bits/bit_set/bit_set_view.cpp.
    string(REGEX REPLACE "^xstd/" "" mirrored ${h})
    string(REGEX REPLACE "[.]hpp$" ".cpp" mirrored ${mirrored})
    if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/${mirrored})
        list(APPEND unmirrored_headers "    include/${h}\n      -> expected test/src/${mirrored}")
    endif()
endforeach()

if(unmirrored_headers)
    list(JOIN unmirrored_headers "\n" unmirrored_report)
    message(
        FATAL_ERROR
        "These headers have no mirrored test source:\n${unmirrored_report}\n"
        "Every public header is mirrored by exactly one test source; add it, "
        "or the mirror is no longer a rule."
    )
endif()

# The same headers are the interface line: none of them opens a detail namespace, so what a user never spells sits under detail/, where it is excepted from the mirror above.
set(detail_opening_headers)
foreach(h ${mirrored_headers})
    file(STRINGS ${public_header_dir}/${h} detail_namespaces REGEX "^namespace [a-z:]*detail")
    if(detail_namespaces)
        list(APPEND detail_opening_headers "    include/${h}")
    endif()
endforeach()

if(detail_opening_headers)
    list(JOIN detail_opening_headers "\n" detail_opening_report)
    message(
        FATAL_ERROR
        "These public headers open a detail namespace:\n${detail_opening_report}\n"
        "Move what they define into a header under a detail/ directory and include it from there."
    )
endif()

set(current_include_dir ${CMAKE_CURRENT_SOURCE_DIR}/include)

# The workloads the containers are exercised against, shared with benchmark/ and deliberately outside include/: they are subjects, not library code, and include/ is what a consumer gets.
set(workload_include_dir ${PROJECT_SOURCE_DIR}/examples/include)
set(current_src_dir ${CMAKE_CURRENT_SOURCE_DIR}/src)
# Anchored to current_src_dir: an unanchored *.cpp resolves against test/ and swept up consumer/main.cpp.
file(GLOB_RECURSE targets RELATIVE ${current_src_dir} ${current_src_dir}/*.cpp)

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR FILENAME target_source_dir)
foreach(t ${targets})
    cmake_path(GET t PARENT_PATH target_parent_path)
    cmake_path(GET t STEM LAST_ONLY target_stem)
    # A source directly under src/ has an empty parent path, which used to leave test/src/bits.cpp as test..bits.
    string(REPLACE "/" "." target_id ${target_source_dir}/${target_parent_path}/${target_stem})
    string(REGEX REPLACE "[.]+" "." target_id ${target_id})
    string(REGEX REPLACE "^[.]" "" target_id ${target_id})

    add_executable(${target_id} src/${t})

    target_link_libraries(
        ${target_id} PRIVATE
        xstd::bits
        Boost::hash2
        Boost::headers
        Boost::unit_test_framework
        range-v3::range-v3
        ${${project_id}_test_boost_int128}
        ${${project_id}_test_absl_int128}
    )

    target_include_directories(
        ${target_id} PRIVATE
        ${current_include_dir}
        ${workload_include_dir}
    )

    target_compile_definitions(
        ${target_id} PRIVATE
        ${cxx_compile_definitions}
    )

    target_compile_options(
        ${target_id} PRIVATE
        ${cxx_compile_options_warnings}
        ${cxx_compile_options_optimization}
        ${cxx_compile_options_mbig_obj}
    )

    # The spec tests keep their enumerated inputs in a cache that is never freed, millions of blocks in the largest. On
    # MSVC in Debug, Boost.Test has the CRT report every one of them at exit, several lines each, and the 2026 runner
    # image writes a line in about 4 ms, so three tests ran out their 1500 s. ASan and LSan look for leaks on Linux.
    add_test(NAME ${target_id} COMMAND ${target_id} --detect_memory_leaks=0)
    # Android's libc++ falls back to /data/local/tmp without TMPDIR, a device's path that a qemu-user run on a Linux host lacks.
    if(ANDROID)
        set_tests_properties(${target_id} PROPERTIES ENVIRONMENT "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}")
    endif()
    # Clang 23's SLP vectorizer miscompiles this test's std::vector<bool> model on an AVX2 target (#554); 22 and 24 do not.
    if(target_id STREQUAL "test.bits.bit_algorithm.bit_find_last"
        AND CMAKE_CXX_COMPILER_ID STREQUAL "Clang"
        AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU"
        AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 23
        AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 24)
        target_compile_options(${target_id} PRIVATE -fno-slp-vectorize)
    endif()
endforeach()

if(${project_option_prefix}_BUILD_HARDENED_TESTS)
    # The preconditions a hardened standard library also checks, built as a release that hardens them: each run breaks one, and the abort is the pass.
    add_executable(test.hardened.precondition hardened/precondition.cpp)

    target_link_libraries(
        test.hardened.precondition PRIVATE
        xstd::bits
    )

    target_include_directories(
        test.hardened.precondition PRIVATE
        ${current_include_dir}
    )

    target_compile_definitions(
        test.hardened.precondition PRIVATE
        NDEBUG
        XSTD_BITS_HARDENED=1
    )

    target_compile_options(
        test.hardened.precondition PRIVATE
        ${cxx_compile_options_warnings}
        ${cxx_compile_options_optimization}
    )

    foreach(violation subscript front back pop_back erase_end erase_reversed insert_past_end first last subspan valarray_subscript set_erase_end set_front set_back set_subscript set_join set_toggle set_remove set_meet)
        add_test(NAME test.hardened.precondition.${violation} COMMAND test.hardened.precondition ${violation})
        # Each run ends in one abort within milliseconds, so a run still going after a minute is a hang to fail.
        set_tests_properties(test.hardened.precondition.${violation} PROPERTIES TIMEOUT 60)
        # Emscripten's abort traps the module rather than raising SIGABRT, so there the pass is the trap's own message.
        if(EMSCRIPTEN)
            set_tests_properties(test.hardened.precondition.${violation} PROPERTIES PASS_REGULAR_EXPRESSION "native code called abort\\(\\)")
        endif()
    endforeach()
endif()

if(${project_option_prefix}_BUILD_NO_EXCEPTIONS_TESTS)
    # The library without exceptions, as libc++ and libstdc++ support it: every member builds, and each refusal aborts with its message.
    add_executable(test.no_exceptions no_exceptions/no_exceptions.cpp)

    target_link_libraries(
        test.no_exceptions PRIVATE
        xstd::bits
        Boost::container
    )

    target_compile_definitions(
        test.no_exceptions PRIVATE
        $<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:_HAS_EXCEPTIONS=0>
    )

    target_compile_options(
        test.no_exceptions PRIVATE
        ${cxx_compile_options_warnings}
        ${cxx_compile_options_optimization}
        $<IF:$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>,/EHs-c-,-fno-exceptions>
    )

    add_test(NAME test.no_exceptions.grant COMMAND test.no_exceptions)
    # Each refusal passes on the message its exception would have carried, which is written before the abort; bad_alloc's is the standard library's own.
    foreach(entry IN ITEMS "at|is out of range" "length|is no width" "capacity|bad.alloc|bad allocation" "key|is no key this set can hold" "lost_positions|a position at or past" "lost_keys|bad.alloc|bad allocation")
        string(FIND "${entry}" "|" bar)
        string(SUBSTRING "${entry}" 0 ${bar} refusal)
        math(EXPR after "${bar} + 1")
        string(SUBSTRING "${entry}" ${after} -1 message)
        add_test(NAME test.no_exceptions.${refusal} COMMAND test.no_exceptions ${refusal})
        # Each run ends in one abort within milliseconds, so a run still going after a minute is a hang to fail.
        set_tests_properties(test.no_exceptions.${refusal} PROPERTIES TIMEOUT 60 PASS_REGULAR_EXPRESSION "${message}")
    endforeach()
endif()

# The sanitizer's runtime sits beside the compiler, which a test's PATH does not otherwise reach.
if(MSVC AND XSTD_BITS_TEST_MSVC_ASAN)
    cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH asan_runtime_dir)
    get_property(asan_tests DIRECTORY PROPERTY TESTS)
    set_tests_properties(${asan_tests} PROPERTIES ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${asan_runtime_dir}")
endif()
