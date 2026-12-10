#!/bin/bash
#
# Links the installed command-line tools into a directory on PATH, so they can be run by name, e.g. `trace config.json`.
#
# Usage: scripts/link_executables.sh <install prefix> <link directory>
#
# Existing links are re-pointed at this install. Anything else with the same name is left alone.
#
set -euo pipefail

if [ $# -ne 2 ]; then
    echo "Usage: $0 <install prefix> <link directory>" >&2
    exit 1
fi

prefix=$1
link_dir=$2
tools=(trace snapshot)

mkdir -p "$link_dir"
for tool in "${tools[@]}"; do
    target="$prefix/bin/$tool/$tool"
    link="$link_dir/$tool"
    if [ ! -x "$target" ]; then
        echo "[link] Skipping $tool: $target is not installed"
        continue
    fi
    if [ -e "$link" ] && [ ! -L "$link" ]; then
        echo "[link] Skipping $tool: $link already exists and is not a link" >&2
        continue
    fi
    ln -sfn "$target" "$link"
    echo "[link] $link -> $target"
done

case ":$PATH:" in
    *":$link_dir:"* | *":$link_dir/:"*) ;;
    *)
        echo "[link] $link_dir is not on your PATH. Add it to run the tools by name, e.g. in ~/.bashrc:"
        echo "    export PATH=\"$link_dir:\$PATH\""
        ;;
esac
