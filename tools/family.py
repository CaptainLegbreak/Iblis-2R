#!/usr/bin/env python3
"""Families: open functions that are copies of each other, and one solved member's source ported to the rest.

  family.py --groups [N]                       the N largest groups of open functions with the same code (default 40)
  family.py <VA> --twin <solved VA> [--src F]  writes work/<VA>/family_draft.cpp from the solved member's source
                                               (F, or its matched, submitted or work candidate); --try compares it

clone_port.py starts from a verified twin and its object. Here both functions are read from the image, instruction by
instruction: they are the same but for the addresses they use, so every address the source marks has its counterpart at
the same place in the other. A class's vtable gives the counterparts of its slots, and a string literal that differs is
replaced. What the function does not show (a marker only another body uses) the judge names; --try applies that.
"""
import argparse, collections, json, os, re, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from pbgen import DUMP_BASE
import capstone
from capstone import x86

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True


def refs_of(img, va, size):
    """[(offset, address, is a branch)] of everything the function refers to by address, and its code without them."""
    out, norm = [], bytearray()
    for i in md.disasm(img.read(va - BASE, size), va):
        b = bytearray(i.bytes)
        for o in i.operands:
            if o.type == x86.X86_OP_MEM and o.mem.base == x86.X86_REG_RIP:
                out.append((i.address - va, i.address + i.size + o.mem.disp, False))
                b[i.disp_offset:i.disp_offset + 4] = bytes(4)
            elif o.type == x86.X86_OP_IMM and (i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP)) \
                    and not va <= o.imm < va + size and i.imm_size == 4:
                out.append((i.address - va, o.imm, True))
                b[i.imm_offset:i.imm_offset + 4] = bytes(4)
        norm += b
    return out, bytes(norm)


def is_open(v, f):
    return f['state'] not in ('middleware', 'missing', 'protected') and not any(
        os.path.isdir(os.path.join(Q, q, short(v))) for q in ('matched', 'submitted'))


def groups(img):
    g = collections.defaultdict(list)
    for v, f in functions().items():
        if is_open(v, f) and f['size'] >= 20:
            try:
                g[refs_of(img, int(v, 16), f['size'])[1]].append(v)
            except ValueError:
                pass
    return sorted((x for x in g.values() if len(x) > 1), key=lambda x: (-len(x), x[0]))


def text_range():
    v = [int(x, 16) for x in functions()]
    return min(v), max(v) + 0x10000


def established(va):
    import consistency
    e = consistency.registry().get('functions', {}).get(va) or consistency.registry().get('data', {}).get(va)
    name = e['name'] if e else consistency.names_csv().get(va, {}).get('name')
    return None if not name or consistency.placeholder(name) or not re.match(r'^[\w:~]+$', name) else name


def string_at(img, va):
    try:
        b = img.read(va - BASE, 200)
    except ValueError:
        return None
    s = b.split(b'\0')[0]
    return s.decode() if 0 < len(s) < 200 and all(32 <= c < 127 for c in s) else None


def source_of(twin):
    for q in ('matched', 'submitted'):
        p = os.path.join(Q, q, short(twin), 'candidate.cpp')
        if os.path.exists(p):
            return p
    return os.path.join(WORK, short(twin), 'candidate.cpp')


