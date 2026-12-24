#!/usr/bin/env python3
"""Start a function from a verified twin: another function with the same code here.

  clone_port.py <VA>            writes work/<VA>/clone_draft.cpp (and says which verified function it came from)
  clone_port.py --list          the open functions that have a verified twin

Many functions here are copies of each other: template instantiations, the same accessor for two classes, a helper
compiled into several files. Once relocations are masked (rip-relative displacements, call and tail-call targets,
absolute addresses) their code is identical; only what they call and reference differs. For such a function this
tool takes the twin's verified source, compiles it, and for every relocation reads which address this function uses
at the same offset: each callee or global's marker is moved there (and the declaration takes that address's
established name), and the definition's marker becomes this function's. The draft should match as it stands; check
it like any draft (match.py, then submit.py), and give the definition a better name if you can tell what it does.
"""
import argparse, collections, hashlib, json, os, re, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone
from capstone import x86

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
TOP = BASE + 0x5000000
RELX = {'REL32': 0, 'REL32_1': 1, 'REL32_2': 2, 'REL32_3': 3, 'REL32_4': 4, 'REL32_5': 5}


def masked(img, va, size):
    code = img.read(va - BASE, size)
    norm = bytearray()
    for ins in md.disasm(code, va):
        b = bytearray(ins.bytes)
        if ins.disp_offset and any(op.type == x86.X86_OP_MEM and op.mem.base == x86.X86_REG_RIP for op in ins.operands):
            b[ins.disp_offset:ins.disp_offset + 4] = bytes(4)
        if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
            t = int(ins.op_str, 16)
            if not va <= t < va + size:
                o = ins.imm_offset or 1
                b[o:] = bytes(len(b) - o)
        for op in ins.operands:
            if op.type == x86.X86_OP_IMM and BASE <= (op.imm & 0xFFFFFFFFFFFFFFFF) < TOP and ins.imm_offset:
                b[ins.imm_offset:] = bytes(len(b) - ins.imm_offset)
        norm += b
    return hashlib.sha1(bytes(norm)).hexdigest() + ':%d' % len(norm)


def twins(img):
    """{open VA: verified twin VA}, the twin with the fewest bytes of source."""
    st = queue_state()
    groups = collections.defaultdict(list)
    for v, f in functions().items():
        if f['state'] in ('middleware', 'protected', 'missing'):
            continue
        try:
            groups[masked(img, int(v, 16), f['size'])].append(v)
        except ValueError:
            continue
    out = {}
    for vs in groups.values():
        ver = [v for v in vs if st.get(v, (None,))[0] == 'matched']
        if not ver:
            continue
        ver.sort(key=lambda v: os.path.getsize(os.path.join(Q, 'matched', short(v), 'candidate.cpp')))
        for v in vs:
            if st.get(v, (None,))[0] in (None, 'attempted', 'claimed'):
                out[v] = ver[0]
    return out


def established(va):
    """The name this address goes by in the verified tree or names.csv, or None for a placeholder."""
    import consistency
    reg = consistency.registry()
    e = reg.get('functions', {}).get(va) or reg.get('data', {}).get(va)
    name = e['name'] if e else consistency.names_csv().get(va, {}).get('name')
    return None if not name or consistency.placeholder(name) else name


