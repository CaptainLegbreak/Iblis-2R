"""Cloud experiment: W7 adjustor thunks (colliding overrides, undefined) and plain sub forms."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj, undecorate_base
import capstone

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

VARIANTS = {
    'collide_undef': '''struct ColA
{
    virtual void G();
};
struct ColB
{
    virtual void G();
};
struct ColD : ColA, ColB
{
    void G() override;
    ColD();
};
void* operator new(unsigned long long nSize);
ColD* makeColD()
{
    return new ColD;
}
''',
    'collide_defined': '''struct ColA2
{
    virtual void G();
};
struct ColB2
{
    virtual void G();
};
struct ColD2 : ColA2, ColB2
{
    void G() override;
};
void ColD2::G() {}
ColD2* makeColD2();
void* operator new(unsigned long long nSize);
ColD2* makeColD2()
{
    return new ColD2;
}
''',
    'collide_pad24': '''struct ColA3
{
    virtual void G();
    char pad[16];
};
struct ColB3
{
    virtual void G();
};
struct ColD3 : ColA3, ColB3
{
    void G() override;
};
void ColD3::G() {}
ColD3* makeColD3();
void* operator new(unsigned long long nSize);
ColD3* makeColD3()
{
    return new ColD3;
}
''',
    'collide_dtor_undef': '''struct ColA4
{
    virtual ~ColA4();
    virtual void G();
};
struct ColB4
{
    virtual ~ColB4();
    virtual void G();
};
struct ColD4 : ColA4, ColB4
{
    ~ColD4() override;
    void G() override;
    ColD4();
};
void* operator new(unsigned long long nSize);
ColD4* makeColD4()
{
    return new ColD4;
}
''',
    'collide_dtor_defined': '''struct ColA5
{
    virtual ~ColA5();
    virtual void G();
};
struct ColB5
{
    virtual ~ColB5();
    virtual void G();
};
struct ColD5 : ColA5, ColB5
{
    ~ColD5() override;
    void G() override;
};
ColA5::~ColA5() {}
ColB5::~ColB5() {}
ColD5::~ColD5() {}
void* operator new(unsigned long long nSize);
ColD5* makeColD5()
{
    return new ColD5;
}
''',
    'minus_eq': '''void callee(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409328C0
// 0x00000001409327F0
void sub_00000001409327F0(char* pThis, void* p2, void* p3, void* p4)
{
    pThis -= 8;
    callee(pThis, p2, p3, p4);
}
''',
    'minus_eq_ull': '''void callee(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409328C0
// 0x00000001409327F0
void sub_00000001409327F0(char* pThis, void* p2, void* p3, void* p4)
{
    unsigned long long n = (unsigned long long)pThis;
    n -= 8;
    callee((char*)n, p2, p3, p4);
}
''',
    'intptr_sub': '''void callee(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409328C0
// 0x00000001409327F0
void sub_00000001409327F0(char* pThis, void* p2, void* p3, void* p4)
{
    long long n = (long long)pThis - 8;
    callee((char*)n, p2, p3, p4);
}
''',
    'local_ptr': '''void callee(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409328C0
// 0x00000001409327F0
void sub_00000001409327F0(char* pThis, void* p2, void* p3, void* p4)
{
    char* p = pThis - 8;
    callee(p, p2, p3, p4);
}
''',
    'mi_cast': '''struct MiA { void F(char* p2, void* p3, void* p4); };
struct MiB { char pad[16]; };
struct MiD : MiA, MiB {};
// 0x00000001409327F0
void sub_00000001409327F0(char* pThis, void* p2, void* p3, void* p4)
{
    MiB* pB = (MiB*)pThis;
    ((MiD*)pB)->F(p2, p3, p4);
}
''',
}


def main():
    wd = os.path.join(os.getcwd(), 'work', 'exp_thunks')
    os.makedirs(wd, exist_ok=True)
    for name, src in VARIANTS.items():
        print('=== VARIANT %s ===' % name, flush=True)
        sp = os.path.join(wd, name + '.cpp')
        op = os.path.join(wd, name + '.obj')
        open(sp, 'w').write(src)
        ok, out = compile_unit(sp, op)
        if not ok:
            print('COMPILE FAIL:', out[-600:], flush=True)
            continue
        obj = Obj(op)
        for s in obj.symbols.values():
            if s['sec'] <= 0 or s['type'] != 0x20:
                continue
            sec = obj.sections[s['sec'] - 1]
            later = [x['value'] for x in obj.symbols.values()
                     if x['sec'] == s['sec'] and x['value'] > s['value'] and x['cls'] in (2, 3, 6)]
            end = min(later) if later else len(sec['data'])
            data = sec['data'][s['value']:end]
            show = ('sub_' in s['name'] or 'W7' in s['name'] or 'G@' in s['name'] or 'ColD' in s['name'])
            if not show:
                continue
            print('  fn %-56s base=%-24s len=%d bytes %s' % (s['name'], undecorate_base(s['name']), len(data), data.hex(' ')), flush=True)
            for ins in md.disasm(data, 0):
                print('      %04x: %-8s %s' % (ins.address, ins.mnemonic, ins.op_str), flush=True)
        for sec in obj.sections:
            for off, idx, kind in sec['relocs']:
                t = obj.symbols.get(idx)
                if t and ('W7' in t['name'] or '??_E' in t['name']):
                    print('  reloc %s+%#x %s -> %s' % (sec['name'], off, kind, t['name']), flush=True)
    print('=== DONE ===', flush=True)


if __name__ == '__main__':
    main()
