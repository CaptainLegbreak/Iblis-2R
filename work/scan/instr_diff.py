"""Side-by-side instruction diff for a target body and a compiled candidate body.

Usage:
  python work/scan/instr_diff.py 141000AE0
  python work/scan/instr_diff.py 0x141000AE0 --obj work/141000AE0/candidate.obj
  python work/scan/instr_diff.py 141000AE0 --max 200

Both bodies are decoded with the same Capstone x86-64 decoder. Candidate COFF
relocation fields (and the target bytes at those same offsets) are treated as
wildcards, because their stored address/addend differs by object layout. Every
other byte is compared directly. The first differing line is marked and its
byte offset and changed encoding field are reported.
"""
import argparse
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import common  # noqa: E402
import capstone  # noqa: E402
from capstone import x86  # noqa: E402


def norm_va(text):
    s = text.strip().lower()
    if s.startswith('0x'):
        s = s[2:]
    return int(s, 16)


def key8(va):
    return common.short(common.va_key(va)).upper()


def load_size(va):
    path = os.path.join(ROOT, 'build', 'functions.json')
    data = json.load(open(path, encoding='utf-8'))['functions']
    want = common.va_key(va).upper()
    for e in data:
        if e[0].upper() == want:
            return int(e[1])
    return None


def candidate_body(obj_path, va, target_size=None):
    hx = '%016X' % va
    short = key8(va).upper().lstrip('0') or '0'
    obj = common.Obj(obj_path)
    candidates = list(obj.functions())
    picks = [s for s in candidates if hx in s['name'].upper()]
    if not picks:
        picks = [s for s in candidates if short in s['name'].upper()]
    if not picks and target_size is not None and candidates:
        def dist(s):
            _, a, b = obj.extent(s)
            return abs((b - a) - target_size)
        picks = [min(candidates, key=dist)]
    if not picks:
        raise SystemExit('no candidate symbol for %s in %s' % (hx, obj_path))
    if len(picks) > 1 and target_size is not None:
        picks.sort(key=lambda s: abs((obj.extent(s)[2] - obj.extent(s)[1]) - target_size))
    sym = picks[0]
    sec, start, end = obj.extent(sym)
    rels = set()
    for off, idx, kind in sec['relocs']:
        if start <= off < end:
            n = common.REL_SIZE.get(kind, 4)
            rels.update(range(off - start, min(end - start, off - start + n)))
    return sym, sec['data'][start:end], rels


def reg_name(ins, op):
    try:
        return ins.reg_name(op.reg)
    except Exception:
        return str(op.reg)


def field_change(a, b, rels_a, rels_b, off_a, off_b):
    """Name the encoding field that changed between two decoded instructions."""
    if a is None or b is None:
        return 'instruction count / missing instruction'
    if a.mnemonic != b.mnemonic:
        return 'opcode/mnemonic (%s -> %s)' % (a.mnemonic, b.mnemonic)
    reasons = []
    # instruction length / displacement size / immediate size
    if len(a.bytes) != len(b.bytes):
        reasons.append('instruction length %d -> %d' % (len(a.bytes), len(b.bytes)))
    if a.disp_size != b.disp_size:
        reasons.append('displacement size %d -> %d' % (a.disp_size, b.disp_size))
    if a.imm_size != b.imm_size:
        reasons.append('immediate size %d -> %d' % (a.imm_size, b.imm_size))
    # register fields
    opa, opb = a.operands, b.operands
    if len(opa) != len(opb):
        reasons.append('operand count %d -> %d' % (len(opa), len(opb)))
    for i, (pa, pb) in enumerate(zip(opa, opb)):
        if pa.type != pb.type:
            reasons.append('operand %d type %s -> %s' % (i, pa.type, pb.type))
            continue
        if pa.type == x86.X86_OP_REG:
            ra, rb = reg_name(a, pa), reg_name(b, pb)
            if ra != rb:
                reasons.append('register number %s -> %s' % (ra, rb))
        elif pa.type == x86.X86_OP_IMM:
            if pa.imm != pb.imm:
                if a.imm_size != b.imm_size:
                    reasons.append('immediate size/value %#x -> %#x' % (pa.imm, pb.imm))
                else:
                    reasons.append('immediate %#x -> %#x' % (pa.imm, pb.imm))
        elif pa.type == x86.X86_OP_MEM:
            ma, mb = pa.mem, pb.mem
            for label, xa, xb in (('base', ma.base, mb.base), ('index', ma.index, mb.index)):
                if xa != xb:
                    ra = a.reg_name(xa) if xa else 'none'
                    rb = b.reg_name(xb) if xb else 'none'
                    reasons.append('%s register number %s -> %s' % (label, ra, rb))
            if ma.scale != mb.scale:
                reasons.append('scale %d -> %d' % (ma.scale, mb.scale))
            if ma.disp != mb.disp:
                if a.disp_size != b.disp_size:
                    reasons.append('displacement size/value %#x -> %#x' % (ma.disp, mb.disp))
                else:
                    reasons.append('displacement value %#x -> %#x' % (ma.disp, mb.disp))
    # Non-relocation raw byte changes not covered by operand comparison.
    if not reasons:
        dif = [k for k in range(min(len(a.bytes), len(b.bytes)))
               if a.bytes[k] != b.bytes[k]
               and (off_a + k) not in rels_a and (off_b + k) not in rels_b]
        if dif:
            reasons.append('encoding byte +%#x: %02x -> %02x' % (
                dif[0], a.bytes[dif[0]], b.bytes[dif[0]]))
    return '; '.join(reasons) if reasons else 'relocation/address only'


