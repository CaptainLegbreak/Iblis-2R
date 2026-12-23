import sys, os, subprocess
sys.path.insert(0, '/home/claude/iblis-2r/tools')
from common import compile_unit
src, obj = sys.argv[1], sys.argv[2]
extra = sys.argv[3:]
ok, out = compile_unit(src, obj, extra)
print('ok' if ok else 'FAILED', out[-400:] if not ok else '')
