#!/bin/bash
# Trace a standalone C++17 program without modifying its source.
set -eu
set -o pipefail
if [ "$#" -lt 2 ]; then
    echo "Usage: bash trace_function.sh SOURCE.cpp FUNCTION [variable ...] < input.txt" >&2
    exit 2
fi
script_dir=$(cd "$(dirname "$0")" && pwd)
source_file=$1
shift
export DFS_TRACE_FUNCTION=$1
shift
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export DFS_TRACE_DIR="$tmp" DFS_TRACE_SCRIPT="$script_dir/trace_function.py"
printf '%s\n' "$@" > "$tmp/watches"
"${CXX:-clang++}" -std=c++17 -g -O0 -fno-inline "$source_file" -o "$tmp/program"
if [ -t 0 ]; then
    export DFS_TRACE_INPUT=/dev/tty
else
    cat > "$tmp/input"
    export DFS_TRACE_INPUT="$tmp/input"
fi
lldb --batch -o 'script import os, runpy; runpy.run_path(os.environ["DFS_TRACE_SCRIPT"])["run"](lldb.debugger)' "$tmp/program" | awk '/^\(lldb\) / || /^Current executable set to / {next} {print; fflush()}'
if [ -s "$tmp/stdout" ]; then cat "$tmp/stdout"; fi
if [ -s "$tmp/stderr" ]; then cat "$tmp/stderr" >&2; fi
test -f "$tmp/status" || exit 1
exit "$(cat "$tmp/status")"