def eq_ins(a, b, rels_a, rels_b, off_a, off_b):
    if a is None or b is None:
        return False
    if len(a.bytes) != len(b.bytes):
        return False
    if a.mnemonic != b.mnemonic:
        return False
    for k, (ba, bb) in enumerate(zip(a.bytes, b.bytes)):
        ia, ib = off_a + k, off_b + k
        if ia in rels_a or ib in rels_b:
            continue
        if ba != bb:
            return False
    has_rel = any((off_a + k) in rels_a or (off_b + k) in rels_b
                  for k in range(len(a.bytes)))
    # Also compare operands after relocation fields are ignored.
    if len(a.operands) != len(b.operands):
        return False
    for pa, pb in zip(a.operands, b.operands):
        if pa.type != pb.type:
            return False
        if pa.type == x86.X86_OP_REG and pa.reg != pb.reg:
            return False
        if pa.type == x86.X86_OP_MEM:
            if pa.mem.base != pb.mem.base or pa.mem.index != pb.mem.index or pa.mem.scale != pb.mem.scale:
                return False
            if pa.mem.disp != pb.mem.disp and not has_rel:
                return False
        if pa.type == x86.X86_OP_IMM and pa.imm != pb.imm and not has_rel:
            return False
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('va')
    ap.add_argument('--obj')
    ap.add_argument('--max', type=int, default=400)
    ap.add_argument('--brief', action='store_true')
    args = ap.parse_args()
    va = norm_va(args.va)
    short = key8(va)
    obj_path = args.obj or os.path.join(ROOT, 'work', short, 'candidate.obj')
    size = load_size(va)
    sym, cand, rels_b = candidate_body(obj_path, va, size)
    img = common.Image(common.settings()['image'])
    orig = img.read(va - common.BASE, size if size is not None else len(cand))
    rels_a = set(rels_b)  # relocation offsets are shared instruction locations

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    a_ins = list(md.disasm(orig, va))
    b_ins = list(md.disasm(cand, va))
    a_off = []
    off = 0
    for ins in a_ins:
        a_off.append(off)
        off += len(ins.bytes)
    b_off = []
    off = 0
    for ins in b_ins:
        b_off.append(off)
        off += len(ins.bytes)

    n = max(len(a_ins), len(b_ins))
    first = None
    for i in range(n):
        ai = a_ins[i] if i < len(a_ins) else None
        bi = b_ins[i] if i < len(b_ins) else None
        oa = a_off[i] if ai is not None else None
        ob = b_off[i] if bi is not None else None
        same = eq_ins(ai, bi, rels_a, rels_b, oa if oa is not None else -1, ob if ob is not None else -1)
        if not same:
            first = (i, ai, bi, oa, ob)
            break

    if not args.brief:
        print('TARGET  0x%016X  %d bytes, %d instructions' % (va, len(orig), len(a_ins)))
        print('CAND    0x%016X  %d bytes, %d instructions  (%s)' % (
            va, len(cand), len(b_ins), common.undecorate_base(sym['name'])))
        print('%-4s %-18s %-24s %-32s | %-18s %-24s %-32s' % (
            'line', 'target addr', 'target bytes', 'target instruction', 'cand addr', 'cand bytes', 'cand instruction'))
        print('-' * 150)
        for i in range(min(n, args.max)):
            ai = a_ins[i] if i < len(a_ins) else None
            bi = b_ins[i] if i < len(b_ins) else None
            ta = ('%016X' % (ai.address)) if ai else ''
            tb = ai.bytes.hex(' ') if ai else ''
            tt = ('%s %s' % (ai.mnemonic, ai.op_str)).strip() if ai else '<missing>'
            ca = ('%016X' % (bi.address)) if bi else ''
            cb = bi.bytes.hex(' ') if bi else ''
            ct = ('%s %s' % (bi.mnemonic, bi.op_str)).strip() if bi else '<missing>'
            mark = ''
            if first and i == first[0]:
                mark = '  <<< FIRST DIFF'
            print('%-4d %-18s %-24s %-32s | %-18s %-24s %-32s%s' % (
                i + 1, ta, tb, tt, ca, cb, ct, mark))
        if n > args.max:
            print('... %d more lines (use --max)' % (n - args.max))
    print()
    print('target_instructions=%d candidate_instructions=%d' % (len(a_ins), len(b_ins)))
    print('target_bytes=%d candidate_bytes=%d size_diff=%d' % (len(orig), len(cand), len(cand) - len(orig)))
    if first is None:
        print('FIRST_DIFF=none differing_lines=0')
    else:
        i, ai, bi, oa, ob = first
        print('FIRST_DIFF line=%d target_offset=+%#x candidate_offset=+%#x' % (
            i + 1, oa if oa is not None else -1, ob if ob is not None else -1))
        print('  target: %s' % (('%s %s' % (ai.mnemonic, ai.op_str)).strip() if ai else '<missing>'))
        print('  cand:   %s' % (('%s %s' % (bi.mnemonic, bi.op_str)).strip() if bi else '<missing>'))
        print('  field:  %s' % field_change(
            ai, bi, rels_a, rels_b, oa if oa is not None else -1, ob if ob is not None else -1))
        print('  bytes:  target %s / candidate %s' % (
            ai.bytes.hex(' ') if ai else '-', bi.bytes.hex(' ') if bi else '-'))


if __name__ == '__main__':
    main()
