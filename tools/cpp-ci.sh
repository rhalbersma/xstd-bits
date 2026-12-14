#!/usr/bin/env bash
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# Rendered by cpp-ci from .github/cpp-ci.toml: edit that, and run cpp-ci's stubs.py --write, rather than this file.
#
# Prints the path of a cpp-ci checkout at the commit the manifest pins, fetching it once into
# ${XDG_CACHE_HOME:-~/.cache}/cpp-ci/<commit>. setup-toolchain.sh and ci-local.sh run cpp-ci's own tools from it.
# CPP_CI_DIR names a checkout of your own instead, such as a cpp-ci branch under test.

set -euo pipefail

readonly commit=7266f36743b33848e310b6d32534bb087f1a0388
if [ -n "${CPP_CI_DIR:-}" ]; then
        cd "${CPP_CI_DIR}" && pwd
        exit 0
fi
checkout="${XDG_CACHE_HOME:-${HOME:-/root}/.cache}/cpp-ci/${commit}"
if [ "$(git -C "${checkout}" rev-parse HEAD 2>/dev/null)" != "${commit}" ]; then
        rm -rf "${checkout:?}"
        mkdir -p "${checkout}"
        git -C "${checkout}" init -q
        git -C "${checkout}" fetch -q --depth 1 https://github.com/rhalbersma/cpp-ci "${commit}"
        git -C "${checkout}" checkout -q FETCH_HEAD
fi
echo "${checkout}"
