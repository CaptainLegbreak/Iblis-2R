#!/bin/bash
# put.sh VA:SRC ... : copy to work, match with main's tools, print status and build
cd "$(dirname "$0")"/../../../..
for x in "$@"; do v=${x%%:*}; mkdir -p work/$v; cp ${x#*:} work/$v/candidate.cpp; timeout 60 python3 tools/match.py 0x$v >/tmp/put.out 2>&1; python3 - $v <<'P'
import json,sys
v=sys.argv[1];r=json.load(open('work/%s/last_compare.json'%v));print(v,r['status'],r['build'],[p[:150] for p in r['problems'] if 'bodies not compared' not in p][:3])
P
done
