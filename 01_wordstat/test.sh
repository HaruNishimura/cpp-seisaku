#!/bin/bash
for f in input/*.txt; do
    name=$(basename "$f")
    src/wordstat "$f" -n 3 > /tmp/out.txt
    if diff -q /tmp/out.txt "expected/$name" > /dev/null; then
        echo "OK $name"
    else
        echo "NG $name"
    fi
done
