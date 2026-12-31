#!/usr/bin/env python3
"""Compile work/<VA>/candidate.cpp and compare it with the image.

  match.py 0x14048FF00          compile and compare (one attempt, logged in work/<VA>/attempts.json)
  match.py 0x14048FF00 --dry    check markers and forbidden constructs only, no compile
  match.py 0x14048FF00 --src F  compare another source file instead of work/<VA>/candidate.cpp
  match.py 0x14048FF00 --scratch   try an idea: same compile and compare, not logged as an attempt

What has to agree for EQUAL:
  * every byte of the function outside relocated fields, and its length (the original's .pdata length);
  * every relocated field: a callee or global with a trailing '// 0xVA' marker must be that address; an import
    (__imp_X) must be the same import; a lambda, static, string literal or other body the compiler makes for this
    file is compared at the address the original uses, recursively (bytes, length, its own relocations);
  * the unwind info (.xdata) the compiler made for the function, compared byte for byte with the original's.
"""
import argparse, collections, json, os, re, shutil, struct, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

FORBIDDEN = ['__asm', '_emit', '#pragma optimize', '__declspec(naked)', '#pragma code_seg', '#pragma section']


class Mismatch(Exception):
    pass


class Comparer:
    def __init__(self, img, obj, defs, refs):
        self.img, self.obj, self.defs, self.refs = img, obj, defs, refs
        self.known = {k: int(v, 16) for k, v in CFG.get('known_symbols', {}).items()}
        # the Microsoft runtime found by identity: a call to memset or std:: code needs no marker
        lp = os.path.join(ROOT, 'build', 'library_functions.json')
        if os.path.exists(lp):
            by = collections.defaultdict(set)
            for r in json.load(open(lp))['functions']:
                by[r['symbol']].add(int(r['va'], 16))
            for sym, vas in by.items():
                if len(vas) == 1:
                    self.known.setdefault(sym, vas.pop())
            if 'memcpy' in self.known:
                self.known.setdefault('memmove', self.known['memcpy'])      # memcpy.obj defines both at one address
        # thread-local storage, for the thread-safe statics' guard (_tls_index, then _Init_thread_epoch by SECREL)
        self.tls_start = None
        tls_rva = self.img.dirs[9][0]
        if tls_rva:
            start, end, index = (unrebase(x) for x in struct.unpack('<QQQ', self.img.read(tls_rva, 24)))
            self.tls_start = start                  # SECREL fields are offsets into the TLS template
            self.known.setdefault('_tls_index', index)
        self._names = None     # undecorated names of the unit's symbols, once asked for
        self.done = {}         # (symbol idx, address) -> True
        self.places = collections.defaultdict(dict)     # variable the unit defines -> {its address: where that was read}
        self.import_bindings = {}   # import name -> slot VA, for slots build/imports.json does not name yet
        self.notes = []        # human-readable lines for the report
        self.problems = []
        self.restored = []     # D2RLoader-patched ranges our bytes fill in
        self.starts = set(functions())

    # -- names and markers
    def other_class(self, base, key):
        """A class template's member ('...::?$RepeatedPtrField::Clear') that shares only its bare name with a marker, when the
        unit has the function the marker names (a message's own Clear): the marker is that one's."""
        if '?$' not in base or '::' not in base:
            return False
        if self._names is None:
            self._names = {undecorate_base(s['name']) for s in self.obj.symbols.values() if s['name'].startswith('?')}
        tail = key.split('::')[-1]
        owners = [key] if '::' in key else [k[5:] for k in self.refs if k.startswith('QUAL:') and k.endswith('::' + tail)]
        template = re.sub(r'^\?\$', '', base.split('::')[-2])
        if any(k.split('::')[-2:-1] == [template] for k in owners):
            return False                # marked inside the template itself
        return any(k != base and k in self._names for k in owners)

    def marker_for(self, sym):
        raw = sym['name']
        # a compiler-made thunk shares its method's undecorated name: it is never marked by that method's marker
        if raw.startswith('??_9'):
            return self.known.get(raw)
        if '@@' in raw and len(raw.split('@@', 1)[1]) >= 2 and raw.split('@@', 1)[1][0] in 'WOG':
            return self.known.get(raw)
        base = undecorate_base(raw)
        full = mangled_spec(raw, True)
        for spec in (full, full and re.sub(r'<.*>', '<*>', full), mangled_spec(raw)):
            if spec and 'QUAL:spec:' + spec in self.refs:
                return self.refs['QUAL:spec:' + spec]   # an explicit specialization: exactly this one
        over = overload_marker(raw, base)
        if over is not None:
            return over                          # one of several overloads marked in the class: exactly this one
        if 'QUAL:' + base in self.refs:
            return self.refs['QUAL:' + base]     # a member marked inside its class: exactly this one
        for table in (self.defs, self.refs):
            if base in table:
                return table[base]
            tail = base.split('::')[-1]
            if tail in table and '::' not in tail and not self.other_class(base, tail):
                cands = [k for k in table if k.split('::')[-1] == tail and not k.startswith('QUAL:')]
                if len(cands) == 1:
                    return table[tail]
        if self.known.get(sym['name']) is not None:
            return self.known.get(sym['name'])
        for table in (self.defs, self.refs):
            # declared only under a qualified name ('WireFormatLite::MessageSizeNoVirtual<Foo>(...)', an explicit
            # specialization): that one, when it is the only declaration of the name
            tail = base.split('::')[-1]
            cands = [k for k in table if not k.startswith('QUAL:') and '::' in k and k.split('::')[-1] == tail]
            cands = [k for k in cands if not self.other_class(base, k)]
            if len(cands) == 1:
                return table[cands[0]]
        return self.known.get(sym['name'])

    # -- original-side arithmetic
    def resolve(self, at, kind, ours):
        """The symbol address S the original uses, given the relocated field at image address `at`
        and our stored addend (COFF stores the addend in the field)."""
        if kind.startswith('REL32'):
            x = 0 if kind == 'REL32' else int(kind[-1])
            disp = struct.unpack('<i', self.img.read(at - BASE, 4))[0]
            a = struct.unpack('<i', ours)[0]
            return at + 4 + x + disp - a, a
        if kind == 'ADDR64':
            v = unrebase(struct.unpack('<Q', self.img.read(at - BASE, 8))[0])
            return v - struct.unpack('<q', ours)[0], struct.unpack('<q', ours)[0]
        if kind == 'ADDR32NB':
            v = struct.unpack('<I', self.img.read(at - BASE, 4))[0]
            a = struct.unpack('<i', ours)[0]
            return BASE + v - a, a
        if kind == 'SECREL' and self.tls_start is not None:
            # an offset into the TLS template (the .tls section): S = template start + field - addend
            v = struct.unpack('<I', self.img.read(at - BASE, 4))[0]
            a = struct.unpack('<i', ours)[0]
            return self.tls_start + v - a, a
        raise Mismatch('relocation type %s is not supported yet' % kind)

    def misread(self, S):
        """The end of a mismatch message when S, the original's target, is no address in the image: we read the
        original's field at our own offset, so its code already differs before this point. Wording only."""
        if self.img.section(S - BASE) is not None:
            return ''
        return ('. That is outside the image: not a real target, but other bytes read at our offset. It usually means an '
                'earlier difference in block order (or a changed instruction before this one); look there first')

    # -- comparing a region of ours against the original at `va`
    def region(self, sec, start, end, va, what):
        data = sec['data'][start:end]
        try:
            orig = self.img.read(va - BASE, len(data))
        except ValueError:
            # a relocation of ours resolved through the original's bytes to no address in the image:
            # the code differs before this point
            raise Mismatch('%s would sit at %#x, outside the image: the original\'s instruction there is not ours. It usually '
                           'means an earlier difference in block order' % (what, va))
        # bytes D2RLoader changed are not compared: our bytes there are the restoration
        masked = set()
        for lo, hi, rec in patches_in(va, va + len(data)):
            if rec['kind'] == 'prefix_nop':
                # only the one width patch is accepted: our 66 prefix where the image has D2RLoader's 90
                i = lo - va
                if not (0 <= i < len(data) and data[i] == 0x66 and orig[i] == 0x90):
                    continue
            if rec['kind'] == 'widen_movzx':
                # only our movzx/movsx with the same registers, where the image has D2RLoader's mov + nop
                i = lo - va
                if not (0 <= i and i + 3 <= len(data) and data[i] == 0x0F and data[i + 1] in (0xB7, 0xBF)
                        and data[i + 2] == orig[i + 1] and orig[i] == 0x8B and orig[i + 2] == 0x90):
                    continue
            if rec['kind'] == 'prefix_shift':
                # only our 66-prefixed instruction, where the image has the same instruction without it, one byte up,
                # and D2RLoader's nop after it
                i, n = lo - va, hi - lo
                if not (0 <= i and i + n <= len(data) and data[i] == 0x66 and data[i + 1:i + n] == orig[i:i + n - 1]
                        and orig[i + n - 1] == 0x90):
                    continue
            masked.update(range(max(lo, va) - va, min(hi, va + len(data)) - va))
            self.restored.append(dict(va=va_key(lo), length=hi - lo, kind=rec['kind'], replaced_by=rec.get('replaced_by', ''),
                                      ours=data[max(lo, va) - va:min(hi, va + len(data)) - va].hex()))
        covered = set(masked)
        for off, idx, kind in sec['relocs']:
            if not (start <= off < end):
                continue
            n = REL_SIZE.get(kind, 4)
            if set(range(off - start, off - start + n)) <= masked:
                # a call D2RLoader retargeted: the original callee is not in the image, so the marker cannot be checked
                self.notes.append('  %s+%#x: %s not verified (D2RLoader redirected this call)'
                                  % (what, off - start, undecorate_base(self.obj.symbols[idx]['name'])))
                continue
            covered.update(range(off - start, off - start + n))
            field = sec['data'][off:off + n]
            S, addend = self.resolve(va + off - start, kind, field)
            self.reference(self.obj.symbols[idx], S, addend, '%s+%#x' % (what, off - start))
        diff = [i for i in range(len(data)) if i not in covered and data[i] != orig[i]]
        if diff:
            i = diff[0]
            raise Mismatch('%s: %d byte(s) differ, first at +%#x: ours %s / original %s'
                           % (what, len(diff), i, data[i:i + 8].hex(' '), orig[i:i + 8].hex(' ')))

    def reference(self, sym, S, addend, where):
        name = sym['name']
        if name == '__ImageBase':
            if S != BASE:
                raise Mismatch('%s: __ImageBase resolves to %#x%s' % (where, S, self.misread(S)))
            return
        if name.startswith('__imp_'):
            want = name[6:]
            got = self.img.imports().get(S - BASE)
            if got == '?!?':
                # an import slot nobody has named: the bytes cannot say which function it is, so the name is this
                # source's claim, recorded and written to build/imports.json when the function verifies
                taken = [k for k, v in self.img.imports().items() if v.split('!')[1] == want]
                if taken:
                    raise Mismatch('%s: import %s is already the slot at %#x, but the original calls the slot at %#x'
                                   % (where, want, taken[0] + BASE, S))
                prev = self.import_bindings.get(want)
                if prev is not None and prev != S:
                    raise Mismatch('%s: import %s is used for two slots here, %#x and %#x' % (where, want, prev, S))
                self.import_bindings[want] = S
                return
            if not got or got.split('!')[1] != want:
                raise Mismatch('%s: import %s, but the original uses %s%s' % (where, want, got or hex(S), '' if got else self.misread(S)))
            return
        mark = self.marker_for(sym)
        if not self.obj.defined(sym) and mark is None and sym.get('weak_default') in self.obj.symbols:
            # a weak external with no marker resolves, as at link time, to its default: the compiler-made scalar
            # deleting destructor behind a vtable's ??_E slot, compared like any body the compiler makes
            return self.reference(self.obj.symbols[sym['weak_default']], S, addend, where)
        if not self.obj.defined(sym):
            if mark is None and self.misread(S):
                raise Mismatch('%s: %s has no address marker, and the original\'s field here gives %#x%s'
                               % (where, undecorate_base(name), S, self.misread(S)))
            if mark is None:
                raise Mismatch('%s: %s has no address marker; the original uses %#x. Declare it with a trailing '
                               '"// %#018x"' % (where, undecorate_base(name), S, S))
            if mark != S:
                raise Mismatch('%s: %s is marked %#x but the original uses %#x%s'
                               % (where, undecorate_base(name), mark, S, self.misread(S)))
            return
        if mark is not None and mark != S:
            raise Mismatch('%s: %s is marked %#x but the original uses %#x%s'
                               % (where, undecorate_base(name), mark, S, self.misread(S)))
        self.place(sym, S, addend, where)
        key = (sym['idx'], S + (addend if self.is_section_sym(sym) else 0))
        if key in self.done:
            return
        self.done[key] = True
        if sym['type'] == 0x20:
            self.function(sym, S)
        else:
            self.data(sym, S, addend)

    def place(self, sym, S, addend, where):
        """Note the address a reference gives for a variable the unit defines itself."""
        if sym['type'] == 0x20 or self.obj.sections[sym['sec'] - 1]['name'].startswith('.text'):
            return
        # a reference to an anonymous section names no variable: only the same byte of it is the same thing
        spot, at = ((sym['idx'], addend), S + addend) if self.is_section_sym(sym) else ((sym['idx'], None), S)
        self.places[spot].setdefault(at, where)

    def torn(self):
        """One line per variable of the unit that would start at more than one address. A marker settles this for what is
        declared elsewhere; a variable defined here has none, and each reference alone looks right: a member that
        only the destructor touches can be at a wrong offset, or a type have a wrong size, with every byte equal."""
        out = []
        for (idx, _), at in self.places.items():
            if len(at) > 1:
                near = min(b - a for a, b in zip(sorted(at), sorted(at)[1:]))
                out.append('%s would start at %s. One variable has one address: a member\'s offset or a type\'s size is %#x '
                           'bytes off, or these are two variables' % (undecorate_base(self.obj.symbols[idx]['name']),
                           ' and at '.join('%#x (%s)' % (a, w) for a, w in sorted(at.items())), near))
        return out

    def is_section_sym(self, sym):
        return sym['cls'] == 3 and sym['value'] == 0 and sym['name'].startswith('.')

    def data(self, sym, S, addend):
        sec, start, end = self.obj.extent(sym)
        if self.is_section_sym(sym):
            start, S = addend, S + addend   # a reference into an anonymous section: compare from the referenced byte
            later = [s['value'] for s in self.obj.symbols.values() if s['sec'] == sym['sec'] and s['value'] > start]
            end = min(later) if later else len(sec['data'])
        if not sec['data'] or sec['ch'] & 0x80:   # uninitialised (.bss): nothing to compare
            self.notes.append('  data %s -> %#x (uninitialised)' % (undecorate_base(sym['name']), S))
            return
        self.region(sec, start, end, S, 'data ' + undecorate_base(sym['name']))
        self.notes.append('  data %s -> %#x (%d bytes equal)' % (undecorate_base(sym['name']), S, end - start))

    def function(self, sym, va):
        sec = self.obj.sections[sym['sec'] - 1]
        later = [s['value'] for s in self.obj.symbols.values()
                 if s['sec'] == sym['sec'] and s['type'] == 0x20 and s['value'] > sym['value']
                 and not is_funclet_label(s['name'])]
        end = min(later) if later else len(sec['data'])
        size = end - sym['value']
        chain = self.img.unwind_chain(va - BASE)
        if chain and chain[-1][1] - chain[0][0] != size:
            raise Mismatch('%s: ours is %d bytes, the original is %d' % (undecorate_base(sym['name']), size,
                                                                         chain[-1][1] - chain[0][0]))
        if not chain:
            # a leaf has no unwind entry to give its length: after our last byte the original must have padding or
            # the start of another function
            try:
                after = self.img.read(va + size - BASE, 1)
            except ValueError:
                raise Mismatch('%s would sit at %#x, outside the image: the code that refers to it differs before this'
                               ' point, usually an earlier difference in block order' % (undecorate_base(sym['name']), va))
            if after not in (b'\xcc', b'\x90') and va_key(va + size) not in self.starts:
                raise Mismatch('%s: ours ends after %d bytes, but the original continues (next byte %s)'
                               % (undecorate_base(sym['name']), size, after.hex()))
        self.region(sec, sym['value'], end, va, undecorate_base(sym['name']))
        self.unwind(sym, va, end, chain)
        self.notes.append('  function %s -> %#x (%d bytes equal%s)' % (undecorate_base(sym['name']), va, size,
                          ', %d unwind entries' % len(chain) if len(chain) > 1 else ''))

    def unwind(self, sym, va, end, chain):
        """Every .pdata entry the compiler made for this function (the root and any chained continuations) must
        sit at the same offset as the original's, and its unwind info must compare equal."""
        ours = []
        for sec in self.obj.sections:
            if sec['name'] != '.pdata':
                continue
            for off, idx, kind in sec['relocs']:
                t = self.obj.symbols[idx]   # the compiler points .pdata at the function or at a $LN label in it
                if off % 12 == 0 and t['sec'] == sym['sec']:
                    begin = t['value'] + struct.unpack_from('<i', sec['data'], off)[0]
                    if sym['value'] <= begin < end:
                        ours.append((begin - sym['value'], sec, off))
        ours.sort(key=lambda x: x[0])
        name = undecorate_base(sym['name'])
        if not ours and not chain:
            return   # leaf on both sides
        if len(ours) == 1 and len(chain) > 1 and ours[0][0] == 0 and chain[0][0] == va - BASE:
            self.split_unwind(ours[0], chain, va, name)
            return
        if len(ours) != len(chain):
            raise Mismatch('%s: %d unwind entries on our side, %d on the original' % (name, len(ours), len(chain)))
        for (rel, sec, off), (b, e, u) in zip(ours, chain):
            if va + rel - BASE != b:
                raise Mismatch('%s: an unwind entry starts at +%#x on our side, +%#x on the original'
                               % (name, rel, b - (va - BASE)))
            self.xdata(sec, off, BASE + u, name if rel == 0 else '%s+%#x' % (name, rel))

    def our_xdata(self, sec, off):
        """The bytes of the unwind info our .pdata entry at off points at."""
        rel = [r for r in sec['relocs'] if r[0] == off + 8][0]
        xsym = self.obj.symbols[rel[1]]
        a = struct.unpack_from('<i', sec['data'], off + 8)[0]
        xsec = self.obj.sections[xsym['sec'] - 1]
        start = xsym['value'] + a
        return xsec['data'][start:]

    def split_unwind(self, entry, chain, va, name):
        """Profile-guided layout (owner-approved 2026-12-19): where the retail build shrink-wraps a register save into
        a block of its own, it splits the function's unwind data into a root entry and entries chained to it (one
        for the block with the save, one after it with no codes). A per-unit compile keeps one entry whose prolog
        reaches the save. Accept that when the two say the same thing: no handlers on either side, the same frame
        register, the root's codes equal to ours that lie inside the root's prolog (offsets included), every chained
        entry chained to the root and free of a frame register, and the rest of our codes equal, as a multiset, to
        the chained entries' codes. The code bytes themselves are compared as usual."""
        rel, sec, off = entry
        ov, oflags, oprolog, oframe, ocodes = parse_unwind(self.our_xdata(sec, off))
        root_b, root_e, root_u = chain[0]
        rv, rflags, rprolog, rframe, rcodes = parse_unwind(self.img.read(root_u, 260))
        if oflags or rflags:
            raise Mismatch('%s: split unwind data with a handler or chain flag on the root' % name)
        if (ov, oframe) != (rv, rframe):
            raise Mismatch('%s: unwind version or frame register differs from the original root' % name)
        inside = [c for c in ocodes if c[0] <= rprolog]
        rest = sorted(c[1:] for c in ocodes if c[0] > rprolog)
        if inside != rcodes:
            raise Mismatch('%s: our prolog unwind codes %s, the original root\'s %s' % (name, inside, rcodes))
        chained = []
        for b, e, u in chain[1:]:
            cv, cflags, cprolog, cframe, ccodes = parse_unwind(self.img.read(u, 260))
            if cflags != 4 or cframe != (0, 0):
                raise Mismatch('%s: chained unwind entry at %#x is not a plain chain' % (name, BASE + b))
            slots = sum(c[4] for c in ccodes)
            n = 4 + ((slots + 1) & ~1) * 2   # the parent's RUNTIME_FUNCTION follows the codes
            parent = struct.unpack_from('<I', self.img.read(u, n + 12), n)[0]
            if parent != root_b:
                raise Mismatch('%s: chained unwind entry at %#x does not chain to the root' % (name, BASE + b))
            chained += [c[1:] for c in ccodes]
        if rest != sorted(chained):
            raise Mismatch('%s: our shrink-wrapped unwind codes %s, the original\'s chained entries %s'
                           % (name, rest, sorted(chained)))
        self.notes.append('  %s: split unwind accepted (%d chained entries)' % (name, len(chain) - 1))

    def xdata(self, sec, off, orig_u, what):
        rel = [r for r in sec['relocs'] if r[0] == off + 8][0]
        xsym = self.obj.symbols[rel[1]]
        a = struct.unpack_from('<i', sec['data'], off + 8)[0]
        xsec = self.obj.sections[xsym['sec'] - 1]
        start = xsym['value'] + a
        if xsym['name'].startswith('$unwind$'):
            # /Gy gives each function its own .xdata section: compare all of it (unwind codes and any handler data)
            self.region(xsec, start, len(xsec['data']), orig_u, 'unwind info of ' + what)
            return
        hdr = xsec['data'][start:start + 4]
        ncodes = hdr[2]
        n = 4 + ((ncodes + 1) & ~1) * 2
        flags = hdr[0] >> 3
        if flags & 3:     # exception or termination handler: handler rva + its data
            n += 4
            handler_data = [r for r in xsec['relocs'] if r[0] > start + n - 4]
            n += 4 if handler_data and handler_data[0][0] == start + n else 0
        elif flags & 4:   # chained: the parent's RUNTIME_FUNCTION follows the codes
            n += 12
        self.region(xsec, start, start + n, orig_u, 'unwind info of ' + what)


