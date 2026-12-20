#!/bin/bash

example_files=$(find ./examples -type f -path "**/bin/*" | sort -t '\0' -n)

for filepath in $example_files; do
    path=${filepath#./examples/} 
    dir=${path%%/bin/*} 
    echo "\n----------------------------------------"
    echo "----------------------------------------"
    echo "Running example: $dir"
    echo "----------------------------------------"
    echo "----------------------------------------\n"
    eval "$filepath"
done
echo "\n"