#          Copyright Rein Halbersma 2014-2025.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

set(Boost_USE_STATIC_LIBS ON)
find_package(Boost CONFIG REQUIRED)
find_package(benchmark REQUIRED)

set(cxx_compile_definitions
    BOOST_CONFIG_SUPPRESS_OUTDATED_MESSAGE
    BOOST_ALL_NO_LIB
    BOOST_TEST_MAIN
    META_NO_STD_FORWARD_DECLARATIONS      # range-v3's forward declarations of the std containers spell libc++'s _LIBCPP_TEMPLATE_VIS, which Xcode 27 drops
    $<$<CXX_COMPILER_ID:MSVC>:
        _SCL_SECURE_NO_WARNINGS
    >
)

set(cxx_compile_options_warnings
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4
        /permissive-
    >
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<BOOL:${${project_id}_is_clang_cl}>>>:
        -pedantic-errors
    >
    $<$<CXX_COMPILER_ID:Clang>:
        -Weverything
        -Wno-unknown-warning-option         # forward compatibility for new Clang warnings
        -Wno-lifetime-safety-intra-tu-suggestions             # Clang trunk (23-SVN); suggests [[clang::lifetimebound]] across xstd::bits::detail::bidirectional_bit_iterator - not yet acted on
        -Wno-lifetime-safety-intra-tu-constructor-suggestions # ditto, for constructors
        -Wno-lifetime-safety-invalidation                     # ditto; false positive on a.clear() in test/include/set/primitives.hpp treating the container itself as invalidated
        -Wno-lifetime-safety-experimental-invalidation        # ditto, the name trunk gives it from 2026-10-21
        -Wno-lifetime-safety-experimental-field-origin-escape # Clang trunk (24-SVN); indirect_selection::index() returns a lambda over the indices its array refers to, as [template.indirect.array] specifies
        -Wno-experimental-lifetime-safety-field-origin-escape # ditto, the name trunk gave it before 2026-10-21
        -Wno-c++98-compat
        -Wno-c++98-compat-pedantic
        -Wno-c++20-compat
        -Wno-c++20-compat-pedantic
        -Wno-nrvo
        -Wno-padded                         # the timed subjects hold containers of every size, and nothing reads their layout
        -Wno-unsafe-buffer-usage
        -Wno-disabled-macro-expansion       # triggered by Boost.Test
        -Wno-global-constructors            # triggered by Boost.Test
        -Wno-used-but-marked-unused         # triggered by Boost.Test
        -Wno-zero-as-null-pointer-constant  # triggered by <=> comparisons against 0
        -Wno-c2y-extensions                 # Clang 22 and later; Google Benchmark's registration macros expand __COUNTER__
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
    >
    $<$<AND:$<BOOL:${${project_option_prefix}_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/WX>
    $<$<AND:$<BOOL:${${project_option_prefix}_WARNINGS_AS_ERRORS}>,$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>>:-Werror>
)

set(cxx_compile_options_optimization
    # MinGW emits 32-byte stores to a 16-byte aligned stack; the assembler rewrites them unaligned (#54, GCC PR target/54412).
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:
        -Wa$<COMMA>-muse-unaligned-vector-move
    >
)

# The host's processor, except for Hinnant's benchmark, which names fixed x86-64 levels so that its tables compare.
set(${project_id}_benchmark_gnu_like $<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>)
set(${project_id}_benchmark_x86_64 $<IN_LIST:${CMAKE_SYSTEM_PROCESSOR},x86_64$<SEMICOLON>AMD64$<SEMICOLON>amd64>)
set(cxx_compile_options_march_native $<${${project_id}_benchmark_gnu_like}:-march=native>)
set(cxx_compile_options_march_x86_64_v2 $<$<AND:${${project_id}_benchmark_gnu_like},${${project_id}_benchmark_x86_64}>:-march=x86-64-v2>)
set(cxx_compile_options_march_x86_64_v4 $<$<AND:${${project_id}_benchmark_gnu_like},${${project_id}_benchmark_x86_64}>:-march=x86-64-v4>)
set(cxx_compile_options_march_broadwell $<$<AND:${${project_id}_benchmark_gnu_like},${${project_id}_benchmark_x86_64}>:-march=broadwell>)

# An x86-64-v4 executable stops on its first AVX-512 instruction where the processor has none, so its smoke test asks first.
set(${project_id}_smoke_x86_64_v4 TRUE)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    include(CheckCXXSourceRuns)
    check_cxx_source_runs([[
        auto main() -> int { __builtin_cpu_init(); return __builtin_cpu_supports("x86-64-v4") ? 0 : 1; }
    ]] ${project_id}_host_runs_x86_64_v4)
    set(${project_id}_smoke_x86_64_v4 ${${project_id}_host_runs_x86_64_v4})
endif()

get_property(${project_id}_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

# Load-bearing in every configuration: without it two of three MinGW rungs cannot assemble these objects at all (#47).
set(cxx_compile_options_mbig_obj
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:
	    -Wa,-mbig-obj
    >
)

set(current_include_dir ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(current_src_dir ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(GLOB_RECURSE targets RELATIVE ${current_src_dir} *.cpp)

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR FILENAME target_source_dir)
foreach(t ${targets})
    cmake_path(GET t PARENT_PATH target_parent_path)
    cmake_path(GET t STEM        target_stem       )
    string(REPLACE "/" "." target_id ${target_source_dir}/${target_parent_path}/${target_stem})
    string(REGEX REPLACE "^[.]" "" target_id ${target_id})

    add_executable(${target_id} src/${t})

    target_link_libraries(
        ${target_id} PRIVATE
        xstd::bits
        Boost::headers
        benchmark::benchmark
        # Optional, and empty when absent: set/blocks.cpp detects each by __has_include and drops the rung. Declared above both trees in cmake/int128.cmake, benchmark/ being configured before test/.
        ${${project_id}_test_boost_int128}
        ${${project_id}_test_absl_int128}
    )

    # The workloads, shared with test/ and deliberately outside include/.
    target_include_directories(
        ${target_id} PRIVATE
        ${PROJECT_SOURCE_DIR}/examples/include
    )

    target_compile_definitions(
        ${target_id} PRIVATE
        ${cxx_compile_definitions}
    )

    # Hinnant's 2012 Core i5 had SSE4.2 and no AVX2, so his claims are retested on x86-64-v2; his tables are x86-64-v4.
    if(target_id STREQUAL "benchmark.sequence.hinnant_2012")
        set(target_compile_options_march ${cxx_compile_options_march_x86_64_v2})
    elseif(target_id STREQUAL "benchmark.sequence.hinnant")
        set(target_compile_options_march ${cxx_compile_options_march_x86_64_v4})
    # The sweep targets the AVX2 workstation it is tuned for: a Broadwell-EP, with no AVX-512, GFNI or vector popcount.
    elseif(target_id MATCHES "^benchmark[.]sequence[.]sweep_")
        set(target_compile_options_march ${cxx_compile_options_march_broadwell})
    else()
        set(target_compile_options_march ${cxx_compile_options_march_native})
    endif()

    target_compile_options(
        ${target_id} PRIVATE
        ${cxx_compile_options_warnings}
        ${target_compile_options_march}
        ${cxx_compile_options_optimization}
        ${cxx_compile_options_mbig_obj}
    )

    # Under ctest a benchmark is a smoke test: that it runs, not what it costs. Timing the full ladder here would put minutes of std::set at 2^20 into every CI run, and the number would be worthless on a shared runner anyway. A manual run takes the defaults and measures for real.
    set(bench_smoke_args --benchmark_min_time=1x)

    if(target_id STREQUAL "benchmark.sequence.hinnant" AND NOT ${project_id}_smoke_x86_64_v4)
        continue()
    endif()

    # Release only, and by CONFIGURATIONS rather than if(): neither spelling alone works on both generator kinds (#32).
    if(${project_id}_is_multi_config)
        add_test(NAME ${target_id} CONFIGURATIONS Release COMMAND ${target_id} ${bench_smoke_args})
    elseif(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_test(NAME ${target_id} COMMAND ${target_id} ${bench_smoke_args})
    endif()
endforeach()
