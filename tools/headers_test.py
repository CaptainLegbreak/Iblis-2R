#!/usr/bin/env python3
"""Checks for headers.py's aliases and for the header it leaves behind. Run after changing it.

Nine small units in a temp tree stand in for queue/matched; nothing in the repo is touched.
1. An alias of a type from a namespace (0x140562220's `using ... = entt::...`) stays out, also when a proved member has
   that type: the type gets a definition by size alone and the header compiles. Plain aliases, function pointers, pointers to members
   and an alias that names a type inside one of the unit's own structs still go in.
   `Size` stays the plain type in a member whose own source defines it so, though another source has a struct Size, and
   jmp_buf, an array of a C library type the header doesn't include, gets a size-only definition.
   A fixed-width type a source takes from <stdint.h> gets the header its typedef, once and only when a member or a
   function pointer is written with it; a source's own typedef of one stays as it wrote it.
2. Must fail: a header that does not compile. Exit code 1, and the old header is untouched.
"""
import io, os, re, shutil, sys, tempfile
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
""",
    '000000005': """using Size = unsigned long long;
typedef void (*Resize_5)(Size nSize);
struct Holder_5
{
    Size nBuckets;
    const Size* pEnd;
    int Size;
    Resize_5 pfn;
};
void f(Holder_5* p) { p->nBuckets = *p->pEnd + p->Size; p->pfn(p->nBuckets); }
""",
    '000000006': """struct Size { unsigned char nWidth, nHeight; };
struct Box_6
{
    int nId;
    Size tSize;
};
int f(Box_6* p) { return p->nId + p->tSize.nWidth + p->tSize.nHeight; }
""",
    '000000007': """typedef struct __declspec(align(16)) _SETJMP_FLOAT128 { unsigned __int64 Part[2]; } SETJMP_FLOAT128;
typedef SETJMP_FLOAT128 jmp_buf[16];
struct Guard_7
{
    jmp_buf tJump;
    int nError;
};
int f(Guard_7* p) { return p->nError + (int)p->tJump[0].Part[0]; }
""",
    '000000008': """typedef unsigned int Word_8;
typedef Word_8 Block_8[4];
struct Holder_8
{
    Block_8 tBlock;
};
unsigned int f(Holder_8* p) { return p->tBlock[1]; }
""",
    '000000009': """#include <stdint.h>
typedef unsigned __int64 uint64_t;
struct Holder_9
{
    int16_t aIds[8];
    uint8_t nKind;
    uint64_t nBig;
    int nLast;
};
int f(Holder_9* p) { int64_t n = p->nBig; return p->aIds[1] + p->nKind + (int)n + p->nLast; }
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
        for want in ('unsigned long long nBuckets;', 'const unsigned long long* pEnd;', 'int Size;', '(*Resize_5)(unsigned long long nSize)',
                     'struct Size\n{', 'Size tSize;', 'struct jmp_buf\n{\n    char _unk0x00[0x100];', 'jmp_buf tJump;',
                     'typedef Word_8 Block_8[4];', 'Block_8 tBlock;'):
            if want not in first:
                fails.append('3: the header lacks "%s"' % want)
        for want in ('typedef short int16_t;', 'int16_t aIds[8];', 'typedef unsigned char uint8_t;', 'typedef unsigned __int64 uint64_t;'):
            if first.count(want) != 1:
                fails.append('4: "%s" is in the header %d times' % (want, first.count(want)))
        for unwanted in ('int8_t;', 'int32_t', 'int64_t;'):
            if re.search(r'(?<!u)' + unwanted, first):
                fails.append('4: the header declares %s, which nothing in it uses' % unwanted.rstrip(';'))
        if 'using Size' in first or 'SETJMP_FLOAT128' in first:
            fails.append('3: an alias that collides with a struct, or one of a C library type, is in the header')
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
