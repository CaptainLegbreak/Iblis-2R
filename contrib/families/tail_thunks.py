"""Tiny tail-jump thunks, using source shapes already verified in the matched queue.

Handled shapes:
  jmp target                                 -> void f() { target(); }
  mov rax, [rcx]; jmp [rax + disp]           -> virtual call tail thunk (gen2 template)
  jmp qword ptr [rip + disp]                 -> call through global function pointer
  sub/add rcx, imm; jmp target               -> this-adjusting thunk (autogen template)
  xor r8d,r8d / xor r9d,r9d / xor edx,edx / xor ecx,ecx; jmp target
  mov dl,1 / mov cl,1 / mov r9b,1 / mov r8d,imm / mov r9,r8 / mov r8,[rdx]; jmp target
  add rcx, imm; jmp qword ptr [rip + disp]
  mov rcx, [rcx]; jmp qword ptr [rip + disp]

  python contrib/families/tail_thunks.py scan
  python contrib/families/tail_thunks.py gen VA
"""
import re, sys
import capstone
from familylib import image, functions, taken, short, full, fn_name, data_name, BASE

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)


def rip_target(i):
    m = re.search(r'rip ([+-]) (0x[0-9a-f]+)', i.op_str)
    d = int(m.group(2), 16)
    return i.address + i.size + (d if m.group(1) == '+' else -d)


def parse(img, va, ln):
    ins = list(md.disasm(img.read(va - BASE, ln), va))
    if not ins:
        return None
    t = [(i.mnemonic + ' ' + i.op_str).strip() for i in ins]
    # one instruction
    if len(ins) == 1 and ins[0].mnemonic == 'jmp':
        if ins[0].op_str.startswith('0x'):
            return ('jmp', int(ins[0].op_str, 16))
        if ins[0].op_str.startswith('qword ptr [rip'):
            return ('ifunc', rip_target(ins[0]))
        return None
    if len(ins) != 2 or ins[1].mnemonic != 'jmp':
        return None
    # mov rax, [rcx]; jmp [rax + disp]
    if t[0] == 'mov rax, qword ptr [rcx]' and t[1].startswith('jmp qword ptr [rax + '):
        m = re.search(r'\[rax \+ (0x[0-9a-f]+)\]', t[1])
        if m:
            return ('vcall', int(m.group(1), 16))
    # onearg-adjust then direct jmp
    m = re.fullmatch(r'(sub|add) rcx, (0x[0-9a-f]+|\d+)', t[0])
    if m and t[1].startswith('jmp 0x'):
        imm = int(m.group(2), 0)
        delta = -imm if m.group(1) == 'sub' else imm
        return ('this', delta, int(ins[1].op_str, 16))
    # zero/constant register then direct jmp
    if t[1].startswith('jmp 0x'):
        target = int(ins[1].op_str, 16)
        if t[0] == 'xor r8d, r8d': return ('xor8', target)
        if t[0] == 'xor r9d, r9d': return ('xor9', target)
        if t[0] == 'xor edx, edx': return ('xoredx', target)
        if t[0] == 'xor ecx, ecx': return ('xorecx', target)
        if t[0] == 'mov dl, 1': return ('movdl1', target)
        if t[0] == 'mov cl, 1': return ('movcl1', target)
        if t[0] == 'mov r9b, 1': return ('movr9b1', target)
        m = re.fullmatch(r'mov r8d, (0x[0-9a-f]+|\d+)', t[0])
        if m: return ('movr8imm', target, int(m.group(1), 0))
        if t[0] == 'mov r9, r8': return ('movr9r8', target)
        if t[0] == 'mov r8, qword ptr [rdx]': return ('movr8rdx', target)
    # adjust rcx then indirect through global pointer
    if t[1].startswith('jmp qword ptr [rip'):
        g = rip_target(ins[1])
        m = re.fullmatch(r'add rcx, (0x[0-9a-f]+|\d+)', t[0])
        if m: return ('addrcx_ifunc', g, int(m.group(1), 0))
        if t[0] == 'mov rcx, qword ptr [rcx]': return ('movrcx_ifunc', g)
    return None


DIFF = '// iblis: differs only used here through its pointer-argument ABI'


def declfn(va, proto_args, ret='void'):
    T = fn_name(va)
    if not T:
        raise SystemExit('no usable established symbol name for 0x%X' % va)
    return '%s %s(%s);   // 0x%s\n%s' % (ret, T, proto_args, full(va), DIFF), T


def declg(va, typ='char[]'):
    G = data_name(va)
    if not G:
        raise SystemExit('no usable established symbol name for 0x%X' % va)
    return 'extern %s %s;   // 0x%s\n%s' % (typ, G, full(va), DIFF), G


def decl_fnptr(va, params=''):
    G = data_name(va)
    if not G:
        raise SystemExit('no usable established symbol name for 0x%X' % va)
    return 'extern void (*%s)(%s);   // 0x%s\n%s' % (G, params, full(va), DIFF), G


