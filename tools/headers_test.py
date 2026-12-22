#!/usr/bin/env python3
"""Checks for headers.py's aliases and for the header it leaves behind. Run after changing it.

Four small units in a temp tree stand in for queue/matched; nothing in the repo is touched.
1. An alias of a type from a namespace (0x140562220's `using ... = entt::...`) stays out, also when a proved member has
   that type: the type gets a definition by size alone and the header compiles. Plain aliases, function pointers, pointers to members
   and an alias that names a type inside one of the unit's own structs still go in.
2. Must fail: a header that does not compile. Exit code 1, and the old header is untouched.
"""
import io, os, shutil, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import headers as H

UNITS = {
    '000000001': """namespace lib { template <class T> struct Store { T* p; int n; }; }
using Things = lib::Store<int>;
struct Holder_1
{
    int nFirst;
    Things tThings;
};
int f(Holder_1* p) { return p->nFirst + p->tThings.n; }
""",
    '000000002': """struct Target_2;
typedef void (*Callback_2)(Target_2* pTarget, int nValue);
typedef void (Target_2::*Method_2)(int);
typedef unsigned int Id_2;
struct Holder_2
{
    Id_2 nId;
    Callback_2 pfn;
};
void f(Holder_2* p) { p->pfn(nullptr, p->nId); }
""",
    '000000003': """struct Outer_3 { struct Inner { int a; }; Inner tInner; int nLast; };
int f(Outer_3* p) { return p->nLast; }
"""}
tmp, fails = tempfile.mkdtemp(prefix='iblis-headers-test-'), []


def generate():
    """headers.py over the temp tree: (exit code, printed text, header or None)."""
    argv, out, err = sys.argv, sys.stdout, sys.stderr
    sys.argv, sys.stdout = ['headers.py'], io.StringIO()
    sys.stderr = sys.stdout
    try:
        H.main()
        code = 0
    except SystemExit as e:
        code = 1 if isinstance(e.code, str) else e.code or 0
        if isinstance(e.code, str):
            print(e.code)
    finally:
        said = sys.stdout.getvalue()
        sys.argv, sys.stdout, sys.stderr = argv, out, err
    return code, said, open(H.OUT).read() if os.path.exists(H.OUT) else None


saved = H.ROOT, H.OUT, H.CACHE
try:
    H.ROOT, H.OUT, H.CACHE = tmp, os.path.join(tmp, 'Source', 'Include', 'D2R', 'Structs.h'), os.path.join(tmp, 'cache.json')
    os.makedirs(os.path.join(tmp, 'build'))
    for name, text in UNITS.items():
        os.makedirs(os.path.join(tmp, 'queue', 'matched', name))
        open(os.path.join(tmp, 'queue', 'matched', name, 'candidate.cpp'), 'w').write(text)
    code, said, first = generate()
    if code or not first:
        fails.append('1: exit %s: %s' % (code, said[-600:]))
    else:
        for want in ('int nFirst;', 'struct Things\n{\n    char _unk0x00[0x10];', 'Things tThings;', 'typedef void (*Callback_2)', 'Id_2 nId;', 'Callback_2 pfn;'):
            if want not in first:
                fails.append('1: the header lacks "%s"' % want)
        if 'using Things' in first:
            fails.append('1: the alias of a namespace type is in the header')
    # the compiler refuses the next header
    real = H.compile_unit
    H.compile_unit = lambda src, obj, extra=(): (False, 'Structs.h(1): error C2065: made up') if 'selfcheck' in src else real(src, obj, extra)
    os.makedirs(os.path.join(tmp, 'queue', 'matched', '000000004'))
    open(os.path.join(tmp, 'queue', 'matched', '000000004', 'candidate.cpp'), 'w').write('struct Holder_4\n{\n    int a;\n};\nint f(Holder_4* p) { return p->a; }\n')
    code, said, second = generate()
    H.compile_unit = real
    if not code or second != first or 'does not compile' not in said:
        fails.append('2: a failed header: exit %s, %s: %s' % (code, 'the old one stays' if second == first else 'the old one was replaced', said[-300:]))
    code, said, third = generate()
    if code or 'Holder_4' not in (third or ''):
        fails.append('2: the next good header did not go in: exit %s: %s' % (code, said[-300:]))
finally:
    H.ROOT, H.OUT, H.CACHE = saved
    shutil.rmtree(tmp, ignore_errors=True)
if fails:
    print('\n'.join('FAIL ' + f for f in fails))
    sys.exit(1)
print('ok: namespace aliases stay out, plain ones go in, and a header that fails to compile changes nothing')
