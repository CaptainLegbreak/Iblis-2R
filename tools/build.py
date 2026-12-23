#!/usr/bin/env python3
"""Build the game's image from source: every verified function whose own compiled bytes go to its address is compiled and
put there; the rest is carried over from the original. The result must be the original, byte for byte.

  build.py [--jobs N] [--limit N] [--out PATH] [--check VA...]     PATH: outside the repo (default ../iblis-build/D2R.exe)

First the original's bytes of all those functions are blanked (0xCC), so nothing can come from it unnoticed. Then each
function's object code goes in with its relocations resolved the way a linker would:
  a declared function or global   the address its `// 0x...` marker gives (or the library's, or the import slot's)
  what the unit itself makes      strings, constants, statics and compiler-made helpers have no address in the source.
                                  Theirs is read from the original once, and their bytes must be equal there
The unit's own read-only data is written from source as well. Functions that match only with one of match.py's documented
adjustments (LTCG's dropped arguments, home slots, the profile build's guards) get that adjustment, applied to our object
code, and are counted apart.
Compiled units are kept in work/_build and compiled again only when their source, a header or the flags change.
The output is game code: it never goes into the repository."""
import argparse, collections, copy, hashlib, json, os, pickle, shutil, struct, sys, tempfile, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import match
from match import Comparer, Mismatch, REL_SIZE

CACHE = os.path.join(WORK, '_build')
IMG = []
REBASE = (RUNTIME_BASE or BASE) - BASE      # the image holds its pointers at the base it was loaded at


def image():
    if not IMG:
        IMG.append(Image(settings()['image']))
        IMG.append({int(v, 16): f.get('size', 0) for v, f in functions().items()})
    return IMG


_FILES = {}


def digest(path, seen=None):
    """A unit's text with every header of this repository it includes, and the build's flags."""
    top = seen is None
    seen = seen if seen is not None else set()
    out = hashlib.sha256()
    if top:
        out.update(json.dumps(CFG.get('toolchain'), sort_keys=True).encode())
        for t in ('build', 'match', 'common', 'ltcg', 'homeslot', 'pgo', 'tlssched'):
            p = os.path.join(ROOT, 'tools', t + '.py')
            if p not in _FILES:
                _FILES[p] = (hashlib.sha256(open(p, 'rb').read()).digest() if os.path.exists(p) else b'', [])
            out.update(_FILES[p][0])
    stack = [path]
    while stack:
        p = os.path.abspath(stack.pop())
        if p in seen:
            continue
        seen.add(p)
        if p not in _FILES or top and p == os.path.abspath(path):
            text = open(p, 'rb').read()
            inc = [m.group(1) for m in map(INCLUDE.match, text.decode('utf-8', 'replace').splitlines()) if m]
            _FILES[p] = (hashlib.sha256(text).digest(), inc)
        h, inc = _FILES[p]
        out.update(h)
        for n in inc:
            for d in [os.path.dirname(p)] + INCLUDE_DIRS:
                if os.path.exists(os.path.join(d, n)):
                    stack.append(os.path.join(d, n))
                    break
    return out.hexdigest()


_KNOWN = []
_FUNCTIONS = []


def cached_functions():
    if not _FUNCTIONS:
        _FUNCTIONS.append(functions())
    return _FUNCTIONS[0]


