#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")"
export TMPDIR="$PWD"
trap 'rm -f ./crea-capo' EXIT
"${CXX:-g++}" -std=c++20 -Wall -Wextra -pedantic -O2 capo.cpp -l:libz.so.1 -o crea-capo
./crea-capo
