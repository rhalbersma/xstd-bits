#!/usr/bin/env bash
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# Rendered by cpp-ci from .github/cpp-ci.toml: edit that, and run cpp-ci's stubs.py --write, rather than this file.
#
# Queues this branch for CI with the CI steward, through cpp-ci's tools/enqueue.py at the pinned commit, once
# tools/ci-local.sh has passed every leg on HEAD: it pushes the branch and comments on the CI queue issue, and prints
# the steward's session to wake. --depends names what the entry waits on, --dry-run checks without pushing.

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cpp_ci="$("${root}/tools/cpp-ci.sh")"
exec python3 -I "${cpp_ci}/tools/enqueue.py" --caller "${root}" "$@"