class Linker(Comparer):
    """match.py's rules for what a symbol means, used to resolve relocations instead of to compare."""
    def __init__(self, img, obj, defs, refs):
        if not _KNOWN:                # the tables Comparer reads are the same for every unit
            match.functions = cached_functions
            c = Comparer(img, obj, defs, refs)
            _KNOWN.append((dict(vars(c)), {v.split('!')[1]: k + BASE for k, v in img.imports().items()}))
        # a fresh Comparer without reading its tables again: its empty containers new, its tables shared
        for k, v in _KNOWN[0][0].items():
            setattr(self, k, copy.copy(v) if isinstance(v, (dict, list, set)) and not v else v)
        self.img, self.obj, self.defs, self.refs = img, obj, defs, refs
        self.slots = _KNOWN[0][1]
        self.pieces = []          # (address, bytes, what) to write
        self.from_marker = self.own = 0
        self.wrote = set()

    def address(self, sym, at, kind, field):
        """S for one relocation, from the source where it says; otherwise the original's, for the unit's own things."""
        name = sym['name']
        if name == '__ImageBase':
            return BASE
        if name.startswith('__imp_'):
            if name[6:] in self.slots:
                return self.slots[name[6:]]
            raise Mismatch('import %s has no known slot' % name[6:])
        mark = self.marker_for(sym)
        if mark is None and not self.obj.defined(sym) and sym.get('weak_default') in self.obj.symbols:
            return self.address(self.obj.symbols[sym['weak_default']], at, kind, field)
        if mark is not None and not self.is_section_sym(sym):
            self.from_marker += 1
            return mark
        if not self.obj.defined(sym):
            raise Mismatch('%s has no address' % name)
        S, addend = self.resolve(at, kind, field)
        self.own += 1
        self.reference(sym, S, addend, name)          # equal there, or Mismatch
        if sym['type'] != 0x20:
            self.piece(sym, S, addend)
        return S

    def piece(self, sym, S, addend):
        sec, start, end = self.obj.extent(sym)
        if self.is_section_sym(sym):
            start, S = addend, S + addend
            later = [s['value'] for s in self.obj.symbols.values() if s['sec'] == sym['sec'] and s['value'] > start]
            end = min(later) if later else len(sec['data'])
        if not sec['data'] or sec['ch'] & 0x80 or sec['ch'] & 0x80000000 or (sym['idx'], S) in self.wrote:
            return                                    # .bss, or data the program writes: only read-only data goes in
        self.wrote.add((sym['idx'], S))
        self.pieces.append((S, self.linked(sec, start, end, S), 'data'))

    def linked(self, sec, start, end, va):
        """The bytes of one stretch of a section at its address, relocations applied."""
        d = bytearray(sec['data'][start:end])
        for off, idx, kind in sec['relocs']:
            if not start <= off < end:
                continue
            i, n = off - start, REL_SIZE.get(kind, 4)
            field = bytes(sec['data'][off:off + n])
            S = self.address(self.obj.symbols[idx], va + i, kind, field)
            if kind.startswith('REL32'):
                x = 0 if kind == 'REL32' else int(kind[-1])
                d[i:i + 4] = struct.pack('<i', S + struct.unpack('<i', field)[0] - (va + i + 4 + x))
            elif kind == 'ADDR64':
                d[i:i + 8] = struct.pack('<Q', S + struct.unpack('<q', field)[0] + REBASE)
            elif kind == 'ADDR32NB':
                d[i:i + 4] = struct.pack('<I', S - BASE + struct.unpack('<i', field)[0])
            elif kind == 'SECREL':
                d[i:i + 4] = struct.pack('<I', S - self.tls_start + struct.unpack('<i', field)[0])
            else:
                raise Mismatch('relocation type ' + kind)
        return bytes(d)


def target_symbols(o, defs, va):
    """The object's functions that may be the target's (one, but for a compiler-made deleting destructor)."""
    want = [k for k, v in defs.items() if int(va_key(v), 16) == va]
    if not want:
        return []
    if want[0].startswith('thunk:'):
        return [s for s in o.functions() if s['name'].startswith(('??_G', '??_E', '??_9', '?', '??'))]
    return [s for s in o.functions() if undecorate_base(s['name']) == want[0]] or \
        [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1] == want[0].split('::')[-1]]


