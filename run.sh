#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o search882 search882.c
nice -n 10 ./search882 62 6 | grep -q "exists=0"
nice -n 10 ./search882 63 6 | grep -q "exists=1"
nice -n 10 ./search882 30 5 | grep -q "exists=0"
python3 verify_independent.py
sha256sum -c SHA256SUMS
echo "RUN PASS"
