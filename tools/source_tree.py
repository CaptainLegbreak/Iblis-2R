#!/usr/bin/env python3
"""Assemble the verified functions into Blizzard's source tree, the way Iblis-Codex lays out 1.14d.

  source_tree.py            write Source/<Module>/<path>/<File>.cpp from queue/matched, then check every function
  source_tree.py --no-check write only

The tree already exists as stubs (every function of every file, from names.csv). This fills it in: each verified
function replaces its stub, in address order, in the file names.csv gives it (else the file its asserts name, else
`Source/<Module>/Unknown_<address>.cpp`). Stubs carry no address marker, so a file compiles to its verified functions.

Candidates are self-contained, so a file is their union: declarations and struct definitions that agree are written
once. When two functions of a file disagree (the same struct laid out differently, a callee declared two ways) the
second one starts a new part, `<File>.part2.cpp`, so every unit still compiles; the parts disappear as the shared
headers settle. Every function is then compiled and compared again from its file: the tree is verified, not copied.
build/source_units.json lists the units for the relink.
"""
import argparse, collections, json, os, re, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

SRC = os.path.join(ROOT, 'Source')
UNITS = os.path.join(ROOT, 'build', 'source_units.json')


def items(text):
    """Top-level pieces of a translation unit: (kind, key, text). Comments stay with the piece that follows."""
    out, i, n, pending = [], 0, len(text), ''
    while i < n:
        if text[i] in ' \t\r\n':
            pending += text[i]
            i += 1
            continue
        if text.startswith('//', i) and not re.match(r'//\s*0x[0-9A-Fa-f]{16}\s*$', text[i:text.find('\n', i) if '\n' in text[i:] else n]):
            j = text.find('\n', i)
            j = n if j < 0 else j + 1
            pending += text[i:j]
            i = j
            continue
        if text[i] == '#':
            j = i
            while True:     # a directive runs on while its lines end in a backslash
                k = text.find('\n', j)
                if k < 0:
                    j = n
                    break
                if text[k - 1:k] == '\\' or text[k - 2:k] == '\\\r':
                    j = k + 1
                    continue
                j = k + 1
                break
            line = text[i:j]
            out.append(('pp', line.strip(), pending + line))
            pending, i = '', j
            continue
        # a statement or a block: up to ';' at depth 0, or the '}' closing a depth-0 block (plus a trailing ';')
        depth, j, marker = 0, i, None
        m = re.match(r'//\s*0x([0-9A-Fa-f]{16})\s*\n', text[i:])
        if m and re.match(r'\s*(//|#|$)', text[i + m.end():i + m.end() + 200]):
            # a bare address line followed by comments or directives is a heading, not a definition's marker
            pending += text[i:i + m.end()]
            i += m.end()
            continue
        if m:
            marker = '0x' + m.group(1).upper()
            j = i + m.end()
        while j < n:
            c = text[j]
            if c == '"' or c == "'":
                k = j + 1
                while k < n and text[k] != c:
                    k += 2 if text[k] == '\\' else 1
                j = k + 1
                continue
            if text.startswith('//', j):
                j = text.find('\n', j)
                j = n if j < 0 else j
                continue
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    k = j + 1
                    rest = text[k:k + 40]
                    mm = re.match(r'\s*;', rest)
                    j = k + (mm.end() if mm else 0)
                    break
            elif c == ';' and depth == 0:
                j += 1
                break
            j += 1
        tail = re.match(r'[ \t]*(//[^\n]*)?\n?', text[j:])     # a trailing comment (an address marker) belongs to it
        j += tail.end()
        piece = text[i:j]
        if marker:
            kind, key = 'func', marker
        else:
            code = re.sub(r'//[^\n]*', '', piece)
            mb = re.match(r'\s*(?:typedef\s+)?(struct|union|enum)\s+(\w+)\s*(?::[^{]*)?\{', code)
            if re.match(r'\s*namespace\b', code):
                # its names are visible at file scope: two of them in one file would be ambiguous
                kind, key = 'ns', tuple(sorted(x[1] for x in items(code[code.index('{') + 1:code.rindex('}')])
                                               if x[0] in ('type', 'decl')))
            elif mb:
                kind, key = 'type', mb.group(2)
            else:
                fp = re.search(r'\(\s*(?:__\w+\s*)?\*\s*(\w+)\s*\)\s*\(', code)     # R (*Name)(...): a pointer's name
                us = re.match(r'\s*using\s+(\w+)\s*=', code)
                names = re.findall(r'(\w+)\s*(?:\(|\[|;|=)', code)
                kind, key = 'decl', (us.group(1) if us else fp.group(1) if fp else names[0] if names else code.strip())
                if re.match(r'\s*(struct|union|class|enum)\s+\w+\s*;', code):
                    kind, key = 'fwd', code.strip()
        out.append((kind, key, pending + piece))
        pending, i = '', j
    return out


