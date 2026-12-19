"""Cloud experiment: compile adjustor-thunk source shapes and print their symbols and bytes."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj, undecorate_base
import capstone

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

VARIANTS = {
    'adj_new': '''struct AdjA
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
void* operator new(unsigned long long nSize);
void AdjD::SlotB() {}
AdjD* makeAdjD()
{
    return new AdjD;
}
''',
    'adj_callbase': '''struct AdjA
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
void callAdjB(AdjB* pB)
{
    pB->SlotB();
}
''',
    'adj_global': '''struct AdjA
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
    AdjD() {}
};
void AdjD::SlotB() {}
AdjD g_adjD;
''',
    'adj_pad16': '''struct AdjA16
{
    virtual void SlotA();
    void* pPad0;
};
struct AdjB16
{
    virtual void SlotB();
};
struct AdjD16 : AdjA16, AdjB16
{
    void SlotB() override;
};
void AdjD16::SlotB() {}
void callAdjB16(AdjB16* pB)
{
    pB->SlotB();
}
''',
    'adj_vcall_slots': '''struct VCx
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
};
void (VCx::*volatile gp0)(void) = &VCx::Slot0;
void (VCx::*volatile gp1)(void) = &VCx::Slot1;
void (VCx::*volatile gp2)(void) = &VCx::Slot2;
void (VCx::*volatile gp3)(void) = &VCx::Slot3;
void (VCx::*volatile gp4)(void) = &VCx::Slot4;
void (VCx::*volatile gp5)(void) = &VCx::Slot5;
void (VCx::*volatile gp6)(void) = &VCx::Slot6;
void (VCx::*volatile gp7)(void) = &VCx::Slot7;
void (VCx::*volatile gp8)(void) = &VCx::Slot8;
void (VCx::*volatile gp9)(void) = &VCx::Slot9;
''',
}


def dump_symbols(obj_path):
    obj = Obj(obj_path)
    out = []
    for s in obj.symbols.values():
        if s['sec'] <= 0 or s['cls'] not in (2, 3, 6):
            continue
        sec = obj.sections[s['sec'] - 1]
        if not sec['name'].startswith('.text'):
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
            print('', flush=True)
    print('=== DONE ===', flush=True)


if __name__ == '__main__':
    main()
