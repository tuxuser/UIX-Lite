#!/bin/sh
# Build and run the host tests of the patch code.
#
#   ./test.sh
set -e
cd "$(dirname "$0")"
CC=${HOST_CC:-cc}
mkdir -p build/tests
for t in tests/*_test.c; do
	name=$(basename "$t" .c)
	$CC -std=c99 -Wall -Werror -o "build/tests/$name" "$t" "src/${name%_test}.c"
	"build/tests/$name"
done
