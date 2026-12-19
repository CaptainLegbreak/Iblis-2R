"""Cloud experiment: vtable-emission variants for adjustor thunks with undefined override."""
import os, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
from common import compile_unit, Obj, undecorate_base
import capstone

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)

VARIANTS = {
    'ctor_defined': '''struct ColA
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
ColD::ColD() {}
''',
    'anchor_defined': '''struct ColA2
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
    virtual void Anchor();
};
void ColD2::Anchor() {}
''',
    'pad8': '''struct ColA3
{
    virtual void G();
    char pad[8];
};
struct ColB3
{
    virtual void G();
};
struct ColD3 : ColA3, ColB3
{
    void G() override;
    ColD3();
};
ColD3::ColD3() {}
''',
    'pad24': '''struct ColA4
{
    virtual void G();
    char pad[16];
};
struct ColB4
{
    virtual void G();
};
struct ColD4 : ColA4, ColB4
{
    void G() override;
    ColD4();
};
ColD4::ColD4() {}
''',
    'pad320': '''struct ColA5
{
    virtual void G();
    char pad[312];
};
struct ColB5
{
    virtual void G();
};
struct ColD5 : ColA5, ColB5
{
    void G() override;
    ColD5();
};
ColD5::ColD5() {}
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
            print('  fn %-50s base=%-22s len=%d bytes %s' % (s['name'], undecorate_base(s['name']), len(data), data.hex(' ')), flush=True)
        for sec in obj.sections:
            for off, idx, kind in sec['relocs']:
                t = obj.symbols.get(idx)
                if t and ('W7' in t['name'] or 'WB' in t['name']):
                    print('  reloc %s+%#x %s -> %s' % (sec['name'], off, kind, t['name']), flush=True)
    print('=== DONE ===', flush=True)


if __name__ == '__main__':
    main()