UNWIND_SLOTS = {0: 1, 2: 1, 3: 1, 4: 2, 5: 3, 8: 2, 9: 3, 10: 1}


def parse_unwind(b):
    """UNWIND_INFO: (version, flags, prolog size, (frame register, frame offset), codes), each code
    (prolog offset, operation, op info, extra slot bytes, slot count)."""
    version, flags = b[0] & 7, b[0] >> 3
    prolog, count, frame = b[1], b[2], (b[3] & 15, b[3] >> 4)
    codes, i = [], 0
    while i < count:
        o, op, info = b[4 + 2 * i], b[5 + 2 * i] & 15, b[5 + 2 * i] >> 4
        n = (2 if info == 0 else 3) if op == 1 else UNWIND_SLOTS.get(op, 1)
        codes.append((o, op, info, bytes(b[6 + 2 * i:4 + 2 * (i + n)]), n))
        i += n
    return version, flags, prolog, frame, codes


def dry_check(src, va):
    text = open(src, errors='replace').read()
    bad = [f for f in FORBIDDEN if f in text]
    if bad:
        return 'forbidden construct(s): ' + ', '.join(bad)
    defs, refs = markers(src)
    if va_key(va) not in {va_key(v) for v in defs.values()}:
        return 'no "// %s" line directly above the definition of the function' % va_key(va)
    return None


