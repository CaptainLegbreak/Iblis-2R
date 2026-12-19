"""Cloud experiment: find how MSVC emits adjustor thunks (all symbols and vtable relocations)."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj, undecorate_base
import capstone

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

VARIANTS = {
    'adj_plain': '''struct AdjA
{
    virtual void SlotA();
};
struct AdjB
{
    virtual void SlotB();
};
struct AdjD : AdjA, AdjB
{
    void SlotB() override;
};
void AdjD::SlotB() {}
AdjD* makeAdjD();
void* operator new(unsigned long long nSize);
AdjD* makeAdjD()
{
    return new AdjD;
}
''',
    'adj_dtor': '''struct AdjA2
{
    virtual ~AdjA2();
    virtual void SlotA();
};
struct AdjB2
{
    virtual ~AdjB2();
    virtual void SlotB();
};
struct AdjD2 : AdjA2, AdjB2
{
    virtual ~AdjD2();
    void SlotB() override;
};
AdjA2::~AdjA2() {}
AdjB2::~AdjB2() {}
AdjD2::~AdjD2() {}
void AdjD2::SlotB() {}
AdjD2* makeAdjD2();
void* operator new(unsigned long long nSize);
AdjD2* makeAdjD2()
{
    return new AdjD2;
}
''',
    'adj_dllexport': '''struct __declspec(dllexport) AdjA3
{
    virtual void SlotA();
};
struct __declspec(dllexport) AdjB3
{
    virtual void SlotB();
};
struct __declspec(dllexport) AdjD3 : AdjA3, AdjB3
{
    void SlotB() override;
};
void AdjD3::SlotB() {}
AdjD3* makeAdjD3();
void* operator new(unsigned long long nSize);
AdjD3* makeAdjD3()
{
    return new AdjD3;
}
''',
    'adj_unused_override': '''struct AdjA4
{
    virtual void SlotA();
};
struct AdjB4
{
    virtual void SlotB();
    virtual void SlotB2();
};
struct AdjD4 : AdjA4, AdjB4
{
    void SlotB() override;
};
void AdjD4::SlotB() {}
void takeB4(AdjB4* pB)
{
    pB->SlotB();
    pB->SlotB2();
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
            print('COMPILE FAIL:', out[-1200:], flush=True)
            continue
        obj = Obj(op)
        print('-- all symbols mentioning Adj or thunk --', flush=True)
        for s in obj.symbols.values():
            n = s['name']
            if 'Adj' in n or n.startswith('??_9') or 'W' in n.split('@@')[-1][:2]:
                print('  sym %-64s sec=%d cls=%d type=%02X val=%d' % (n, s['sec'], s['cls'], s['type'], s['value']), flush=True)
        print('-- function symbols --', flush=True)
        for s in obj.symbols.values():
            if s['sec'] <= 0 or s['type'] != 0x20:
                continue
            sec = obj.sections[s['sec'] - 1]
            later = [x['value'] for x in obj.symbols.values()
                     if x['sec'] == s['sec'] and x['value'] > s['value'] and x['cls'] in (2, 3, 6)]
            end = min(later) if later else len(sec['data'])
            data = sec['data'][s['value']:end]
            print('  fn %-56s sec=%s len=%d bytes %s' % (s['name'], sec['name'], len(data), data.hex(' ')), flush=True)
        print('-- data sections with relocations --', flush=True)
        for sec in obj.sections:
            if sec['name'].startswith(('.text', '.pdata', '.xdata', '.debug')) or not sec['relocs']:
                continue
            print('  sec %s len=%d' % (sec['name'], len(sec['data'])), flush=True)
            for off, idx, kind in sec['relocs']:
                t = obj.symbols.get(idx)
                print('    +%#04x %-7s -> %s' % (off, kind, t['name'] if t else idx), flush=True)
    print('=== DONE ===', flush=True)


if __name__ == '__main__':
    main()