def end_of(o, sym):
    """Where match.py says a function ends: the next function of its section (jump tables and inner labels belong to it)."""
    later = [x['value'] for x in o.symbols.values() if x['sec'] == sym['sec'] and x['type'] == 0x20
             and x['value'] > sym['value'] and not is_funclet_label(x['name'])]
    return min(later) if later else len(o.sections[sym['sec'] - 1]['data'])


def place(o, sym, defs, refs, va):
    """(Linker, the function's bytes at its address) when they are the original's; else (None, why)."""
    img, _ = image()
    l = Linker(img, o, defs, refs)
    sec, a, b = o.sections[sym['sec'] - 1], sym['value'], end_of(o, sym)
    while b > a and sec['data'][b - 1] in (0xCC, 0x90) and img.read(va + b - a - 1 - BASE, 1)[0] != sec['data'][b - 1]:
        b -= 1                                            # the compiler's padding after the function
    try:
        code = l.linked(sec, a, b, va)
    except (Mismatch, ValueError, struct.error, KeyError) as e:
        return None, str(e)[:160]
    if code != img.read(va - BASE, len(code)):
        return None, 'differs'
    size = image()[1].get(va)
    if size and len(code) < size and set(img.read(va + len(code) - BASE, size - len(code))) - {0xCC, 0x90}:
        return None, 'shorter than the original'
    return l, code


def link(n, path, obj):
    img, size = image()
    va = int(n, 16)
    o = Obj(obj)
    defs, refs = markers(path)
    problem = 'no such function in the object'
    for sym in target_symbols(o, defs, va):
        l, code = place(o, sym, defs, refs, va)
        if l:
            return dict(va=n, state='source', pieces=[(va, code, 'code')] + l.pieces, marked=l.from_marker, own=l.own)
        problem = code
    # match.py's documented adjustments (arguments link-time code generation dropped, home slots, the profile build's
    # guard layout), applied to our own object code
    r = match.run(va_key(va), path, img, log=False)
    if r['status'] in ('EQUAL', 'INCONSISTENT') and match.ACCEPTED.get('va') == va_key(va):
        o, sym = match.ACCEPTED['obj'], match.ACCEPTED['sym']
        l, code = place(o, sym, defs, refs, va)
        if l:
            return dict(va=n, state='adjusted', pieces=[(va, code, 'code')] + l.pieces, marked=l.from_marker, own=l.own)
        problem = 'adjusted: ' + code
    else:
        problem = r['status'] + ' ' + problem
    return dict(va=n, state='tolerance', why=problem)