def port(va, twin, img):
    src_path = os.path.join(Q, 'matched', short(twin), 'candidate.cpp')
    text = open(src_path, encoding='utf-8', errors='replace').read()
    tmp = os.path.join(WORK, '_clone', short(va))
    os.makedirs(tmp, exist_ok=True)
    unit = os.path.join(tmp, 'twin.cpp')
    open(unit, 'w').write(text)
    defs, refs = markers(unit)
    ok, out = compile_unit(unit, os.path.join(tmp, 'twin.obj'))
    if not ok:
        die('the twin %s does not compile here: %s' % (twin, out[-300:]))
    obj = Obj(os.path.join(tmp, 'twin.obj'))
    tname = next((n for n, a in defs.items() if a == int(twin, 16)), None)
    fs = [s for s in obj.functions() if undecorate_base(s['name']) == tname]
    if not fs:
        die('the twin\'s definition %s is not in its object' % tname)
    # the argument setups LTCG dropped at assert sites are not in the image: remove them, as match.py does, so every
    # later offset lines up
    import ltcg
    def marker_for(sym):
        n = undecorate_base(sym['name'])
        return refs.get(n, defs.get(n))
    try:
        o2, recs = ltcg.strip(obj, fs[0], marker_for, ltcg.table())
        if o2 is not None and recs:
            obj = o2
            fs = [s for s in obj.functions() if s['name'] == fs[0]['name']]
    except Exception:
        pass
    sec, start, end = obj.extent(fs[0])
    moves = {}                                       # source name -> (old address, new address)
    for off, idx, kind in sec['relocs']:
        if not start <= off < end or kind not in RELX:
            continue
        name = undecorate_base(obj.symbols[idx]['name'])
        old = refs.get(name) if name in refs else defs.get(name)
        if old is None or name == tname:
            continue
        addend = struct.unpack_from('<i', sec['data'], off)[0]
        at = int(va, 16) + (off - start)
        disp = struct.unpack_from('<i', img.read(at - BASE, 4))[0]
        new = at + 4 + RELX[kind] + disp - addend
        if name in moves and moves[name][1] != new:
            die('%s is used at two addresses here (%#x, %#x): not a twin by name; port it by hand' % (name, moves[name][1], new))
        moves[name] = (old, new)
    # rewrite: markers first, then names (an address with an established name takes it)
    out_text = text
    renames = {}
    for name, (old, new) in moves.items():
        if old == new:
            continue
        out_text = re.sub(r'(//\s*)0x0*%X\b' % old, lambda m: m.group(1) + '0x%016X' % new, out_text, flags=re.I)
        est = established('0x%016X' % new)
        base = name.split('::')[-1]
        if est and est.split('::')[-1] != base:
            renames[base] = est.split('::')[-1]
        elif not est and re.search(r'%X' % old, base, re.I):
            renames[base] = re.sub(r'0*%X' % old, '%016X' % new, base, flags=re.I)
    # addresses named in comments and identifiers, in any spelling (0x1404CEBA0, 0x00000001404CEBA0, _1404CEBA0)
    for name, (old, new) in moves.items():
        if old != new:
            def respell(m, new=new):
                digits = m.group(2)
                return (m.group(1) or '') + ('%016X' % new if len(digits) >= 16 else '%X' % new)
            out_text = re.sub(r'(?<![0-9A-Fa-f])(0x)?(0*%X)(?![0-9A-Fa-f])' % old, respell, out_text, flags=re.I)
    out_text = re.sub(r'(^\s*//\s*)0x0*%s\s*$' % short(twin), lambda m: m.group(1) + va, out_text, flags=re.M | re.I)
    est = established(va)
    tbase = tname.split('::')[-1]
    renames[tbase] = (est or 'sub_%016X' % int(va, 16)).split('::')[-1]
    for old, new in renames.items():
        if old != new:
            out_text = re.sub(r'\b%s\b' % re.escape(old), new, out_text)
    note = ('// Ported by tools/clone_port.py from the verified %s (%s): the same code once relocations are masked.\n'
            % (twin, tname))
    return note + out_text, moves, renames


ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('va', nargs='?')
ap.add_argument('--list', action='store_true')
ap.add_argument('--twin', help='the verified twin, when you already know it (skips the search)')
a = ap.parse_args()
img = Image(settings()['image'])
tw = {va_key(a.va): va_key(a.twin)} if a.va and a.twin else twins(img)
if a.list or not a.va:
    for v, t in sorted(tw.items()):
        print('%s  twin %s  %d bytes' % (v, t, functions()[v]['size']))
    print('%d open functions have a verified twin' % len(tw))
    sys.exit(0)
va = va_key(a.va)
if va not in tw:
    die('%s has no verified twin with the same code' % va)
text, moves, renames = port(va, tw[va], img)
d = os.path.join(WORK, short(va))
os.makedirs(d, exist_ok=True)
open(os.path.join(d, 'clone_draft.cpp'), 'w').write(text)
print('wrote %s from the verified twin %s: %d markers moved, %d names changed'
      % (os.path.join(d, 'clone_draft.cpp'), tw[va], sum(o != n for o, n in moves.values()), len(renames)))