def norm(t):
    """Compare pieces without their comments, but with their address markers."""
    return ' '.join(re.sub(r'//(?!\s*0x[0-9A-Fa-f]{6,16}\b)[^\n]*', '', t).split())


def target_file(va, src, names):
    """The tree file a function belongs to: names.csv's file (the stub tree's), else the path its asserts name."""
    f = names.get(va, {}).get('file', '')
    if f and not f.endswith('.h'):
        return f
    m = re.search(r'#line\s+\d+\s+"([^"]+)"', src) or re.search(r'"(\w+(?:\\\\|\\)src(?:\\\\|\\)[^"]+\.cpp)"', src)
    if m:
        parts = m.group(1).replace('\\\\', '/').replace('\\', '/').split('/')
        if len(parts) > 2 and parts[1].lower() == 'src':
            parts = [parts[0]] + parts[2:]
        return 'Source/' + '/'.join(parts)
    return 'Source/%s/Unknown_%s.cpp' % (names.get(va, {}).get('module') or 'Unknown', va[-8:])


def stub(va, fn, row):
    """A function nobody has verified yet, the way the stub tree writes it (no address marker: not compiled)."""
    note = ['%d bytes' % fn['size']]
    out = ['// %s  (not reconstructed yet)' % va, '// %s - %s' % (row.get('name') or 'sub_%s' % va[2:], ', '.join(note))]
    if row.get('note'):
        out.append('// hint: %s' % row['note'][:160])
    return '\n'.join(out)


def piece_name(f, part):
    """Codex's name for a piece of an original file: <File>_<address of its first function>.cpp."""
    return re.sub(r'\.cpp$', '_%s.cpp' % min(part['vas'])[-8:], f)


def marked_names(text):
    """{identifier: address} for every definition and declaration in a unit that carries an address marker."""
    out = {}
    for m in re.finditer(r'^//\s*0x([0-9A-Fa-f]{16})\s*\n(?:[^\n(]*?\b)?(\w+)\s*\(', text, re.M):
        out.setdefault(m.group(2), '0x' + m.group(1).upper())
    for line in text.splitlines():
        m = re.match(r'^[^/#\n]*?\b(\w+)\s*(\(|\[|;)[^\n]*;\s*//\s*0x([0-9A-Fa-f]{16})\b', line)
        if m:
            out.setdefault(m.group(1), '0x' + m.group(3).upper())
    return out


def better(old, new):
    """Whether names.csv's name should replace the one a verified source uses."""
    if not new or new == old or not re.match(r'^[A-Za-z_]\w*$', new):
        return False
    return not (new.startswith('sub_') and not old.startswith('sub_'))


def apply_names(text, names, log):
    out = {}
    for ident, va in marked_names(text).items():
        new = names.get(va, {}).get('name')
        if better(ident, new):
            out[ident] = new
    return out


def renamed_text(text, names):
    """The unit with every marked identifier under the name names.csv gives its address."""
    m = apply_names(text, names, [])
    taken = set(re.findall(r'\b\w+\b', text))
    for old, new in sorted(m.items(), key=lambda x: -len(x[0])):
        if new in taken:
            continue        # the new name already means something here
        text = re.sub(r'\b%s\b' % re.escape(old), new, text)
        taken.add(new)
    return text