def run(va, src, img, log=True):
    """Compile the unit on its own and compare. (`--ltcg` also shows what the linker's code generation makes of it.)"""
    return run_build(va, src, img, log, 'unit')


def run_verifier(va, src, img):
    """run() as the verifier's judgement: nothing is logged, and a unit with the line  // iblis: tls:exe  that is equal without
    it too is rejected. Asked here and not read from the submission: its result says what the author's machine found."""
    r = run(va, src, img, log=False)
    if r['status'] == 'EQUAL' and unit_tls_label(src):
        r['tls_unneeded'] = equal_without_tls(va_key(va), src, img, 'unit')
        if r['tls_unneeded'] is not False:
            r.update(status='REJECTED', problems=['equal without the line "// iblis: tls:exe" too: remove it' if r['tls_unneeded'] else
                                                  'could not tell whether the line "// iblis: tls:exe" is needed: the unit can\'t be compared without it'])
    return r


ACCEPTED = {}    # the last EQUAL compare's address, object (with any adjustment applied) and symbol: tools/build.py places it


def pgo_layouts(img, obj, sym, va, defs, refs, problems):
    """(the object, its Comparer, the list of changes) for the first of the layouts a profile build gives a thread-safe
    static's guard (tools/pgo.py) that makes the function `sym` of `obj` equal to the original at `va`, or None. What each
    one missed goes into `problems`."""
    import itertools, pgo, tlssched

    def equal(o):
        """The Comparer when `sym` of the object `o` is the original, else the Mismatch."""
        c = Comparer(img, o, defs, refs)
        try:
            c.reference(o.symbols[sym['idx']], int(va, 16), 0, 'target')
            return c, None
        except Mismatch as e:
            return None, e

    def stored(o, notes):
        """The object with the store moved that the folded index load no longer holds (tools/tlssched.py)."""
        if not any('_tls_index' in n for n in notes):
            return None, []
        return tlssched.normalise(o, o.symbols[sym['idx']], img, int(va, 16))
    o2, notes = pgo.normalise(obj, sym)
    if o2 is not None:
        c, e = equal(o2)
        if c:
            return o2, c, notes
        problems.insert(0, 'with the PGO layout (%s): %s' % ('; '.join(notes), e))
        o3, more = stored(o2, notes)
        if o3 is not None:
            c, e = equal(o3)
            if c:
                return o3, c, notes + more
            problems.insert(0, 'with the PGO layout and %s: %s' % ('; '.join(more), e))
    # the same layout, with padding for the loop heads that had none in the unit build and need little at their new place
    o2, notes = pgo.normalise(obj, sym, bare=True)
    if o2 is not None:
        c, e = equal(o2)
        if c:
            return o2, c, notes
        problems.append('with the PGO layout and every loop head aligned: %s' % e)
    # the other shapes the profile build gives the same guard: the TLS offset in the index's register, the guard taking a
    # jump behind it, loop heads padded by the compiler's own rule
    seen = set()
    guards = pgo.image_guards(img.read(int(va, 16) - BASE, next((e['size'] for v, e in functions().items() if int(v, 16) == int(va, 16)), 0)))
    for rule, keep, thread in sorted(itertools.product((False, True), repeat=3), key=sum)[1:]:
        o2, notes = pgo.normalise(obj, sym, regs=guards if keep else None, rule=rule, thread=thread)
        if o2 is None:
            continue
        code = bytes(o2.sections[sym['sec'] - 1]['data'])
        if code in seen:
            continue
        seen.add(code)
        c, e = equal(o2)
        if c:
            return o2, c, notes
        problems.append('with the PGO layout%s%s%s: %s' % (
            ', the guard read in the original\'s registers' if keep else '', ', the jump behind the guard taken' if thread else '',
            ', loop heads padded by rule' if rule else '', e))
        o3, more = stored(o2, notes)
        if o3 is not None:
            c, _ = equal(o3)
            if c:
                return o3, c, notes + more
    return None