def one(names):
    out, fresh = [], []
    for n in names:
        src = os.path.join(Q, 'matched', n, 'candidate.cpp')
        key, c = digest(src), os.path.join(CACHE, n[-2:], n + '.pkl')
        try:
            r = pickle.load(open(c, 'rb'))
            if r['key'] == key:
                out.append(r)
                continue
        except (OSError, EOFError, KeyError, pickle.UnpicklingError):
            pass
        fresh.append((n, src, key, c))
    if fresh:
        with tempfile.TemporaryDirectory() as d:
            paths = {}
            for n, src, key, c in fresh:
                p = os.path.join(d, n + '.cpp')
                shutil.copy(src, p)
                paths[p] = (n, key, c)
            objs = compile_units(list(paths))
            for p, (n, key, c) in paths.items():
                try:
                    r = link(n, p, objs[p]) if objs.get(p) else dict(va=n, state='nocompile')
                except Exception as e:
                    r = dict(va=n, state='tolerance', error=True, why='%s: %s' % (type(e).__name__, str(e)[:120]))
                r['key'] = key if not r.get('error') else ''
                os.makedirs(os.path.dirname(c), exist_ok=True)
                with open(c + '.%d' % os.getpid(), 'wb') as f:
                    pickle.dump(r, f)
                os.replace(c + '.%d' % os.getpid(), c)
                out.append(r)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int)
    ap.add_argument('--out', default=os.path.join(os.path.dirname(ROOT), 'iblis-build', 'D2R.exe'))
    ap.add_argument('--check', nargs='*', help='only these functions, with the reason for each that is carried over')
    ap.add_argument('--json', help='write the counts here')
    a = ap.parse_args()
    if os.path.abspath(a.out).startswith(ROOT + os.sep):
        die('write the image outside the repository: it is game code')
    img, size = image()
    L = sorted(x for x in os.listdir(os.path.join(Q, 'matched')) if os.path.exists(os.path.join(Q, 'matched', x, 'candidate.cpp')))
    if a.check:
        L = [short(va_key(v)) for v in a.check]
    if a.limit:
        L = L[::max(1, len(L) // a.limit)]
    R, t0 = [], time.time()
    with Pool(a.jobs) as p:
        for k, r in enumerate(p.imap_unordered(one, [L[i:i + 40] for i in range(0, len(L), 40)])):
            R += r
            if k % 100 == 99:
                print('%d/%d %.0fs' % (len(R), len(L), time.time() - t0), file=sys.stderr, flush=True)
    if a.check:
        for r in R:
            print(r['va'], r['state'], r.get('why', ''), [(hex(v), len(b), k) for v, b, k in r.get('pieces', [])][:6])
        return
    orig = open(settings()['image'], 'rb').read()
    data = bytearray(orig)

    def at(va):
        rva = va - BASE
        for name, sva, vs, rp, rs in img.secs:
            if sva <= rva < sva + rs:
                return rp + rva - sva
        return None
    # blank everything that is to come from source, then write it
    pieces = [(at(v), b, k) for r in R for v, b, k in r.get('pieces', [])]
    pieces = [(o, b, k) for o, b, k in pieces if o is not None]
    owned = {'code': bytearray(len(data)), 'data': bytearray(len(data))}
    for o, b, k in pieces:
        data[o:o + len(b)] = b'\xCC' * len(b)
        owned[k][o:o + len(b)] = b'\x01' * len(b)
    blank = sum(x != y for x, y in zip(data, orig)) if len(R) < 3000 else None
    for o, b, k in pieces:
        data[o:o + len(b)] = b
    same = bytes(data) == orig
    st = collections.Counter(r['state'] for r in R)
    targets = sum(f.get('size', 0) for f in functions().values() if f['state'] not in ('middleware', 'protected', 'missing'))
    code, ro = sum(owned['code']), sum(owned['data'])
    out = dict(units=len(R), from_source=st['source'], adjusted=st['adjusted'], carried_over=st['tolerance'], nocompile=st['nocompile'],
               code_bytes=code, data_bytes=ro, target_bytes=targets, references_marked=sum(r.get('marked', 0) for r in R),
               references_own=sum(r.get('own', 0) for r in R), identical=same, sha256=hashlib.sha256(data).hexdigest())
    print('%d verified functions: %d compiled and placed as they are, %d with an adjustment match.py documents, %d carried over, %d did not compile'
          % (len(R), st['source'], st['adjusted'], st['tolerance'], st['nocompile']))
    print('from source: %d bytes of code (%.1f%% of the game\'s %d), %d bytes of read-only data'
          % (code, 100 * code / targets, targets, ro))
    print('references: %d resolved from the source\'s markers, %d to the units\' own data' % (out['references_marked'], out['references_own']))
    print('sha256 ' + out['sha256'])
    print('the original\'s: ' + ('IDENTICAL' if same else hashlib.sha256(orig).hexdigest() + '  DIFFERENT'))
    why = collections.Counter(re.sub(r'0x[0-9a-f]+|\d+', '#', r.get('why', ''))[:70] for r in R if r['state'] == 'tolerance')
    for w, n in why.most_common(8):
        print('  carried over: %6d  %s' % (n, w))
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    open(a.out, 'wb').write(data)
    if a.json:
        json.dump(out, open(a.json, 'w'), indent=1)
    sys.exit(0 if same else 1)


if __name__ == '__main__':
    main()
