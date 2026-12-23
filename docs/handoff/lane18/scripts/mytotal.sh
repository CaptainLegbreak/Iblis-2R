#!/bin/bash
# usage: mytotal.sh — count and sum bytes of this chat's submitted/matched functions
cd /home/claude/iblis-2r && python3 - <<'PY'
import json,glob
fs=json.load(open('build/functions.json'))['functions']; size={int(x[0],16):x[1] for x in fs}
mine=[f.split('/')[2] for d in ("submitted","matched") for f in glob.glob(f"queue/{d}/*/result.json") if "2r-l18v" in open(f).read()]
print(len(mine), sum(size.get(int(v,16),0) for v in mine))
PY
