"""Cloud experiment: pointer-to-member adjustor thunk source shapes."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj, undecorate_base

VARIANTS = {
    'pmf_defined': '''struct AdjA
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
void (AdjD::*volatile gpD)(void) = &AdjD::SlotB;
''',
    'pmf_undefined': '''struct AdjA2
{
    virtual void SlotA();
};
struct AdjB2
{
    virtual void SlotB();
};
struct AdjD2 : AdjA2, AdjB2
{
    void SlotB() override;
};
void (AdjD2::*volatile gpD2)(void) = &AdjD2::SlotB;
''',
    'pmf_pad16': '''struct AdjA3
{
    virtual void SlotA();
    void* pPad;
};
struct AdjB3
{
    virtual void SlotB();
};
struct AdjD3 : AdjA3, AdjB3
{
    void SlotB() override;
};
void (AdjD3::*volatile gpD3)(void) = &AdjD3::SlotB;
''',
    'pmf_undef_pad': '''struct AdjA4
{
    virtual void SlotA();
    char aPad[16];
};
struct AdjB4
{
    virtual void SlotB();
};
struct AdjD4 : AdjA4, AdjB4
{
    void SlotB() override;
};
void (AdjD4::*volatile gpD4)(void) = &AdjD4::SlotB;
''',
    'nonvirt_pmf': '''struct A5
{
    void F();
};
struct B5
{
    virtual void G();
};
struct D5 : A5, B5
{
    void H();
};
void (D5::*volatile gpD5)(void) = &D5::H;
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
        for s in obj.symbols.values():
            if s['sec'] <= 0 or s['type'] != 0x20:
                continue
            sec = obj.sections[s['sec'] - 1]
            later = [x['value'] for x in obj.symbols.values()
                     if x['sec'] == s['sec'] and x['value'] > s['value'] and x['cls'] in (2, 3, 6)]
            end = min(later) if later else len(sec['data'])
            data = sec['data'][s['value']:end]
            print('  fn %-56s base=%-24s len=%d bytes %s' % (s['name'], undecorate_base(s['name']), len(data), data.hex(' ')), flush=True)
        for sec in obj.sections:
            for off, idx, kind in sec['relocs']:
                t = obj.symbols.get(idx)
                if t and ('W7' in t['name'] or 'W8' in t['name'] or 'SlotB' in t['name']):
                    print('  reloc %s+%#x %s -> %s' % (sec['name'], off, kind, t['name']), flush=True)
    print('=== DONE ===', flush=True)


if __name__ == '__main__':
    main()