def port(va, twin, text, img):
    a, b = int(twin, 16), int(va, 16)
    size = functions()[twin]['size']
    if functions()[va]['size'] != size:
        raise ValueError('not the same size')
    ra, na = refs_of(img, a, size)
    rb, nb = refs_of(img, b, size)
    if na != nb:
        raise ValueError('not the same code')
    lo, hi = text_range()
    move, clash = {a: b}, {}

    def put(old, new):
        if old in move and move[old] != new:
            clash.setdefault(old, {move[old]}).add(new)
        move.setdefault(old, new)

    def marked(x):
        return re.search(r'//\s*0x0*%X\b' % x, text, re.I)
    strings = {}
    for (oa, x, br), (ob, y, _) in zip(ra, rb):
        put(x, y)
        if br or marked(x):
            continue
        s, t = string_at(img, x), string_at(img, y)
        if s and t and s != t and '"%s"' % s in text:
            strings[s] = t
        # a table of functions (a vtable): slot by slot, as far as the source marks them
        for k in range(64):
            try:
                p, q = (struct.unpack('<Q', img.read(z + 8 * k - BASE, 8))[0] - DUMP_BASE for z in (x, y))
            except (ValueError, struct.error):
                break
            if not (lo <= p < hi and lo <= q < hi):
                break
            if p != q and marked(p):
                put(p, q)
    bad = [x for x in clash if marked(x)]
    if bad:
        raise ValueError('0x%X stands for %s here: the source has to tell them apart'
                         % (bad[0], ', '.join('0x%X' % y for y in sorted(clash[bad[0]]))))
    move = {x: y for x, y in move.items() if x != y}
    # a real name on a moved marker is the old address's: the new one takes its own, or a placeholder
    rename = {}
    for line in text.splitlines():
        m = re.search(r'^(\s*)(.*?)//\s*0x0*([0-9A-Fa-f]{6,})\s*$', line)
        if not m or not m.group(2).strip() or int(m.group(3), 16) not in move or m.group(1) or m.group(2).startswith('template'):
            continue       # an indented one is a member: it keeps its name inside its (renamed) class
        n = re.search(r'(\w+)\s*(?:\(|\[|;)', m.group(2))
        if not n:
            continue
        new = move[int(m.group(3), 16)]
        est = established(va_key(new))
        if est:
            rename[n.group(1)] = est.split('::')[-1]
        elif not re.search(r'%X' % int(m.group(3), 16), n.group(1), re.I):
            rename[n.group(1)] = 'sub_%016X' % new
    for old, new in rename.items():
        text = re.sub(r'\b%s\b' % re.escape(old), new, text)

    def respell(m):
        y = move.get(int(m.group(2), 16))
        if y is None:
            return m.group(0)
        return (m.group(1) or '') + ('%016X' % y if len(m.group(2)) >= 16 else '%X' % y)
    text = re.sub(r'(?<![0-9A-Fa-f])(0x)?((?:00000000|0000000)?1[45][0-9A-Fa-f]{7})(?![0-9A-Fa-f])', respell, text)
    for s, t in strings.items():
        text = text.replace('"%s"' % s, '"%s"' % t)
    return text


