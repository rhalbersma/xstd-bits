#!/usr/bin/env bash
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# Rendered by cpp-ci from .github/cpp-ci.toml: edit that, and run cpp-ci's stubs.py --write, rather than this file.
#
# Runs CI's Linux legs, in a container built as CI's is or on what setup-toolchain.sh installs, through cpp-ci's
# tools/ci_local.py at the pinned commit, which reads them from the stubs and the manifest: --quick before a commit,
# every leg before a push, --list for the legs in run order, --help for the rest. CI_LOCAL_DEPS=vcpkg builds the
# dependencies through vcpkg, as CI does; the default, system, takes the Boost setup-toolchain.sh installs.
# CI_LOCAL_TOOLCHAIN=host runs every leg on this machine's compilers, for one without Docker.

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cpp_ci="$("${root}/tools/cpp-ci.sh")"
exec python3 -I "${cpp_ci}/tools/ci_local.py" --caller "${root}" --deps "${CI_LOCAL_DEPS:-system}" "$@"
