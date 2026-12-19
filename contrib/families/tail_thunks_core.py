"""The verified-template subset of tail_thunks.py: direct jmp, virtual call, indirect
call through a global pointer, this-adjusting thunk, and fixed-zero second argument.

  python contrib/families/tail_thunks_core.py scan
  python contrib/families/tail_thunks_core.py gen VA
"""
import sys
import tail_thunks
from familylib import image, functions, taken, short, full, BASE

SAFE = {'jmp', 'ifunc', 'xoredx'}
SKIP = {'1415AAAD0'}

if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if short(v) in busy or short(v) in SKIP:
                continue
            r = tail_thunks.parse(img, v, ln)
            if r and r[0] in SAFE:
                try:
                    tail_thunks.gen(v, *r)
                except SystemExit:
                    continue
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        r = tail_thunks.parse(img, v, ln)
        if short(v) in SKIP or not r or r[0] not in SAFE:
            sys.exit('0x%X is not a safe tail thunk' % v)
        print(tail_thunks.gen(v, *r))
    else:
        sys.exit(__doc__)