def equal_without_tls(va, src, img, build):
    """Is the unit equal without its line  // iblis: tls:exe  too? Then it doesn't need the line. None when that can't be told
    (it doesn't compile without it, say)."""
    p = os.path.join(os.path.dirname(os.path.abspath(src)), 'without_tls.%d.cpp' % os.getpid())
    try:
        with open(p, 'w', encoding='utf-8') as f:
            f.write(TLS_LINE.sub('//', open(src, encoding='utf-8', errors='replace').read()))
        return {'EQUAL': True, 'INCONSISTENT': True, 'DIFF': False, 'TOO_PATCHED': False}.get(run_build(va, p, img, False, build)['status'])
    finally:
        for x in (p, p[:-4] + '.obj'):
            if os.path.exists(x):
                os.remove(x)


def run_build(va, src, img, log, build, copy=None, slots=False):
    """The unit `src` compiled and compared. With `copy`, (an object, records) from tools/standin.py, that object is compared;
    with `slots`, the setups of its calls may also move up one place (tools/argslots.py)."""
    va = va_key(va)
    err = dry_check(src, va)
    if err:
        return dict(status='REJECTED', problems=[err])
    defs, refs = markers(src)
    marker_warnings = list(MARKER_WARNINGS)
    target = [k for k, v in defs.items() if va_key(v) == va][0]
    wd = os.path.dirname(os.path.abspath(src))
    obj_path = os.path.join(wd, os.path.splitext(os.path.basename(src))[0] + '.obj')
    if copy:
        obj = copy[0]
    else:
        if os.path.exists(obj_path):
            os.remove(obj_path)
        ok, out = compile_unit(src, obj_path) if build == 'unit' else compile_ltcg(src, obj_path)
        if not ok:
            return dict(status='COMPILE_ERROR', problems=[l for l in out.splitlines() if 'error' in l.lower()][:10] or [out[-800:]])
        obj = Obj(obj_path)
    refused = tls_refusal(src, obj)
    if refused:
        return dict(status='REJECTED', problems=[refused])
    c = Comparer(img, obj, defs, refs)
    funcs = obj.functions()
    if target.startswith('thunk:'):
        # a compiler-made thunk, named by its kind and source class/method
        _, kind, spec = target.split(':', 2)
        if kind == 'vcall':
            prefix = '??_9' + spec + '@@'
            tsym = [s for s in funcs if s['name'].startswith(prefix)]
        elif kind == 'vdtor':
            # the scalar deleting destructor the compiler makes for a class with a virtual destructor
            # (Class or A::B, or a mangled class name for a template: ?$_Ref_count_obj2@H@std)
            prefix = '??_G' + (spec if spec.startswith('?') else '@'.join(reversed(spec.split('::')))) + '@@'
            tsym = [s for s in funcs if s['name'].startswith(prefix)]
        else:
            def is_adjustor(name):
                if '@@' not in name:
                    return False
                tail = name.split('@@', 1)[1]
                return len(tail) >= 2 and tail[0] in 'WOG'
            tsym = [s for s in funcs if is_adjustor(s['name']) and undecorate_base(s['name']) == spec]
        if len(tsym) != 1:
            return dict(status='REJECTED', problems=['thunk target %s matched %d compiler thunk symbol(s) in the object'
                                                     % (spec, len(tsym))])
    else:
        # an exact name first: two classes' operator= (or two Get methods) share a tail
        tsym = [s for s in funcs if undecorate_base(s['name']) == target] or \
            [s for s in funcs if undecorate_base(s['name']).split('::')[-1] == target.split('::')[-1]]
        if len(tsym) > 1:
            # several explicit specializations of one template: the one the marked definition names
            m = re.search(r'^\s*//\s*0x0*%X\s*$\n([^{;]*)' % int(va, 16), open(src, encoding='utf-8').read(), re.M | re.I)
            spec = specialization(m.group(1)) if m else None
            named = [t for t in tsym if spec and mangled_spec(t['name']) == spec]
            tsym = named if len(named) == 1 else tsym
    if not tsym:
        return dict(status='REJECTED', problems=['%s is not defined in the object (inlined away? make it non-static)' % target])
    status, problems = 'EQUAL', []
    ltcg_removed = []
    homeslot_both = []
    try:
        c.reference(tsym[0], int(va, 16), 0, 'target')
    except Mismatch as e:
        status, problems = 'DIFF', [str(e)]
        # the retail build's home slots (below) in the other marked bodies of the unit, each against its own address: a
        # helper defined here so its registers are known gets the tolerance it would get as a target
        if len(tsym) == 1:
            import homeslot, ltcg
            o4, moved, helper_drops = obj, [], []
            for k, v in {**refs, **defs}.items():
                f = [x for x in funcs if undecorate_base(x['name']).split('::')[-1] == k.split('::')[-1]]
                if len(f) > 1:          # two classes' members of one name: the one its class marks with this address
                    f = [x for x in f if refs.get('QUAL:' + undecorate_base(x['name'])) == v]
                if va_key(v) == va or k.startswith(('thunk:', 'QUAL:')) or len(f) != 1:
                    continue
                o5, hnotes = homeslot.normalise(o4, o4.symbols[f[0]['idx']], img, v)
                if o5 is not None:
                    o4 = o5
                    moved.append('%s: %s' % (k.split('::')[-1], '; '.join(hnotes)))
                    continue
                # likewise the setups of arguments LTCG dropped (reviewed table only), when that makes the body equal
                try:
                    Comparer(img, o4, defs, refs).reference(o4.symbols[f[0]['idx']], v, 0, 'target')
                    continue
                except Mismatch:
                    pass
                o5, recs = ltcg.strip(o4, o4.symbols[f[0]['idx']], Comparer(img, o4, defs, refs).marker_for, ltcg.table(False))
                if o5 is None:
                    continue
                try:
                    Comparer(img, o5, defs, refs).reference(o5.symbols[f[0]['idx']], v, 0, 'target')
                    o4 = o5
                    helper_drops += [dict(r, function=va_key(v)) for r in recs]
                except Mismatch:
                    pass
            if moved or helper_drops:
                obj, c = o4, Comparer(img, o4, defs, refs)
                funcs = obj.functions()
                tsym = [obj.symbols[tsym[0]['idx']]]
                homeslot_both = list(moved)
                if moved:
                    c.notes.append('  home slots: ' + ' | '.join(moved))
                if helper_drops:
                    ltcg_removed = list(helper_drops)
                try:
                    c.reference(tsym[0], int(va, 16), 0, 'target')
                    status, problems = 'EQUAL', []
                except Mismatch as e5:
                    problems = [str(e5)]
    pgo_changes = []
    unit_obj, unit_sym = obj, tsym[0]
    if status == 'DIFF':
        # LTCG dropped the setup of arguments its callees never read (build/ltcg_dropped_args.json, tools/ltcg.py):
        # remove exactly those setups from our code and compare again
        import ltcg
        last = None
        # then the setups our compiler placed before a branch for several such calls; then those a callee never reads
        # though some call sites set them
        for partial, hoisted in ((False, False), (False, True), (True, False)):
            if status != 'DIFF':
                break
            drops = ltcg.table(partial)
            o2, recs = ltcg.strip(obj, tsym[0], c.marker_for, drops, hoisted)
            if o2 is not None and recs != last:
                last = recs
                c2 = Comparer(img, o2, defs, refs)
                try:
                    c2.reference(o2.symbols[tsym[0]['idx']], int(va, 16), 0, 'target')
                    obj, c, ltcg_removed = o2, c2, ltcg_removed + recs
                    funcs = obj.functions()
                    tsym = [obj.symbols[tsym[0]['idx']]]
                    status, problems = 'EQUAL', []
                    c.notes.append('  LTCG: removed %d dropped-argument setup(s): %s' % (len(recs), ', '.join(
                        '%s %s (arg %d of %s%s)' % (r['at'], r['removed'], r['argument'], r['name'] or r['callee'],
                                                    ', tail call' if r.get('tail') else
                                                    ', set before a branch for the calls at ' + ' '.join(r['calls']) if r.get('hoisted') else '')
                        for r in recs)))
                except Mismatch as e2:
                    problems.append('with %d LTCG dropped-argument setup(s) removed: %s' % (len(recs), e2))
                    # a function can need both: the dropped setups removed, then the home slots moved
                    # (tools/homeslot.py); try the home-slot pass on the stripped object before giving up
                    import homeslot
                    o3, hnotes = homeslot.normalise(o2, o2.symbols[tsym[0]['idx']], img, int(va, 16), homeslot.argument_slots(src, int(va, 16)))
                    if o3 is not None:
                        c3 = Comparer(img, o3, defs, refs)
                        try:
                            c3.reference(o3.symbols[tsym[0]['idx']], int(va, 16), 0, 'target')
                            obj, c, ltcg_removed, homeslot_both = o3, c3, ltcg_removed + recs, homeslot_both + hnotes
                            funcs = obj.functions()
                            tsym = [obj.symbols[tsym[0]['idx']]]
                            status, problems = 'EQUAL', []
                            c.notes.append('  LTCG: removed %d dropped-argument setup(s): %s' % (len(recs), ', '.join(
                                '%s %s (arg %d of %s)' % (r['at'], r['removed'], r['argument'], r['name'] or r['callee']) for r in recs)))
                            c.notes.append('  home slots: ' + '; '.join(hnotes))
                        except Mismatch as e5:
                            problems.append('with the dropped setups removed and the home slots moved (%s): %s' % ('; '.join(hnotes), e5))
    # the PGO/LTCG build folded the TLS index and put each thread-safe static's initialiser inline (tools/pgo.py)
    if status == 'DIFF':
        import pgo
        if pgo.interesting(obj, tsym[0]):
            found = pgo_layouts(img, obj, tsym[0], va, defs, refs, problems)
            both = []
            if found is None:
                # the initialiser, or the code around the guard, can also call functions with dropped arguments: their
                # setups are removed first, as above, and the same layouts tried on what is left
                import ltcg
                o2, both = ltcg.strip(obj, tsym[0], c.marker_for, ltcg.table(False))
                if o2 is not None and both:
                    missed = []
                    found = pgo_layouts(img, o2, o2.symbols[tsym[0]['idx']], va, defs, refs, missed)
                    problems += ['with %d LTCG dropped-argument setup(s) removed, then %s' % (len(both), p) for p in missed]
            if found is not None:
                obj, c, pgo_changes = found
                ltcg_removed = ltcg_removed + both
                funcs = obj.functions()
                tsym = [obj.symbols[tsym[0]['idx']]]
                status, problems = 'EQUAL', []
                if both:
                    c.notes.append('  LTCG: removed %d dropped-argument setup(s): %s' % (len(both), ', '.join(
                        '%s %s (arg %d of %s%s)' % (r['at'], r['removed'], r['argument'], r['name'] or r['callee'],
                                                    ', tail call' if r.get('tail') else '') for r in both)))
                c.notes.append('  PGO: ' + '; '.join(pgo_changes))
    # the retail build picked other caller home slots for callee-saved register saves (tools/homeslot.py)
    homeslot_changes = list(homeslot_both)
    if status == 'DIFF':
        import homeslot
        o2, hnotes = homeslot.normalise(obj, tsym[0], img, int(va, 16), homeslot.argument_slots(src, int(va, 16)))
        if o2 is not None:
            c2 = Comparer(img, o2, defs, refs)
            try:
                c2.reference(o2.symbols[tsym[0]['idx']], int(va, 16), 0, 'target')
                obj, c, homeslot_changes = o2, c2, homeslot_changes + hnotes
                funcs = obj.functions()
                tsym = [obj.symbols[tsym[0]['idx']]]
                status, problems = 'EQUAL', []
                c.notes.append('  home slots: ' + '; '.join(hnotes))
            except Mismatch as e4:
                problems.insert(0, 'with the home slots moved (%s): %s' % ('; '.join(hnotes), e4))
    # a dropped argument that travels on the stack: the retail compiler scheduled the call without its store, so the unit
    # is compiled once more without that parameter (reviewed table only, tools/stackargs.py)
    import stackargs
    if status == 'DIFF' and build == 'unit' and stackargs.ENABLED and not copy:
        import ltcg
        try:
            o2, s2, recs = stackargs.attempt(src, unit_obj, unit_sym, c.marker_for)
        except stackargs.Refused as e:
            o2 = None
            problems.append('without the dropped stack arguments: not tried, %s' % e)
        if o2 is not None:
            c2 = Comparer(img, o2, defs, refs)
            o3, recs3 = ltcg.strip(o2, s2, c2.marker_for, ltcg.table(False))
            for o4, more in ((o2, []), (o3, recs3)):
                if o4 is None or status != 'DIFF':
                    continue
                c2 = Comparer(img, o4, defs, refs)
                try:
                    c2.reference(o4.symbols[s2['idx']], int(va, 16), 0, 'target')
                    obj, c, ltcg_removed = o4, c2, ltcg_removed + recs + more
                    funcs = obj.functions()
                    tsym = [obj.symbols[s2['idx']]]
                    status, problems = 'EQUAL', []
                    c.notes.append('  LTCG: compiled without %d dropped stack argument(s), the later ones kept in their slots: %s' % (
                        len(recs), ', '.join('arg %d of %s at %s' % (r['argument'], r['name'], r['at']) for r in recs)))
                    if more:
                        c.notes.append('  LTCG: removed %d dropped-argument setup(s): %s' % (len(more), ', '.join(
                            '%s %s (arg %d of %s)' % (r['at'], r['removed'], r['argument'], r['name'] or r['callee']) for r in more)))
                except Mismatch as e7:
                    problems.append('compiled without %d dropped stack argument(s): %s' % (len(recs), e7))
    # a constant 0 passed for an argument in a register that LTCG dropped: our compiler's early `xor` moves what is around it,
    # so the unit is compiled once more with a number there that leaves no trace (reviewed table only, tools/standin.py)
    import standin
    standins = []
    # the zeros and what they move come to a few bytes: a source further off than 64 isn't worth the three compiles
    if status == 'DIFF' and build == 'unit' and standin.ENABLED and not copy and \
            abs(standin.size(unit_obj, unit_sym) - functions().get(va, {}).get('size', 0)) <= 64:
        for number in standin.numbers(img.read(int(va, 16) - BASE, functions().get(va, {}).get('size', 0))):
            try:
                o2, zeros = standin.attempt(src, unit_obj, unit_sym, c.marker_for, number)
            except standin.Refused as e:
                problems.append('with a stand-in for the zeros passed for dropped arguments: not tried, %s' % e)
                break
            if o2 is None:
                break
            standins.append((o2, zeros))
            res = run_build(va, src, img, False, build, (o2, zeros))
            if res['status'] in ('EQUAL', 'INCONSISTENT'):
                if log:
                    save_attempt(va, res)
                return res
            # the length without the removal says little: the line after the removal does
            why = [x for x in res['problems'] if 'dropped-argument setup(s) removed' in x] or res['problems'] or [res['status']]
            problems.append('with the stand-in %#x for the zeros passed for dropped arguments: %s' % (number, why[0]))
    # a dropped register argument whose setup moved the code around it: the unit is compiled once more without that
    # parameter, the later arguments keep their registers (reviewed table only, tools/regargs.py)
    import regargs

    def without_arguments(floats):
        """Compares copies of the unit compiled without the dropped register arguments; with `floats`, those of callees that take
        stack arguments too, which tools/regargs.py passes as floats."""
        nonlocal obj, c, ltcg_removed, homeslot_changes, funcs, tsym, status, problems
        if status != 'DIFF' or build != 'unit' or not regargs.ENABLED or copy or \
                abs(standin.size(unit_obj, unit_sym) - functions().get(va, {}).get('size', 0)) > 64:
            return
        import homeslot, ltcg
        up = []
        try:
            o2, s2, recs, no = regargs.attempt(src, unit_obj, unit_sym, c.marker_for, up, floats)
        except regargs.Refused as e:
            o2, no = None, [str(e)]
        said = 'without the dropped register arguments%s: not tried, %s' % (', one of them a float' if floats and o2 else '', '; '.join(no))
        if no and said not in problems:
            problems.append(said)
        for o2, s2, recs, higher in ([(o2, s2, recs, '')] if o2 else []) + [u + (', the setups after the float one place further up',) for u in up]:
            if status != 'DIFF':
                break
            o3, recs3 = ltcg.strip(o2, s2, Comparer(img, o2, defs, refs).marker_for, ltcg.table(False))
            for o4, more in ((o2, []), (o3, recs3)):
                if o4 is None or status != 'DIFF':
                    continue
                o5, hnotes = homeslot.normalise(o4, o4.symbols[s2['idx']], img, int(va, 16), homeslot.argument_slots(src, int(va, 16)))
                for o6, moved in ((o4, []), (o5, hnotes)):
                    if o6 is None or status != 'DIFF':
                        continue
                    c2 = Comparer(img, o6, defs, refs)
                    try:
                        c2.reference(o6.symbols[s2['idx']], int(va, 16), 0, 'target')
                        obj, c, ltcg_removed, homeslot_changes = o6, c2, ltcg_removed + recs + more, homeslot_changes + moved
                        funcs = obj.functions()
                        tsym = [obj.symbols[s2['idx']]]
                        status, problems = 'EQUAL', []
                        c.notes.append('  LTCG: compiled without %d dropped register argument(s), the later ones kept in their registers%s: %s' % (
                            len(recs), higher, ', '.join('arg %d of %s at %s' % (r['argument'], r['name'], r['at']) for r in recs)))
                        if more:
                            c.notes.append('  LTCG: removed %d dropped-argument setup(s): %s' % (len(more), ', '.join(
                                '%s %s (arg %d of %s)' % (r['at'], r['removed'], r['argument'], r['name'] or r['callee']) for r in more)))
                        if moved:
                            c.notes.append('  home slots: ' + '; '.join(moved))
                    except Mismatch as e8:
                        problems.append('compiled without %d dropped register argument(s)%s: %s' % (len(recs), higher, e8))
    without_arguments(False)
    # a dropped register argument of a callee that also takes stack arguments: the call's other setups stand one place further up
    # in the original (reviewed table only, tools/argslots.py); tried last, so what another rule explains keeps its explanation
    import argslots
    if status == 'DIFF' and build == 'unit' and argslots.ENABLED and (slots or not copy):
        import homeslot, ltcg
        homes = homeslot.argument_slots(src, int(va, 16))
        for o2, moved in argslots.attempt(unit_obj, unit_sym, c.marker_for):
            o3, recs3 = ltcg.strip(o2, o2.symbols[unit_sym['idx']], c.marker_for, ltcg.table(False))
            if o3 is None:
                continue
            o4, hnotes = homeslot.normalise(o3, o3.symbols[unit_sym['idx']], img, int(va, 16), homes)
            for o5, home in ((o3, []), (o4, hnotes)):
                if o5 is None or status != 'DIFF':
                    continue
                c2 = Comparer(img, o5, defs, refs)
                try:
                    c2.reference(o5.symbols[unit_sym['idx']], int(va, 16), 0, 'target')
                    obj, c, ltcg_removed, homeslot_changes = o5, c2, recs3, homeslot_changes + home
                    for r in recs3:
                        for m in moved:
                            if m['callee'] == r['callee'] and m['argument'] == r['argument']:
                                r['moved_up'] = m['moved']
                    funcs = obj.functions()
                    tsym = [obj.symbols[unit_sym['idx']]]
                    status, problems = 'EQUAL', []
                    c.notes.append('  LTCG: the setups after %d dropped register argument(s) moved up one place: %s' % (
                        len(moved), ', '.join('%s (arg %d of %s at %s)' % ('; '.join(m['moved']), m['argument'], m['name'], m['at']) for m in moved)))
                    c.notes.append('  LTCG: removed %d dropped-argument setup(s): %s' % (len(recs3), ', '.join(
                        '%s %s (arg %d of %s)' % (r['at'], r['removed'], r['argument'], r['name'] or r['callee']) for r in recs3)))
                    if home:
                        c.notes.append('  home slots: ' + '; '.join(home))
                except Mismatch as e9:
                    problems.append('with the setups after %d dropped register argument(s) moved up: %s' % (len(moved), e9))
            if status != 'DIFF':
                break
        # the same with the numbers that stood in for the zeros above: those objects are compiled already
        for copied in standins if status == 'DIFF' else ():
            res = run_build(va, src, img, False, build, copied, True)
            if res['status'] in ('EQUAL', 'INCONSISTENT'):
                if log:
                    save_attempt(va, res)
                return res
    without_arguments(True)                                 # what a simpler rule explains keeps its explanation
    # other marked definitions in the file are compared at their own addresses
    for k, v in defs.items():
        if va_key(v) == va:
            continue
        s = [f for f in funcs if undecorate_base(f['name']) == k]
        if s:
            try:
                c.reference(s[0], v, 0, 'helper')
            except Mismatch as e:
                problems.append('helper ' + str(e))
                status = 'DIFF'
    # equal bytes, but a variable of the unit in two places
    if status == 'EQUAL' and c.torn():
        status = 'DIFF'
        problems = ['the bytes are equal, but ' + '; '.join(c.torn())] + problems
    # a function D2RLoader overwrote more than half of cannot be proven by the bytes that are left
    tsize = functions().get(va, {}).get('size', 0)
    # only the ranges this compare restored: a suspected width patch your source did not take is still compared
    f0 = int(va, 16)
    masked = sum(max(0, min(int(r['va'], 16) + r['length'], f0 + tsize) - max(int(r['va'], 16), f0))
                 for r in {r['va']: r for r in c.restored}.values())
    if status == 'EQUAL' and tsize and masked * 2 > tsize:
        status = 'TOO_PATCHED'
        problems.append('D2RLoader overwrote %d of this function\'s %d bytes; the rest cannot prove the source. '
                        'Park it with that reason.' % (masked, tsize))
    compared = {i for i, _ in c.done}
    extra = [undecorate_base(f['name']) for f in funcs if f['idx'] not in compared]
    if extra and target.startswith('thunk:'):
        # a compiler-made thunk unit needs a class, a constructor and a vtable: its other bodies are helpers
        c.notes.append('  helper bodies in the thunk unit (not compared): ' + ', '.join(extra))
        extra = []
    if extra:
        problems.append('bodies not compared (no marker and not used by the target): ' + ', '.join(extra))
    if status == 'EQUAL':
        # the bytes match; the source must also agree with the verified tree (tools/consistency.py)
        import consistency, headers
        found = headers.probe(open(src, errors='replace').read(), tag='match_' + short(va))
        bad = consistency.check(src, va, probed=found or [])
        if bad:
            status = 'INCONSISTENT'
            problems = ['the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):'] + \
                ['  ' + b for b in bad] + problems
    ltcg_unreviewed = []
    if ltcg_removed:
        import ltcg
        other = [r for r in ltcg_removed if r.get('function')]
        if other:
            c.notes.append("  LTCG: removed %d dropped-argument setup(s) in the unit's other bodies: %s" % (len(other), ', '.join(
                '%s%s %s (arg %d of %s)' % (r['function'], r['at'], r['removed'], r['argument'], r['name'] or r['callee']) for r in other)))
        ltcg_unreviewed = [dict(callee=k, argument0=p, status='not reviewed') for k, p in ltcg.unreviewed(ltcg_removed)]
        for u in ltcg_unreviewed:
            c.notes.append('  NOT REVIEWED: this match drops argument %d (counted from 0) of %s, which is not in '
                           'build/ltcg_dropped_args.json; submit.py refuses it until the verifier has checked the entry'
                           % (u['argument0'], u['callee']))
    if marker_warnings:
        c.notes.extend('  warning: ' + w for w in marker_warnings)
    if build == 'ltcg' and status == 'EQUAL':
        c.notes.append('  compiled as retail was: /GL, code generated by the linker (/LTCG)')
    verified = sorted({va_key(S) for i, S in c.done if obj.symbols[i]['type'] == 0x20}) if status == 'EQUAL' else []
    restored = list({r['va']: r for r in c.restored}.values()) if status in ('EQUAL', 'TOO_PATCHED') else []
    if status == 'EQUAL' and c.import_bindings:
        c.notes.append('  names %d import slot(s) nobody had named: %s (build/imports.json gets them when this verifies)'
                       % (len(c.import_bindings), ', '.join('%s=%s' % (k, va_key(v)) for k, v in sorted(c.import_bindings.items()))))
    if restored:
        c.notes.append('  restored %d D2RLoader-patched range(s): %s' % (len(restored), ', '.join(
            '%s %s (%d B)' % (r['va'], r['kind'], r['length']) for r in restored)))
    if copy and status == 'EQUAL':
        c.notes.append('  LTCG: compiled with %#x in place of the 0 passed for %s, and its setup removed' % (copy[1][0]['number'], ', '.join(
            'arg %d of %s (%d call%s)' % (r['argument'], r['name'], r['zeros'], 's' * (r['zeros'] > 1)) for r in copy[1])))
    if status == 'EQUAL' and unit_opt_label(src):
        c.notes.append('  compiled for size: /O%s from "// iblis: opt:%s" (label opt=O%s)' % (unit_opt_label(src), unit_opt_label(src), unit_opt_label(src)))
    if status == 'EQUAL' and unit_tls_label(src):
        c.notes.append('  compiled for an .exe: /GA from "// iblis: tls:exe"')
    # for the logged result that submit.py reads; the verifier asks for itself (run_verifier)
    tls_unneeded = equal_without_tls(va, src, img, build) if status == 'EQUAL' and log and unit_tls_label(src) else None
    if tls_unneeded:
        c.notes.append('  EQUAL without "// iblis: tls:exe" too: remove the line, submit.py refuses it where it isn\'t needed')
    if status in ('EQUAL', 'INCONSISTENT'):
        ACCEPTED.update(va=va, obj=obj, sym=obj.symbols[tsym[0]['idx']])
    res = dict(status=status, va=va, target=target, problems=problems, compared=c.notes, functions_verified=verified,
               restored=restored, ltcg=ltcg_removed if status == 'EQUAL' else [], ltcg_unreviewed=ltcg_unreviewed, pgo=pgo_changes if status == 'EQUAL' else [], homeslot=homeslot_changes if status == 'EQUAL' else [], standin=copy[1] if copy and status == 'EQUAL' else [],
               imports={k: va_key(v) for k, v in sorted(c.import_bindings.items())} if status == 'EQUAL' else {},
               source_sha256=sha256(src), cl=CFG['toolchain']['cl_version_used'], build=build, std=unit_standard(src) or 'c++14', opt=('O' + unit_opt_label(src)) if unit_opt_label(src) else None, tls=unit_tls_label(src), tls_unneeded=tls_unneeded, time=time.strftime('%Y-%m-%d %H:%M:%S'))
    if log:
        save_attempt(va, res)
    return res


