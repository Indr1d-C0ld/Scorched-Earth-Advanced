#!/bin/sh
set -eu
cd "$(dirname "$0")"
trap 'rm -f ./crea-valle' EXIT
"${CXX:-g++}" -std=c++20 -Wall -Wextra -pedantic -O2 valle.cpp -l:libz.so.1 -o crea-valle
./crea-valle