def gen(va, kind, *a):
    V = full(va)
    if kind == 'jmp':
        d, T = declfn(a[0], '')
        return '\n'.join([
            '// Written by port/autogen.py from the disassembly.', '', d, '',
            '// 0x%s' % V, 'void sub_%s()' % V, '{',
            '    %s();' % T, '}'])
    if kind == 'vcall':
        disp = a[0]
        return '\n'.join([
            '// Written by port/gen2.py from the disassembly.', '',
            'typedef void (*PFN_sub_%s)(void*, void*, void*, void*);' % V, '',
            '// 0x%s' % V, 'void sub_%s(char* pThis, void* p2, void* p3, void* p4)' % V, '{',
            '    char* pObject = pThis;',
            '    (*(PFN_sub_%s*)(*(char**)pObject + %d))(pObject, p2, p3, p4);' % (V, disp),
            '}'])
    if kind == 'ifunc':
        d, G = decl_fnptr(a[0])
        return '\n'.join([
            'typedef void (*D2Callback%s)();' % V, d, '',
            '// Calls the function in the global pointer at 0x%s with the caller\'s arguments.' % full(a[0]),
            '// 0x%s' % V, 'void sub_%s()' % V, '{',
            '    %s();' % G, '}'])
    if kind == 'this':
        delta, Tva = a
        d, T = declfn(Tva, 'char* pThis, void* p2, void* p3, void* p4')
        expr = 'pThis + %d' % delta if delta >= 0 else 'pThis - %d' % (-delta)
        return '\n'.join([
            '// Written by port/autogen.py from the disassembly.', '', d, '',
            '// 0x%s' % V,
            'void sub_%s(char* pThis, void* p2, void* p3, void* p4)' % V, '{',
            '    %s(%s, p2, p3, p4);' % (T, expr), '}'])
    if kind == 'xor8':
        d, T = declfn(a[0], 'void* p1, void* p2, int n3')
        return '\n'.join([
            d, '', '// 0x%s' % V, 'void sub_%s(void* p1, void* p2)' % V, '{',
            '    %s(p1, p2, 0);' % T, '}'])
    if kind == 'xor9':
        d, T = declfn(a[0], 'void* p1, void* p2, void* p3, int n4')
        return '\n'.join([
            d, '', '// 0x%s' % V, 'void sub_%s(void* p1, void* p2, void* p3)' % V, '{',
            '    %s(p1, p2, p3, 0);' % T, '}'])
    if kind == 'xoredx':
        d, T = declfn(a[0], 'void* pArg, int nArg')
        return '\n'.join([
            d, '', '// Forwards to 0x%s with a fixed second argument.' % full(a[0]),
            '// 0x%s' % V, 'void sub_%s(void* pArg)' % V, '{',
            '    %s(pArg, 0);' % T, '}'])
    if kind == 'xorecx':
        d, T = declfn(a[0], 'void* p1')
        return '\n'.join([
            d, '', '// 0x%s' % V, 'void sub_%s()' % V, '{',
            '    %s(nullptr);' % T, '}'])
    if kind in ('movdl1', 'movcl1', 'movr9b1'):
        if kind == 'movdl1':
            decl, T = declfn(a[0], 'void* pArg, bool bFlag')
            sig = 'void sub_%s(void* pArg)' % V
            call = '%s(pArg, true);' % T
        elif kind == 'movcl1':
            decl, T = declfn(a[0], 'bool bFlag')
            sig = 'void sub_%s()' % V
            call = '%s(true);' % T
        else:
            decl, T = declfn(a[0], 'void* p1, void* p2, void* p3, bool bFlag')
            sig = 'void sub_%s(void* p1, void* p2, void* p3)' % V
            call = '%s(p1, p2, p3, true);' % T
        return '\n'.join([decl, '', '// 0x%s' % V, sig, '{', '    ' + call, '}'])
    if kind == 'movr8imm':
        Tva, imm = a
        d, T = declfn(Tva, 'void* p1, void* p2, int n3')
        return '\n'.join([
            d, '', '// 0x%s' % V, 'void sub_%s(void* p1, void* p2)' % V, '{',
            '    %s(p1, p2, %d);' % (T, imm & 0xffffffff), '}'])
    if kind == 'movr9r8':
        d, T = declfn(a[0], 'void* p1, void* p2, void* p3, void* p4')
        return '\n'.join([
            d, '', '// 0x%s' % V, 'void sub_%s(void* p1, void* p2, void* p3)' % V, '{',
            '    %s(p1, p2, p3, p3);' % T, '}'])
    if kind == 'movr8rdx':
        d, T = declfn(a[0], 'void* p1, void* p2, void* p3')
        return '\n'.join([
            d, '', '// 0x%s' % V, 'void sub_%s(void* p1, void** p2)' % V, '{',
            '    %s(p1, p2, *p2);' % T, '}'])
    if kind == 'addrcx_ifunc':
        off = a[1]
        d, G = decl_fnptr(a[0], 'void*, void*, void*, void*')
        return '\n'.join([
            'typedef void (*PFN_sub_%s)(void*, void*, void*, void*);' % V, d, '',
            '// 0x%s' % V, 'void sub_%s(char* pThis, void* p2, void* p3, void* p4)' % V, '{',
            '    %s(pThis + %d, p2, p3, p4);' % (G, off), '}'])
    if kind == 'movrcx_ifunc':
        d, G = decl_fnptr(a[0], 'void*, void*, void*, void*')
        return '\n'.join([
            'typedef void (*PFN_sub_%s)(void*, void*, void*, void*);' % V, d, '',
            '// 0x%s' % V, 'void sub_%s(void** p1, void* p2, void* p3, void* p4)' % V, '{',
            '    %s(*p1, p2, p3, p4);' % G, '}'])
    raise SystemExit('unhandled kind %s' % kind)


if __name__ == '__main__':
    img = image()
    if sys.argv[1:2] == ['scan']:
        busy = taken()
        for va, ln, *_ in functions():
            v = int(va, 16)
            if short(v) not in busy:
                r = parse(img, v, ln)
                if r:
                    try:
                        gen(v, *r)
                    except SystemExit:
                        continue
                    print('0x%X' % v)
    elif sys.argv[1:2] == ['gen']:
        v = int(sys.argv[2], 16)
        ln = next(f[1] for f in functions() if int(f[0], 16) == v)
        r = parse(img, v, ln)
        if not r:
            sys.exit('0x%X is not a handled tail thunk' % v)
        print(gen(v, *r))
    else:
        sys.exit(__doc__)