def save_attempt(va, res):
    """Add a compare to the function's attempt log."""
    va, problems = va_key(va), res['problems']
    p = os.path.join(WORK, short(va), 'attempts.json')
    hist = json.load(open(p)) if os.path.exists(p) else []
    hist.append({k: res[k] for k in ('time', 'status', 'source_sha256')} | {'first_problem': (problems or [''])[0]})
    os.makedirs(os.path.dirname(p), exist_ok=True)
    json.dump(hist, open(p, 'w'), indent=1)
    json.dump(res, open(os.path.join(WORK, short(va), 'last_compare.json'), 'w'), indent=1)


def distance(res):
    """How far a compare is from EQUAL, for tools/grind.py: 0 when the bytes match, else the differing byte count,
    else a size difference, else None (no object to compare)."""
    import re
    if res['status'] in ('EQUAL', 'INCONSISTENT', 'TOO_PATCHED'):
        return 0
    first = (res.get('problems') or [''])[0]
    m = re.search(r'(\d+) byte\(s\) differ', first)
    if m:
        return int(m.group(1))
    m = re.search(r'ours is (\d+) bytes, the original is (\d+)', first)
    if m:
        return 1000 + abs(int(m.group(1)) - int(m.group(2)))
    return None


def record_try(va, res, scratch, src=None):
    """Every compile, scratch or not, goes into work/<VA>/tries.json; tools/grind.py reads it to tell a function
    that is still moving from one that is stuck. It is a record, never a cap."""
    p = os.path.join(WORK, short(va), 'tries.json')
    try:
        hist = json.load(open(p)) if os.path.exists(p) else []
    except ValueError:
        hist = []
    d = distance(res)
    best = min((x['distance'] for x in hist if x.get('distance') is not None), default=None)
    hist.append(dict(time=time.strftime('%Y-%m-%d %H:%M:%S'), scratch=bool(scratch), status=res['status'],
                     distance=d, first_problem=(res.get('problems') or [''])[0][:300]))
    os.makedirs(os.path.dirname(p), exist_ok=True)
    json.dump(hist, open(p, 'w'), indent=1)
    if d is not None and (best is None or d <= best) and src and os.path.exists(src):
        # the closest source so far: release.py hands it to the next agent if it beats everyone else's
        shutil.copyfile(src, os.path.join(os.path.dirname(p), 'best.cpp'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('va')
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--src')
    ap.add_argument('--scratch', action='store_true', help='not logged as an attempt (and cannot be submitted)')
    ap.add_argument('--ltcg', action='store_true',
                    help='also build the unit with /GL and /LTCG and show how that compares (a diagnostic: never a result)')
    a = ap.parse_args()
    src = a.src or os.path.join(WORK, short(a.va), 'candidate.cpp')
    if not os.path.exists(src):
        die('%s does not exist: run tools/brief.py %s first' % (src, a.va))
    if a.dry:
        import consistency
        err = dry_check(src, a.va)
        bad = [] if err else consistency.check(src, a.va)
        print('dry check: ' + (err or ('the source disagrees with the verified tree:' if bad else 'ok')))
        for b in bad:
            print('  ' + b)
        sys.exit(1 if err or bad else 0)
    img = Image(settings()['image'])
    res = run(a.va, src, img, log=not a.scratch)
    record_try(a.va, res, a.scratch, src)
    if a.scratch:
        print('(scratch: not logged; run without --scratch before submitting)')
    print(res['status'])
    for p in res['problems']:
        print('  ' + p)
    for n in res.get('compared', []):
        print(n)
    if a.ltcg:
        r = run_build(a.va, src, img, False, 'ltcg')
        print('diagnostic, not a result: built with /GL and /LTCG against stubs: %s %s' % (r['status'], (r['problems'] or [''])[0]))
    sys.exit(0 if res['status'] == 'EQUAL' else 1)


if __name__ == '__main__':
    main()
