"""Cloud experiment: compile compiler-thunk source shapes and print their symbols and bytes."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj, undecorate_base
import capstone

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

VARIANTS = {
    'vcall_global': '''struct VCx
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};
void (VCx::*volatile gpVcall)(void) = &VCx::Slot2;
''',
    'vcall_call': '''struct VCy
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};
void useVy(Vcy* pObj, void (Vcy::*pMethod)());
void callVy(Vcy* pObj)
{
    useVy(pObj, &Vcy::Slot2);
}
''',
    'adjustor_basic': '''struct AdjA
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
''',
    'adjustor_three': '''struct AdjA2
{
    virtual void F0();
    virtual void F1();
};
struct AdjB2
{
    virtual void G0();
    virtual void G1();
};
struct AdjD2 : AdjA2, AdjB2
{
    void G1() override;
};
void AdjD2::G1() {}
''',
    'adjustor_used': '''struct AdjA3
{
    virtual void SlotA3();
    virtual void SlotA3b();
};
struct AdjB3
{
    virtual void SlotB3();
};
struct AdjD3 : AdjA3, AdjB3
{
    void SlotB3() override;
};
void AdjD3::SlotB3() {}
void useAdjD3(AdjD3* pObj)
{
    AdjB3* pB = pObj;
    pB->SlotB3();
}
''',
}


def dump_symbols(obj_path):
    obj = Obj(obj_path)
    out = []
    for s in obj.symbols.values():
        if s['sec'] <= 0 or s['cls'] not in (2, 3, 6):
            continue
        sec = obj.sections[s['sec'] - 1]
        if not sec['name'].startswith('.text') or 'ch' not in sec:
            continue
        later = [x['value'] for x in obj.symbols.values()
                 if x['sec'] == s['sec'] and x['value'] > s['value'] and x['cls'] in (2, 3, 6)]
        end = min(later) if later else len(sec['data'])
        data = sec['data'][s['value']:end]
        if not data:
            continue
        out.append((s['name'], undecorate_base(s['name']), s['type'], data, sec['relocs']))
    return out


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
        for raw, base, typ, data, relocs in dump_symbols(op):
            print('  sym %-60s base=%-40s type=%02X len=%d' % (raw, base, typ, len(data)), flush=True)
            print('      bytes %s' % data.hex(' '), flush=True)
            for ins in md.disasm(data, 0):
                print('      %04x: %-8s %s' % (ins.address, ins.mnemonic, ins.op_str), flush=True)
            rel = [r for r in relocs if 0 <= r[0] - 0 < len(data)]
            for off, idx, kind in rel:
                sym = None
                print('      reloc +%#x %s idx=%s' % (off, kind, idx), flush=True)
            print('', flush=True)
    print('=== DONE ===', flush=True)


if __name__ == '__main__':
    main()