def assemble(own, check):
    """Write the tree. Candidates use the proved struct header unless their VA is in `own`. -> VAs that fail."""
    import csv
    from codex_convert import blocks
    hdr = os.path.join(ROOT, 'Source', 'Include', 'D2R', 'Structs.h')
    shared = set(blocks(open(hdr).read())) if os.path.exists(hdr) else set()
    names = {r['address']: r for r in csv.DictReader(open(os.path.join(ROOT, 'names.csv')))}
    funcs = functions()
    mdir = os.path.join(ROOT, 'queue', 'matched')
    byfile = collections.defaultdict(list)
    for d in sorted(os.listdir(mdir)):
        p = os.path.join(mdir, d, 'candidate.cpp')
        if os.path.exists(p):
            va = va_key(int(d, 16))
            src = open(p).read()
            byfile[target_file(va, src, names)].append((va, src))
    infile = collections.defaultdict(list)       # every function of each tree file, from names.csv
    for va, r in names.items():
        if r.get('file') and va in funcs:
            infile[r['file']].append(va)
    old = json.load(open(UNITS)) if os.path.exists(UNITS) else {'units': []}
    mains = set(byfile)
    renamed = {}
    for u in old['units']:
        p = os.path.join(ROOT, u['file'])
        if u['file'] not in mains and os.path.exists(p):
            os.remove(p)
    units = []
    for f, cands in sorted(byfile.items()):
        cands.sort()
        parts = []
        for va, src in cands:
            its = items(src)
            if va not in own and shared:
                # the struct definitions the proved header has: use the header's
                drop = {key for k, key, t in its if k == 'type' and key in shared}
                if drop:
                    its = [x for x in its if not (x[0] == 'type' and x[1] in drop) and
                           not (x[0] == 'fwd' and re.sub(r'^(struct|union)\s+|;$', '', x[1]).strip() in drop)]
                    its.insert(0, ('pp', '#include "D2R/Structs.h"', '#include "D2R/Structs.h"\n'))
            def defines(k, key, t):
                """The file-scope names a piece defines: a struct's name, an enum's constants, a declaration's name."""
                if k == 'type':
                    body_ = re.sub(r'//[^\n]*', '', t)
                    if re.match(r'\s*(?:typedef\s+)?enum\b', body_) and '{' in body_:
                        inner = body_[body_.index('{') + 1:body_.rindex('}')]
                        return {key} | set(re.findall(r'(?:^|,)\s*([A-Za-z_]\w*)', inner))
                    return {key}
                return {key} if k == 'decl' else set()
            uses_header = any(k == 'pp' and 'D2R/Structs.h' in key for k, key, t in its)

            def fits(part):
                if uses_header and part['own_types'] & shared:
                    return False
                if not uses_header and part['header'] and {key for k, key, t in its if k == 'type'} & shared:
                    return False
                for k, key, t in its:
                    if k in ('type', 'decl') and (k, key) not in part['seen']:
                        if defines(k, key, t) & part['defined']:
                            return False      # an enum constant or name the part already defines another way
                    if k in ('type', 'decl') and part['seen'].get((k, key), norm(t)) != norm(t):
                        return False
                    if k == 'ns' and any(n in part['names'] for n in key):
                        return False
                    if k in ('type', 'decl') and key in part['ns_names']:
                        return False
                return True
            for part in parts:
                if fits(part):
                    break
            else:
                part = dict(seen={}, head=[], funcs={}, vas=[], names=set(), ns_names=set(), defined=set(),
                            own_types=set(), header=False)
                parts.append(part)
            part['header'] |= uses_header
            if not uses_header:
                part['own_types'] |= {key for k, key, t in its if k == 'type'}
            for k, key, t in its:
                if k == 'ns':
                    part['ns_names'].update(key)
                    part['head'].append((k, t.strip('\n')))
                    continue
                if k in ('type', 'decl'):
                    part['names'].add(key)
                if k == 'func':
                    part['funcs'][key] = t.strip('\n')
                elif (k, key) not in part['seen']:
                    part['seen'][(k, key)] = norm(t)
                    part['defined'] |= defines(k, key, t)
                    part['head'].append((k, t.strip('\n')))
            part['vas'].append(va)
        everyone = sorted(set(infile.get(f, [])) | {v for p in parts for v in p['vas']})
        nver = sum(len(p['vas']) for p in parts)
        for n, part in enumerate(parts, 1):
            path = f if n == 1 else piece_name(f, part)
            pp = [t for k, t in part['head'] if k == 'pp']
            fwd = [t for k, t in part['head'] if k == 'fwd']
            rest = [t for k, t in part['head'] if k not in ('pp', 'fwd')]
            here = {va for va in part['vas']} | {k for k in part['funcs']}
            elsewhere = {v: i for i, p in enumerate(parts, 1) if i != n for v in p['vas']}
            head = ['// %s' % f[len('Source/'):].replace('/', '\\'),
                    '// D2R build 91923 - %d functions, %d verified (tools/source_tree.py writes the verified ones from '
                    'queue/matched; do not edit them here)' % (len(everyone), nver)]
            if n > 1:
                head.append('// A piece of %s: verified functions whose declarations disagree with the main file\'s '
                            '(see docs/SOURCE_TREE.md)' % os.path.basename(f))
            body = []
            for va in (everyone if n == 1 else sorted(part['vas'])):
                key = va_key(va)
                if key in part['funcs']:
                    body.append(part['funcs'][key])
                elif key in elsewhere:
                    body.append('// %s  verified in %s' % (key, os.path.basename(piece_name(f, parts[elsewhere[key] - 1]))))
                elif n == 1:
                    body.append(stub(key, funcs[key], names.get(key, {})))
            text = head + [''] + pp + [''] + fwd + [''] + ['\n'.join(rest), ''] + ['\n\n'.join(body), '']
            text = '\n'.join(text)
            renamed.update(apply_names(text, names, renamed_log := []))
            text = renamed_text(text, names)
            out = os.path.join(ROOT, path)
            os.makedirs(os.path.dirname(out), exist_ok=True)
            open(out, 'w').write(text)
            units.append(dict(file=path, functions=part['vas']))
    json.dump(dict(note='Files of the source tree that hold verified functions (tools/source_tree.py); the rest are '
                        'stubs. Each unit lists its verified functions.', units=units), open(UNITS, 'w'), indent=1)
    nparts = sum(1 for u in units if u['file'] not in mains)
    if renamed:
        print('%d names follow names.csv (Iblis-Codex\'s where it has the function)' % len(renamed))
    print('%d files hold verified functions (%d extra parts), %d functions' % (
        len(units), nparts, sum(len(u['functions']) for u in units)))
    if not check:
        return []
    import match
    img = Image(settings()['image'])
    bad = []
    tmp = os.path.join('/tmp', 'iblis_tree')
    for u in units:
        w = os.path.join(tmp, u['file'].replace('/', '_'))
        os.makedirs(w, exist_ok=True)
        shutil.copy(os.path.join(ROOT, u['file']), os.path.join(w, 'unit.cpp'))
        for va in u['functions']:
            res = match.run(va, os.path.join(w, 'unit.cpp'), img, log=False)
            if res['status'] != 'EQUAL':
                bad.append(va)
                if va in own:
                    print('%s in %s: %s %s' % (va, u['file'], res['status'], (res.get('problems') or [''])[0][:120]))
    return bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--no-check', action='store_true')
    a = ap.parse_args()
    own = set()
    for _ in range(4):
        bad = assemble(own, not a.no_check)
        if not bad or set(bad) <= own:
            break
        print('%d function(s) need their own struct definitions; reassembling' % len(set(bad) - own))
        own |= set(bad)
    print('every verified function matches from its file' if not bad else '%d function(s) do not match from their file' % len(bad))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
