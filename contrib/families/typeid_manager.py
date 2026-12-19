"""Generated managers for type-erased values (cases 196 and 212).

These are the managers of type-erased pointer values.  Each manager answers
operation queries: 0/1 copy the payload, 3 compares the stored pointer with
the argument, 4/5 return the pointer, 6/7 install the manager and copy the
payload, and 8 describes the type through the shared type-id function.

  python contrib/families/typeid_manager.py scan
  python contrib/families/typeid_manager.py gen VA
"""
import re, struct, sys
import capstone
from familylib import image, functions, taken, short, full, BASE

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def rip_target(ins):
    m = re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]', ins.op_str)
    if not m:
        return None
    d = int(m.group(2), 16)
    return ins.address + ins.size + (d if m.group(1) == '+' else -d)


def parse(img, va, ln):
    if ln not in (196, 212, 216):
        return None
    data = img.read(va - BASE, ln)
    ins = list(md.disasm(data[:64], va))
    mn = [i.mnemonic for i in ins]
    if mn[:10] == ['push', 'sub', 'mov', 'cmp', 'ja', 'movsxd', 'lea',
                   'mov', 'add', 'jmp']:
        wrapper = False
        if ln != 196:
            return None
    elif mn[:10] == ['push', 'sub', 'mov', 'cmp', 'ja', 'lea', 'movsxd',
                     'mov', 'add', 'jmp']:
        wrapper = True
        if ln not in (212, 216):
            return None
    else:
        return None
    # Jump table entries are the last 0x24 bytes, relative to the image base.
    table = struct.unpack('<9i', data[-0x24:])
    target = lambda n: BASE + table[n]
    # Every function calls exactly one type-id helper twice, in case 8.
    calls = []
    la = list(md.disasm(data[:-0x24], va))
    for i in la:
        if i.mnemonic == 'call' and i.op_str.startswith('0x'):
            calls.append(int(i.op_str, 16))
    helpers = sorted(set(calls))
    if len(helpers) != 1 or len(calls) != 2:
        return None
    helper = helpers[0]
    # Case 3 compares the held value with the argument; pointer, int or char.
    block3 = target(3)
    ins3 = list(md.disasm(img.read(block3 - BASE, 48), block3))
    text3 = ' '.join('%s %s' % (i.mnemonic, i.op_str) for i in ins3[:7])
    if 'cmp qword ptr [rdx + 8], rbx' in text3:
        cmp = 'ptr'
    elif 'movzx' in text3 and 'cmp byte ptr [rdx], cl' in text3:
        cmp = 'char'
    elif 'mov ecx, dword ptr [rbx]' in text3 and 'cmp dword ptr [rdx], ecx' in text3:
        cmp = 'int'
    elif 'mov rcx, qword ptr [rbx]' in text3 and 'cmp qword ptr [rdx], rcx' in text3:
        cmp = 'qword'
    else:
        return None
    if wrapper:
        # Case 6 block chooses the paired manager by the operation.
        block = target(6)
        ins6 = list(md.disasm(img.read(block - BASE, 48), block))
        leas = [rip_target(i) for i in ins6 if i.mnemonic == 'lea']
        leas = [x for x in leas if x is not None]
        if len(leas) != 2 or leas[1] != va:
            return None
        other = leas[0]
        if other == va:
            return None
        kind = 212 if ln == 212 else 216
        return dict(kind=kind, helper=helper, other=other, cmp=cmp)
    return dict(kind=196, helper=helper, cmp=cmp)


def gen_source(va, info):
    S, V = short(va), full(va)
    H = full(info['helper'])
    fn = 'sub_%s' % V
    body_cases = []
    cmp = info['cmp']
    if cmp == 'ptr':
        compare = 'pSrc->pFunctor == pDst ? pDst : nullptr'
    elif cmp == 'char':
        compare = '*static_cast<char*>(pSrc->pFunctor) == *static_cast<char*>(pDst) ? pDst : nullptr'
    elif cmp == 'qword':
        compare = '*static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr'
    else:
        compare = '*static_cast<int*>(pSrc->pFunctor) == *static_cast<int*>(pDst) ? pDst : nullptr'
    if info['kind'] in (212, 216):
        other = 'sub_%s' % full(info['other'])
        cases = '''    case 6:
    case 7:
        static_cast<Storage_%s*>(pDst)->pfManager = nOp == 6 ? (void*)&%s : (void*)&%s;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_%s*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return %s;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_%s*>(pDst) = Info_%s(sub_%s(), sub_%s(), Name_%s());
        return nullptr;
    }''' % (S, fn, other, S, compare, S, S, H, H, S)
    else:
        cases = '''    case 6:
    case 7:
        static_cast<Storage_%s*>(pDst)->pfManager = (void*)&%s;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_%s*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return %s;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_%s*>(pDst) = Info_%s(sub_%s(), sub_%s(), Name_%s());
        return nullptr;
    }''' % (S, fn, S, compare, S, S, H, H, S)
    decl = ''
    if info['kind'] in (212, 216):
        O, SO = full(info['other']), short(info['other'])
        decl = 'struct Storage_%s;\nvoid* sub_%s(int nOp, Storage_%s* pSrc, void* pDst);   // 0x%s\n\n' % (SO, O, SO, O)
    return decl + '''int sub_%s();   // 0x%s

struct Name_%s
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_%s() : pData(nullptr), nSize(0) {}
};
struct Info_%s
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_%s tName;                          // 0x08

    Info_%s(int nSignature, int nType, Name_%s tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_%s
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x%s
void* sub_%s(int nOp, Storage_%s* pSrc, void* pDst)
{
    switch (nOp)
    {
%s
    }
    return nullptr;
}
''' % (H, H, S, S, S, S, S, S, S, V, V, S, cases)


def main():
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for e in functions():
            v = int(e[0], 16)
            if short(v) in busy:
                continue
            if parse(img, v, e[1]):
                print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        va = int(sys.argv[2], 16)
        ln = dict((int(e[0], 16), e[1]) for e in functions())[va]
        info = parse(img, va, ln)
        if info is None:
            sys.stderr.write('shape not handled\n')
            sys.exit(1)
        sys.stdout.write(gen_source(va, info))
    else:
        sys.stderr.write('usage: scan | gen VA\n')
        sys.exit(2)


if __name__ == '__main__':
    main()