def judge(va, text, rounds=10, compare=None):
    """(status, text, first lines): compares, and applies what the judge says outright about a marker or a name.
    compare(va, path) -> match.py's output lines, for a caller that keeps the judge in its own process."""
    d = os.path.join(WORK, short(va))
    os.makedirs(d, exist_ok=True)
    for _ in range(rounds):
        open(os.path.join(d, 'candidate.cpp'), 'w').write(text)
        if compare:
            r = subprocess.CompletedProcess([], 0, compare(va, os.path.join(d, 'candidate.cpp')), '')
        else:
            r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'match.py'), va, '--scratch'], capture_output=True, text=True)
        L = [x for x in r.stdout.splitlines() if x.strip() and not x.startswith('(scratch')] or ['? ' + r.stderr[-200:]]
        st = L[0].strip()
        if st == 'DIFF':
            m = re.search(r'is marked 0x([0-9a-f]+) but the original uses 0x([0-9a-f]+)', r.stdout)
            if m:
                x, y = (int(q, 16) for q in m.groups())
                t = re.sub(r'(//\s*)0x0*%X\b' % x, lambda k: k.group(1) + '0x%016X' % y, text, flags=re.I)
                if t != text and not re.search(r'//\s*0x0*%X\b' % y, text, re.I):
                    text = t
                    continue
        if st == 'INCONSISTENT':
            m = re.search(r'candidate\.cpp:(\d+): (0x[0-9A-F]+) is ([\w:]+) in the verified tree; declare it under that name', r.stdout)
            if m:
                line = text.splitlines()[int(m.group(1)) - 1]
                n = re.search(r'(\w+)\s*\(', line) or re.search(r'(\w+)\s*(?:\[[^\]]*\])?\s*;', line)
                if n and n.group(1) != m.group(3).split('::')[-1]:
                    text = re.sub(r'\b%s\b' % re.escape(n.group(1)), m.group(3).split('::')[-1], text)
                    continue
            m = re.search(r'is declared (.+?) here but (.+?) by its ', r.stdout)
            if m:
                # a type takes the name the verified tree gives it
                x, y = (re.findall(r'\w+|\S', q) for q in m.groups())
                pair = {(p, q) for p, q in zip(x, y) if p != q} if len(x) == len(y) else set()
                if len(pair) == 1:
                    old, new = pair.pop()
                    # (one defined here too: the consistency check then holds its members against the tree's)
                    if re.search(r'\b(struct|class)\s+%s\b' % re.escape(old), text) and re.match(r'[A-Za-z_]\w*$', new) \
                            and not re.search(r'\b%s\b' % re.escape(new), text):
                        text = re.sub(r'\b%s\b' % re.escape(old), new, text)
                        continue
            m = re.search(r'candidate\.cpp:(\d+): function \w+ is declared (.+?) here but (.+?)\((.*?)\) by its ', r.stdout)
            if m:
                # a function whose address is taken, never called here: the verified tree's prototype costs nothing
                lines = text.splitlines()
                line = lines[int(m.group(1)) - 1]
                n = re.search(r'(\w+)\s*\(', line)
                if n and '//' in line and not re.search(r'(?<!&)\b%s\s*\((?!\s*\))' % n.group(1), '\n'.join(
                        x for k, x in enumerate(lines) if k != int(m.group(1)) - 1)):
                    known = {'void', 'int', 'char', 'bool', 'unsigned', 'signed', 'short', 'long', 'float', 'double', 'const', '__int64', 'wchar_t'}
                    names = [t for t in dict.fromkeys(re.findall(r'[A-Za-z_]\w*', m.group(3) + ' ' + m.group(4))) if t not in known]
                    new = ''.join('struct %s;\n' % t for t in names if not re.search(r'\b(struct|class|enum)\s+%s\b' % t, text)) \
                        + '%s %s(%s);   //%s' % (m.group(3), n.group(1), m.group(4), line.split('//', 1)[1])
                    if new != line and '::' not in m.group(3) + m.group(4):
                        lines[int(m.group(1)) - 1] = new
                        text = '\n'.join(lines) + '\n'
                        continue
        break
    return st, text, L[1:4]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('va', nargs='?')
    ap.add_argument('--groups', nargs='?', const=40, type=int)
    ap.add_argument('--twin')
    ap.add_argument('--src')
    ap.add_argument('--try', dest='go', action='store_true')
    a = ap.parse_args()
    img = Image(settings()['image'])
    if a.groups or not a.va:
        g = groups(img)
        for x in g[:a.groups or 40]:
            print('%4d x %5d bytes  %s  %s' % (len(x), functions()[x[0]]['size'], x[0], ' '.join(x[1:4])))
        print('%d groups, %d functions' % (len(g), sum(map(len, g))))
        return
    if not a.twin:
        die('--twin <solved VA>: whose source to port')
    va, twin = va_key(a.va), va_key(a.twin)
    text = open(a.src or source_of(twin), encoding='utf-8', errors='replace').read()
    try:
        text = port(va, twin, text, img)
    except ValueError as e:
        die(str(e))
    p = os.path.join(WORK, short(va), 'family_draft.cpp')
    if a.go:
        st, text, more = judge(va, text)
        print(st, *more, sep='\n  ')
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w').write(text)
    print('wrote', os.path.relpath(p, ROOT))


if __name__ == '__main__':
    main()
