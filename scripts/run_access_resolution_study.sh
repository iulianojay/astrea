#!/bin/bash
#
# Builds and runs the Trace access resolution study, regenerating the report in the documentation.
#
# Usage: scripts/run_access_resolution_study.sh <cmake build directory>
#
set -euo pipefail

if [ $# -ne 1 ]; then
    echo "Usage: $0 <cmake build directory>" >&2
    exit 1
fi

build_dir=$1
root=$(cd "$(dirname "$0")/.." && pwd)
report="$root/docs/tools/trace/access_resolution_report.md"
revision=$(git -C "$root" describe --always --dirty)

cmake --build "$build_dir" --target access_resolution_study

study=$(find "$build_dir" -type f -name access_resolution_study -perm -u+x | head -n 1)
if [ -z "$study" ]; then
    echo "Cannot find the access_resolution_study executable in $build_dir" >&2
    exit 1
fi

"$study" "$report" "$revision"
