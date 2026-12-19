"""Remaining small tail thunks, excluding the virtual-call and this-adjusting forms.

  python contrib/families/tail_thunks_more.py scan
  python contrib/families/tail_thunks_more.py gen VA
"""
import sys
import tail_thunks
from familylib import image, functions, taken, short

SKIP_KINDS = {'vcall', 'this'}
SKIP = {'1415AAAD0'}
NOT_TARGETS = ('middleware', 'protected', 'missing', 'reconstructed')


def _parse(v, ln):
    img = image()
    r = tail_thunks.parse(img, v, ln)
    if not r or r[0] in SKIP_KINDS or short(v) in SKIP:
        return None
    return r


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, state, *_ in functions():
            v = int(va, 16)
            if state in NOT_TARGETS or short(v) in busy or short(v) in SKIP:
                continue
            r = _parse(v, ln)
            if not r:
                continue
            try:
                tail_thunks.gen(v, *r)
            except SystemExit:
                continue
            print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        row = next(f for f in functions() if int(f[0], 16) == v)
        if row[2] in NOT_TARGETS:
            sys.exit('0x%X is %s: not a target' % (v, row[2]))
        ln = row[1]
        r = _parse(v, ln)
        if not r:
            sys.exit('0x%X is not a handled tail thunk' % v)
        print(tail_thunks.gen(v, *r))
    else:
        sys.exit(__doc__)
