#!/bin/sh
# Clean-copy checks. Full census: ./census 100000000 1000000 data/checkpoints.jsonl
set -eu
cd "$(dirname "$0")"
gcc -O2 -o census census.c -lm
gcc -O2 -o verify2 verify2.c
nice -n 10 ./census 1000000 1000000 /tmp/ck449.jsonl > /tmp/census449.log
nice -n 10 ./verify2 1000000 > /tmp/verify2-449.log
python3 - <<'PY'
import json
a=json.loads(open('/tmp/census449.log').readline())
b=json.loads(open('/tmp/verify2-449.log').readline())
assert a==b, (a,b)
rows=[json.loads(l) for l in open('data/checkpoints.jsonl')]
assert a==rows[0]
print("census == verify2 == shipped checkpoint at N=10^6")
PY
python3 verify.py
echo "run.sh ALL CHECKS PASS"
