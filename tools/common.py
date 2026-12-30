"""Shared helpers for the Iblis-2R tools. Python 3.9+; brief.py also needs capstone (pip install capstone).

Your settings live in ~/.iblis-2r.json (written by setup.py):
  {"image": ".../d2r91923.exe", "cl": ".../cl.exe", "runner": "native" | "wine", "name": "yourname"}
"""
import tempfile, hashlib, json, os, random, re, shutil, string, struct, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CFG = json.load(open(os.path.join(ROOT, 'build', 'config.json')))
BASE = 0x140000000
Q = os.path.join(ROOT, 'queue')
WORK = os.path.join(ROOT, 'work')
SETTINGS = os.environ.get('IBLIS_2R_SETTINGS') or os.path.expanduser('~/.iblis-2r.json')


def die(msg, code=2):
    sys.stdout.flush()
    print('error: ' + msg, file=sys.stderr)
    release_lock()
    sys.exit(code)


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


def settings():
    if not os.path.exists(SETTINGS):
        die('missing ~/.iblis-2r.json: run tools/setup.py first (see CONTRIBUTING.md)')
    s = json.load(open(SETTINGS))
    for k in ('image', 'cl', 'name'):
        if k not in s:
            die('~/.iblis-2r.json needs %r: run tools/setup.py again' % k)
    n = CFG['image'].get('size')
    if n and os.path.exists(s['image']) and os.path.getsize(s['image']) != n:
        die('the image in your settings (%s) is not build 91923, which this project moved to on 2026-12-24 (docs/BUILD91923.md). '
            'Get d2r91923.exe from the owner, then run: python tools/setup.py --image PATH' % s['image'])
    return s


def va_key(va):
    """Normalise '0x14048FF00', '14048ff00' or an int to the canonical '0x000000014048FF00'."""
    v = va if isinstance(va, int) else int(str(va), 16)
    if v < BASE:
        v += BASE   # an RVA was given
    return '0x%016X' % v


def short(va):
    return va_key(va)[-9:]   # '14048FF00': folder names under work/ and queue/


# ---------------------------------------------------------------- the image

# The image imports the Winsock 1.1 functions by number, as the Windows SDK's ws2_32.lib says it: the library gives each of these
# names its fixed ordinal, so a source that calls one by name links to exactly that slot.
WS2_32_ORDINALS = {1: 'accept', 2: 'bind', 3: 'closesocket', 4: 'connect', 5: 'getpeername', 6: 'getsockname', 7: 'getsockopt', 8: 'htonl',
                   9: 'htons', 10: 'ioctlsocket', 11: 'inet_addr', 12: 'inet_ntoa', 13: 'listen', 14: 'ntohl', 15: 'ntohs', 16: 'recv',
                   17: 'recvfrom', 18: 'select', 19: 'send', 20: 'sendto', 21: 'setsockopt', 22: 'shutdown', 23: 'socket',
                   51: 'gethostbyaddr', 52: 'gethostbyname', 57: 'gethostname', 111: 'WSAGetLastError', 112: 'WSASetLastError',
                   115: 'WSAStartup', 116: 'WSACleanup', 151: '__WSAFDIsSet'}
# The same for the automation library: the eleven numbers this image imports, as the SDK's oleaut32.lib has them.
OLEAUT32_ORDINALS = {2: 'SysAllocString', 4: 'SysAllocStringLen', 6: 'SysFreeString', 7: 'SysStringLen', 8: 'VariantInit', 9: 'VariantClear',
                     10: 'VariantCopy', 19: 'SafeArrayGetUBound', 20: 'SafeArrayGetLBound', 23: 'SafeArrayAccessData', 24: 'SafeArrayUnaccessData'}
IMPORT_ORDINALS = {'ws2_32.dll': WS2_32_ORDINALS, 'oleaut32.dll': OLEAUT32_ORDINALS}


class Image:
    def __init__(self, path):
        self.d = open(path, 'rb').read()
        pe = struct.unpack_from('<I', self.d, 0x3c)[0]
        n = struct.unpack_from('<H', self.d, pe + 6)[0]
        opt = pe + 24
        so = opt + struct.unpack_from('<H', self.d, pe + 20)[0]
        self.secs = []
        for i in range(n):
            name, vs, va, rs, rp = struct.unpack_from('<8sIIII', self.d, so + 40 * i)
            self.secs.append((name.rstrip(b'\0').decode(), va, vs, rp, rs))
        self.dirs = [struct.unpack_from('<II', self.d, opt + 112 + 8 * i) for i in range(16)]
        self._imports = None
        self._pdata = None

    def section(self, rva):
        for name, va, vs, rp, rs in self.secs:
            if va <= rva < va + max(vs, rs):
                return name

    def read(self, rva, n):
        for name, va, vs, rp, rs in self.secs:
            if va <= rva < va + max(vs, rs):
                o = rva - va
                b = self.d[rp + o: rp + min(o + n, rs)] if o < rs else b''
                return b + b'\0' * (n - len(b))
        raise ValueError('address %#x is outside the image' % (BASE + rva))

    def cstr(self, rva, limit=300):
        return self.read(rva, limit).split(b'\0')[0].decode('latin1')

    def imports(self):
        """IAT slot rva -> 'dll!name'."""
        if self._imports is None:
            self._imports = {}
            rva, size = self.dirs[1]
            o = 0
            ij = os.path.join(ROOT, 'build', 'imports.json')
            if os.path.exists(ij):
                # this image's own import directory is not the game's (build/imports.json says why): its slots and
                # the names learned for them stand in for it. '?' means a slot nobody has named yet.
                j = json.load(open(ij))
                for va in j['slots']:
                    self._imports[int(va, 16) - BASE] = '?!' + j['named'].get(va, '?')
                rva = 0
            while rva and True:
                ilt, _, _, name_rva, iat = struct.unpack_from('<IIIII', self.read(rva + o, 20))
                if not name_rva:
                    break
                dll = self.cstr(name_rva).lower()
                thunk = ilt or iat
                i = 0
                while True:
                    e = struct.unpack('<Q', self.read(thunk + 8 * i, 8))[0]
                    if not e:
                        break
                    nm = ('#%d' % (e & 0xFFFF)) if e >> 63 else self.cstr((e & 0x7FFFFFFF) + 2)
                    self._imports[iat + 8 * i] = dll + '!' + (IMPORT_ORDINALS.get(dll, {}).get(e & 0xFFFF, nm) if e >> 63 else nm)
                    i += 1
                o += 20
        return self._imports

    def unwind(self, rva):
        """The .pdata entry (begin, end, unwind rva) whose begin is rva, or None (leaf function)."""
        if self._pdata is None:
            self._pdata = {}
            prva, psize = self.dirs[3]
            for o in range(0, psize, 12):
                b, e, u = struct.unpack_from('<III', self.read(prva + o, 12))
                if b:
                    self._pdata.setdefault(b, (b, e, u))
            self._pstarts = sorted(self._pdata)
        return self._pdata.get(rva)

    def handler(self, rva):
        """(handler VA, rva of its handler data) from the unwind info of the .pdata entry at rva, or None."""
        pd = self.unwind(rva)
        if not pd:
            return None
        u = pd[2]
        hdr = self.read(u, 4)
        if not (hdr[0] >> 3) & 3:
            return None
        at = u + 4 + ((hdr[2] + 1) & ~1) * 2
        return BASE + struct.unpack('<I', self.read(at, 4))[0], at + 4

    def funclets(self, rva):
        """The funclets of the function whose .pdata entry starts at rva: [(funclet rva, kind)], kind one of
        'dtor' (a C++ unwind action), 'catch' (a catch block), 'filter' or 'finally' (__try). The compiler emits
        each with its parent, and the linker gathers them in .text$x away from it. Read from the parent's
        __CxxFrameHandler4 tables (also behind __GSHandlerCheck_EH4) and __C_specific_handler scope tables (also
        behind __GSHandlerCheck_SEH); FH3 tables are read too. Only funclets that have .pdata entries of their own are
        returned."""
        h = self.handler(rva)
        if not h:
            return []
        known = {int(v, 16): k for k, v in CFG.get('known_symbols', {}).items()}
        name, data = known.get(h[0]), h[1]
        out = []
        try:
            if name in ('__CxxFrameHandler4', '__GSHandlerCheck_EH4'):
                out = self._fh4(struct.unpack('<I', self.read(data, 4))[0])
            elif name in ('__CxxFrameHandler3', '__GSHandlerCheck_EH'):
                out = self._fh3(struct.unpack('<I', self.read(data, 4))[0])
            elif name in ('__C_specific_handler', '__GSHandlerCheck_SEH'):
                n = struct.unpack('<I', self.read(data, 4))[0]
                for i in range(min(n, 256)):
                    b, e, hnd, jt = struct.unpack('<IIII', self.read(data + 4 + 16 * i, 16))
                    if hnd > 1:
                        out.append((hnd, 'filter' if jt else 'finally'))
        except (ValueError, struct.error, IndexError):
            return []
        self.unwind(0)
        seen, res = set(), []
        for f, kind in out:
            # a runtime function used as a handler (__std_terminate makes a noexcept frame terminate) is no funclet
            if f + BASE in known:
                continue
            if f in self._pdata and f != rva and f not in seen:
                seen.add(f)
                res.append((f, kind))
        return res

    @staticmethod
    def _fh4_unsigned(b, p):
        """FH4's compressed unsigned integer at b[p]: (value, next p). The low bits of the first byte give the length."""
        neg = (-1, -2, -1, -3, -1, -2, -1, -4, -1, -2, -1, -3, -1, -2, -1, -5)[b[p] & 15]
        shift = (25, 18, 25, 11, 25, 18, 25, 4, 25, 18, 25, 11, 25, 18, 25, 0)[b[p] & 15]
        n = -neg
        if n == 5:
            return struct.unpack_from('<I', b, p + 1)[0], p + 5
        raw = int.from_bytes(b[p:p + n] + b'\0' * (4 - n), 'little') << (8 * (4 - n))
        return (raw & 0xFFFFFFFF) >> shift, p + n

    def _fh4(self, fi):
        U = self._fh4_unsigned
        b = self.read(fi, 64)
        hdr, p = b[0], 1
        if hdr & 4:                         # BBT flags
            _, p = U(b, p)
        out = []
        unwind = trymap = None
        if hdr & 8:
            unwind = struct.unpack_from('<i', b, p)[0]; p += 4
        if hdr & 16:
            trymap = struct.unpack_from('<i', b, p)[0]; p += 4
        if unwind:
            m = self.read(unwind, 4096)
            n, q = U(m, 0)
            for _ in range(min(n, 1024)):
                nxt, q = U(m, q)
                kind = nxt & 3
                if kind in (1, 2):         # the object's own destructor (an ordinary function), on an object
                    q += 4                 # in the frame (or through a pointer to it): not a funclet
                    _, q = U(m, q)
                elif kind == 3:            # an unwind funclet given by its rva
                    out.append((struct.unpack_from('<i', m, q)[0], 'dtor')); q += 4
        if trymap:
            m = self.read(trymap, 4096)
            n, q = U(m, 0)
            for _ in range(min(n, 256)):
                for _f in range(3):        # tryLow, tryHigh, catchHigh
                    _, q = U(m, q)
                harr = struct.unpack_from('<i', m, q)[0]; q += 4
                hm = self.read(harr, 2048)
                hn, r = U(hm, 0)
                for _h in range(min(hn, 64)):
                    hh = hm[r]; r += 1
                    if hh & 1:
                        _, r = U(hm, r)    # adjectives
                    if hh & 2:
                        r += 4             # dispType
                    if hh & 4:
                        _, r = U(hm, r)    # dispCatchObj
                    out.append((struct.unpack_from('<i', hm, r)[0], 'catch')); r += 4
                    for _c in range((hh >> 4) & 3):     # continuation addresses
                        if hh & 8:
                            r += 4
                        else:
                            _, r = U(hm, r)
        return out

    def _fh3(self, fi):
        magic, maxstate, punwind, ntry, ptry = struct.unpack('<IiIiI', self.read(fi, 20))
        if magic & 0xFFFFFFF0 != 0x19930520:
            return []
        out = []
        for i in range(min(maxstate, 1024)):
            to, action = struct.unpack('<iI', self.read(punwind + 8 * i, 8))
            if action:
                out.append((action, 'dtor'))
        for i in range(min(ntry, 256)):
            lo, hi, ch, nc, parr = struct.unpack('<iiiiI', self.read(ptry + 20 * i, 20))
            for j in range(min(nc, 64)):
                adj, ptype, disp, handler, frame = struct.unpack('<IIiIi', self.read(parr + 20 * j, 20))
                out.append((handler, 'catch'))
        return out

    def chain_parent(self, u):
        """For an unwind info with UNW_FLAG_CHAININFO, the begin rva of the entry it continues, else None."""
        hdr = self.read(u, 4)
        if not (hdr[0] >> 3) & 4:
            return None
        n = hdr[2]
        return struct.unpack('<I', self.read(u + 4 + ((n + 1) & ~1) * 2, 4))[0]

    def unwind_chain(self, rva):
        """The root entry at rva followed by every later entry chained (directly or through another) to it:
        MSVC splits one function's unwind data this way, so together they span the whole function."""
        root = self.unwind(rva)
        if not root:
            return []
        out, members = [root], {rva}
        i = self._pstarts.index(rva) + 1
        while i < len(self._pstarts):
            e = self._pdata[self._pstarts[i]]
            # an entry can continue one that comes later (the linker folds equal unwind infos): follow it to the root
            parent, seen = self.chain_parent(e[2]), set()
            while parent not in members and parent in self._pdata and parent not in seen:
                seen.add(parent)
                parent = self.chain_parent(self._pdata[parent][2])
            if parent not in members:
                break
            out.append(e)
            members.add(e[0])
            i += 1
        return out


# ---------------------------------------------------------------- COFF objects

REL = {0x1: 'ADDR64', 0x2: 'ADDR32', 0x3: 'ADDR32NB', 0x4: 'REL32', 0x5: 'REL32_1', 0x6: 'REL32_2',
       0x7: 'REL32_3', 0x8: 'REL32_4', 0x9: 'REL32_5', 0xA: 'SECTION', 0xB: 'SECREL'}
REL_SIZE = {'ADDR64': 8, 'SECTION': 2}


class Obj:
    def __init__(self, path):
        d = self.d = bytes(path) if isinstance(path, (bytes, bytearray)) else open(path, 'rb').read()
        machine, nsec = struct.unpack_from('<HH', d, 0)
        if machine == 0 and nsec == 0xFFFF:
            # /bigobj header: sig1, sig2, version, machine, time, clsid[16], sizeofdata, flags, metasize, metaoff, nsec, symptr, nsym
            nsec, symptr, nsym = struct.unpack_from('<III', d, 44)
            hdr, symsz, optsz = 56, 20, 0
        else:
            _, _, _, symptr, nsym, optsz, _ = struct.unpack_from('<HHIIIHH', d, 0)
            hdr, symsz = 20, 18
        self.symsz = symsz
        self.strtab = symptr + nsym * symsz
        self.sections = []
        for i in range(nsec):
            o = hdr + optsz + 40 * i
            name, vs, va, rs, rp, relp, _, nrel, _, ch = struct.unpack_from('<8sIIIIIIHHI', d, o)
            relocs = [struct.unpack_from('<IIH', d, relp + 10 * r) for r in range(nrel)]
            self.sections.append(dict(name=self._name(name), data=d[rp:rp + rs] if rp else b'\0' * rs, ch=ch,
                                      relocs=[(off, sym, REL.get(t, hex(t))) for off, sym, t in relocs]))
        self.symbols = {}
        i = 0
        while i < nsym:
            o = symptr + symsz * i
            if symsz == 18:
                name, value, sec, typ, cls, naux = struct.unpack_from('<8sIhHBB', d, o)
            else:
                name, value, sec, typ, cls, naux = struct.unpack_from('<8sIiHBB', d, o)
            self.symbols[i] = dict(idx=i, name=self._name(name), value=value, sec=sec, type=typ, cls=cls)
            if cls == 105 and naux:
                # a weak external (the vtable's ??_E vector deleting destructor): its aux record names the symbol
                # the linker takes when nothing else defines it (the ??_G scalar one)
                self.symbols[i]['weak_default'] = struct.unpack_from('<I', d, o + symsz)[0]
            i += 1 + naux

    def _name(self, raw):
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]
            return self.d[self.strtab + off:self.d.index(b'\0', self.strtab + off)].decode('latin1')
        if raw.startswith(b'/') and raw[1:].rstrip(b'\0').isdigit():
            off = int(raw[1:].rstrip(b'\0'))
            return self.d[self.strtab + off:self.d.index(b'\0', self.strtab + off)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')

    def defined(self, sym):
        return sym['sec'] > 0

    def extent(self, sym):
        """(section, start, end) of a defined symbol: up to the next symbol in its section, or the section end."""
        sec = self.sections[sym['sec'] - 1]
        later = [s['value'] for s in self.symbols.values()
                 if s['sec'] == sym['sec'] and s['value'] > sym['value'] and s['cls'] in (2, 3, 6)]
        return sec, sym['value'], min(later) if later else len(sec['data'])

    def functions(self):
        return [s for s in self.symbols.values() if s['type'] == 0x20 and s['sec'] > 0
                and self.sections[s['sec'] - 1]['name'].startswith('.text') and not is_funclet_label(s['name'])]


def is_funclet_label(name):
    """'__catch$<parent>$<n>' marks where a catch funclet's body begins, after its prologue: the compiler gives it the
    function type, but it is a label inside the funclet ?catch$<n>@..., not a function of its own."""
    return name.startswith('__catch$')


# MSVC's codes for special member names: '??2@YA...' is operator new, '??4CFoo@@...' is CFoo::operator=
OPERATOR_CODES = {
    '2': 'new', '3': 'delete', '4': '=', '5': '>>', '6': '<<', '7': '!', '8': '==', '9': '!=', 'A': '[]',
    'C': '->', 'D': '*', 'E': '++', 'F': '--', 'G': '-', 'H': '+', 'I': '&', 'J': '->*', 'K': '/', 'L': '%',
    'M': '<', 'N': '<=', 'O': '>', 'P': '>=', 'Q': ',', 'R': '()', 'S': '~', 'T': '^', 'U': '|', 'V': '&&',
    'W': '||', 'X': '*=', 'Y': '+=', 'Z': '-=', '_0': '/=', '_1': '%=', '_2': '>>=', '_3': '<<=', '_4': '&=',
    '_5': '|=', '_6': '^=', '_U': 'new[]', '_V': 'delete[]',
}


def undecorate_base(name):
    """'?SUNIT_GetGameFromUnit@@YA...' -> 'SUNIT_GetGameFromUnit'; '?Get@CFoo@@QEAA...' -> 'CFoo::Get'; C names as is.
    Special members: '??2@...' -> 'operator new', '??4CFoo@@...' -> 'CFoo::operator=', '??0CFoo@@' -> 'CFoo::CFoo',
    '??1CFoo@@' -> 'CFoo::~CFoo', '??$NarrowCast@H@@...' -> 'NarrowCast'. Anything else starting '??' as is."""
    if not name.startswith('?'):
        return name
    if name.startswith('??$'):
        return name[3:].split('@')[0]
    if name.startswith('??'):
        rest = name[2:]
        code = rest[:2] if rest.startswith('_') else rest[:1]
        after = rest[len(code):]
        scope = '' if after.startswith('@') else after.split('@@')[0]   # '??2@YA...': a global operator
        parts = [x for x in scope.split('@') if x] if scope else []
        if code in ('0', '1') and parts:
            member = parts[0] if code == '0' else '~' + parts[0]
        elif code in OPERATOR_CODES:
            member = 'operator' + (' ' if OPERATOR_CODES[code][0].isalpha() else '') + OPERATOR_CODES[code]
        else:
            return name
        return '::'.join(list(reversed(parts)) + [member])
    parts = name[1:].split('@@')[0].split('@')
    return '::'.join(reversed(parts))


# ---------------------------------------------------------------- markers in a candidate source

MARK_DEF = re.compile(r'^\s*//\s*(0x[0-9A-Fa-f]+)\s*$')
MARK_THUNK = re.compile(r'^\s*//\s*(0x[0-9A-Fa-f]+)\s+thunk\s+(vcall|adjustor|vdtor):([A-Za-z_?][\w@$?:]*)\s*$')
MARK_TRAIL = re.compile(r'//\s*(0x[0-9A-Fa-f]{6,16})\s*$')
IDENT = re.compile(r'([A-Za-z_~][\w:~<>]*)\s*(?:\(|\[|;|=|$)')


OPERATOR_DECL = re.compile(r'((?:[A-Za-z_][\w]*::)*)operator\s*(new\s*\[\s*\]|delete\s*\[\s*\]|new|delete|'
                           r'\(\s*\)|\[\s*\]|->\*|->|<<=|>>=|<=|>=|==|!=|&&|\|\||\+\+|--|<<|>>|[-+*/%^&|~!=<>,]=?)\s*\(')


def _ident(decl):
    """The declared name in a declaration or definition line (the identifier just before '(' or the last one).
    Operators come back as written in undecorate_base: 'operator new', 'operator delete[]', 'CFoo::operator='."""
    decl = decl.split('//')[0]
    decl = re.sub(r'__declspec\s*\([^()]*\)', ' ', decl)   # __declspec(noinline) and the like are not the name
    # an explicit specialization's template arguments, just before its parameters, are not the name either
    # ('int WireFormatLite::MessageSizeNoVirtual<Foo>(const Foo& value)', which undecorates to the bare name)
    decl = re.sub(r'<[\w\s:,*&]*>\s*\(', '(', decl)
    m = OPERATOR_DECL.search(decl)
    if m:
        op = re.sub(r'\s+', '', m.group(2))
        return m.group(1) + 'operator' + (' ' if op[0].isalpha() else '') + op
    m = re.search(r'([A-Za-z_~][\w:~]*)\s*\(', decl)
    if m:
        return m.group(1)
    ids = re.findall(r'([A-Za-z_][\w:]*)\s*(?:\[[^\]]*\])?\s*(?:=.*)?;', decl)
    return ids[-1] if ids else None


INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
# where a unit's own #include "..." is looked up: the shared headers, then protoc's (Source/Proto/README.md)
INCLUDE_DIRS = [os.path.join(ROOT, 'Source', 'Include'), os.path.join(ROOT, 'Source', 'Proto')]


MARK_INSTANCE = re.compile(r'^\s*//\s*(0x[0-9A-Fa-f]{16})\s+instance:(.+?)\s*$')

# 'MessageSizeNoVirtual<Foo>(', 'allow_cast<const Foo*>(' or 'meta_node<void>::resolve(': an explicit specialization
SPECIALIZATION = re.compile(r'(\w+)<([^<>]+)>(::\w+)?\s*\(')


def specialization(line, qualified=False):
    """'Name<Arg>' or 'Class<Arg>::Name' for a declaration of an explicit specialization, spelled as mangled_spec()
    spells the compiler's symbol; None for anything else."""
    m = SPECIALIZATION.search(line)
    if not m:
        return None
    a = re.sub(r'\s+', ' ', m.group(2).strip())
    a = re.sub(r'\b(struct|class|enum) ', '', a)
    a = re.sub(r'(?<![\w:])::(?=\w)', '', a)          # '::bgs::protocol::Identity' is spelled 'bgs::protocol::Identity'
    a = re.sub(r'\s*([*&])\s*', r'\1', a)
    a = re.sub(r'^((?:unsigned )?\w+) const\b', r'const \1', a)
    owner = re.search(r'(\w+)::$', line[:m.start()]) if qualified else None
    return ('%s::' % owner.group(1) if owner else '') + '%s<%s>%s' % (m.group(1), a, m.group(3) or '')


_MANGLED_BASIC = {'X': 'void', 'H': 'int', 'I': 'unsigned int', '_J': '__int64', '_K': 'unsigned __int64', '_N': 'bool', 'D': 'char',
                  'E': 'unsigned char', 'F': 'short', 'G': 'unsigned short', 'M': 'float', 'N': 'double'}


def _mangled_type(s):
    """(C++ spelling, rest) of a type in a decorated name: basic types, classes, enums, and pointers, references and
    const over them. None for anything else."""
    for code, qual in (('$$CB', 'const '), ('$$CA', '')):
        if s.startswith(code):
            r = _mangled_type(s[len(code):])
            return r and (qual + r[0], r[1])
    m = re.match(r'(PE|QE|AE|\$\$QE)([AB])', s)
    if m:
        r = _mangled_type(s[m.end():])
        return r and (('const ' if m.group(2) == 'B' else '') + r[0] + {'PE': '*', 'QE': '*const', 'AE': '&', '$$QE': '&&'}[m.group(1)], r[1])
    m = re.match(r'(?:[TUV]|W4)((?:[A-Za-z_]\w*@)+)@', s)
    if m:
        # 'VIdentity@v1@account@protocol@bgs@@': innermost first
        return '::'.join(reversed(m.group(1)[:-1].split('@'))), s[m.end():]
    for n in (2, 1):
        if s[:n] in _MANGLED_BASIC:
            return _MANGLED_BASIC[s[:n]], s[n:]
    return None


def mangled_spec(raw, qualified=False):
    """specialization()'s spelling of a decorated name with one template argument, or None. qualified: with its class or
    namespace in front, as an instance marker writes it."""
    m = re.match(r'\?\?\$(\w+)@', raw)
    r = _mangled_type(raw[m.end():]) if m else None
    if r and r[1].startswith('@'):
        owner = re.match(r'@(\w+)@', r[1])
        return ('%s::' % owner.group(1) if qualified and owner else '') + '%s<%s>' % (m.group(1), r[0])
    m = re.match(r'\?(\w+)@\?\$(\w+)@', raw)
    r = _mangled_type(raw[m.end():]) if m else None
    if r and r[1].startswith('X@'):
        r = (r[0], r[1][1:])          # a defaulted `typename = void`
    if r and r[1].startswith('@'):
        return '%s<%s>::%s' % (m.group(2), r[0], m.group(1))
    return None


# markers() fills this: 'ns::Class::Member' -> {first parameter's type name: address} for members marked in their class,
# so two marked overloads (a message's MergeFrom(const Message&) and MergeFrom(const Itself&)) keep their own markers
OVERLOADS = {}


def first_parameter(decl):
    """The name of the type of a declaration's first parameter, without its scope ('' when there is none)."""
    m = re.search(r'\(([^,)]*)', decl)
    words = [w for w in re.findall(r'[A-Za-z_]\w*', m.group(1) if m else '') if w not in ('const', 'struct', 'class', 'void')]
    if not words:
        return ''
    scoped = re.search(r'((?:\w+\s*::\s*)+)(\w+)', m.group(1))
    return scoped.group(2) if scoped else words[0]


def overload_marker(raw, base):
    """The marker of the overload a decorated member name is, when its class marks more than one; else None."""
    marked = OVERLOADS.get(base, {})
    if len(marked) < 2 or '@@' not in raw:
        return None
    # a constructor's or a void member's parameters; other returns are left to the class's one marker
    m = re.match(r'[A-Z]E[AB][A-Z](?:X|@)(?:XZ$|[AP]E[AB][UV](?:(\d)|(\w+)@))', raw.split('@@', 1)[1])
    if not m:
        return None
    if m.group(1):
        return marked.get(base.split('::')[-2])      # a digit refers back to a name already spelled: the class itself
    return marked.get(m.group(2) or '')


# markers() fills this with the address markers it could not tie to a declaration (match.py reports them)
MARKER_WARNINGS = []


def _joined_declaration(lines, i):
    """The code of line i, joined with the lines before it while its parentheses close more than they open: a
    declaration whose parameters run over several lines carries its trailing marker on the last line."""
    decl = lines[i].split('//')[0]
    j = i
    while decl.count(')') > decl.count('(') and j > 0 and i - j < 12:
        prev = lines[j - 1].split('//')[0].rstrip()
        if not prev or prev.endswith((';', '{', '}')) or prev.lstrip().startswith('#'):
            break       # the line before ends a statement: this is no continuation, so it is not tied to it
        j -= 1
        decl = prev + ' ' + decl.lstrip()
    return decl


def markers(src_path, _seen=None):
    """(definitions, references): name -> address, following #include "..." into Source/Include and the file's folder.
    A '// 0xVA' line alone marks the next definition; a trailing '// 0xVA' marks a declaration of a callee/global.
    '// 0xVA thunk vcall:<Class>' or '// 0xVA thunk adjustor:<Class::Method>' marks a compiler-made thunk;
    '// 0xVA thunk vdtor:<Class>' a compiler-made scalar deleting destructor (??_G);
    '// 0xVA instance:any::basic_vtable<void>' the address of a template instance a header makes itself
    ('basic_vtable<*>': of every instance that has no marker of its own)."""
    if _seen is None:
        del MARKER_WARNINGS[:]
        OVERLOADS.clear()
    _seen = _seen if _seen is not None else set()
    _seen.add(os.path.abspath(src_path))
    includes, own_defs, own_refs, overloads, warnings = _own_markers(src_path)
    defs, refs = {}, {}
    for name in includes:
        for d in [os.path.dirname(os.path.abspath(src_path))] + INCLUDE_DIRS:
            h = os.path.join(d, name)
            if os.path.exists(h) and os.path.abspath(h) not in _seen:
                hd, hr = markers(h, _seen)
                refs.update(hr)
                refs.update(hd)   # a definition in a header is a reference from this file's point of view
                break
    defs.update(own_defs)
    refs.update(own_refs)
    for name, parameter, address in overloads:
        OVERLOADS.setdefault(name, {})[parameter] = address
    MARKER_WARNINGS.extend(warnings)
    return defs, refs


_OWN = {}       # path -> (its stat, what _own_markers read): a generated header is thousands of lines, read by every unit


def _own_markers(src_path):
    """(included names, definitions, references, overloads, warnings) of one file by itself."""
    st = os.stat(src_path)
    key = (st.st_mtime_ns, st.st_size)
    hit = _OWN.get(os.path.abspath(src_path))
    if hit and hit[0] == key:
        return hit[1]
    lines = open(src_path, errors='replace').read().splitlines()
    includes = [m.group(1) for m in map(INCLUDE.match, lines) if m]
    defs, refs, overloads, warnings = {}, {}, [], []
    scopes = None
    for i, line in enumerate(lines):
        if '0x' not in line:
            continue
        m = MARK_THUNK.match(line)
        if m:
            defs['thunk:%s:%s' % (m.group(2), m.group(3))] = int(m.group(1), 16)
            continue
        m = MARK_INSTANCE.match(line)
        if m:
            refs['QUAL:spec:' + m.group(2).replace(' *', '*')] = int(m.group(1), 16)
            continue
        m = MARK_DEF.match(line)
        if m:
            for nxt in lines[i + 1:i + 6]:
                if nxt.strip() and not nxt.strip().startswith('//') and not nxt.strip().startswith('#'):
                    name = _ident(nxt)
                    if name:
                        defs[name] = int(m.group(1), 16)
                    break
            continue
        m = MARK_TRAIL.search(line)
        if m and line.split('//')[0].strip():
            decl = _joined_declaration(lines, i)
            name = _ident(decl)
            if not name:
                warnings.append('%s:%d: the marker %s could not be tied to a declaration; a callee marked only this way gets no marker-based passes'
                                       % (os.path.basename(src_path), i + 1, m.group(1)))
            if name:
                refs[name] = int(m.group(1), 16)
                spec = specialization(decl)
                if spec:
                    # also under its argument, so two explicit specializations of one template keep their own markers
                    refs['QUAL:spec:' + spec] = refs['QUAL:spec:' + specialization(decl, True)] = int(m.group(1), 16)
                if scopes is None:
                    scopes = _scopes(lines)
                scope = scopes[i]
                if scope and '::' not in name:
                    overloads.append((scope + '::' + name, first_parameter(decl), int(m.group(1), 16)))
                    # also under its full name, so two classes' members of one name keep their own markers
                    refs['QUAL:' + scope + '::' + name] = int(m.group(1), 16)
    out = (includes, defs, refs, overloads, warnings)
    _OWN[os.path.abspath(src_path)] = (key, out)
    return out


SCOPE_OPEN = re.compile(r'^\s*(?:template\s*<.*?>\s*)?(?:namespace\s+(\w+)|(?:class|struct)\s+(?:__declspec\([^)]*\)\s+|[A-Z_]+_EXPORT\s+)?(\w+)\b[^;]*)\s*\{?\s*$')


def _scopes(lines):
    """For each line, the namespaces and classes enclosing it ('google::protobuf::MessageLite'), from the braces before
    it. One pass: a generated header has hundreds of markers in thousands of lines."""
    out, stack, pending = [], [], None
    for line in lines:
        out.append('::'.join(x for x in stack if x))
        code = line.split('//')[0]
        m = SCOPE_OPEN.match(code)
        if m:
            pending = m.group(1) or m.group(2)
        for ch in code:
            if ch == '{':
                stack.append(pending)
                pending = None
            elif ch == '}' and stack:
                stack.pop()
        if ';' in code and '{' not in code:
            pending = None
    return out


# ---------------------------------------------------------------- compiling

def flags():
    return list(CFG['toolchain']['flags'])


STD_LINE = re.compile(r'^// iblis: std:(\S+)[ \t]*$', re.M)


def unit_standard(src):
    """The language standard a unit declares with a line  // iblis: std:c++17  (default: the project flags', C++14).
    Blizzard set /std per project, so a unit takes one standard; only those in toolchain.standards are accepted."""
    m = STD_LINE.findall(open(src, encoding='utf-8', errors='replace').read())
    if not m:
        return None
    allowed = CFG['toolchain'].get('standards', [])
    if len(set(m)) > 1 or m[0] not in allowed:
        die('%s: "// iblis: std:%s" is not one of the accepted standards (%s)' % (src, '/'.join(sorted(set(m))), ', '.join(allowed) or 'none'))
    return m[0]


LANG_LINE = re.compile(r'^\s*//\s*iblis:\s*lang:(\S+)\s*$', re.M)


def unit_language(src):
    """'c' when the unit declares a line  // iblis: lang:c  : it is compiled as C (/TC), as the C libraries in the image
    were (sljit/PCRE and the like). Otherwise None (C++). Only languages in toolchain.languages are accepted."""
    m = LANG_LINE.findall(open(src, encoding='utf-8', errors='replace').read())
    if not m:
        return None
    allowed = CFG['toolchain'].get('languages', [])
    if len(set(m)) > 1 or m[0] not in allowed:
        die('%s: "// iblis: lang:%s" is not one of the accepted languages (%s)' % (src, '/'.join(sorted(set(m))), ', '.join(allowed) or 'none'))
    if unit_standard(src):
        die('%s: a C unit takes no C++ standard ("// iblis: std:...")' % src)
    return m[0]


EH_LINE = re.compile(r'^\s*//\s*iblis:\s*eh:(\S+)\s*$', re.M)


def unit_eh(src):
    """The exception-handling model a unit declares with a line  // iblis: eh:sc  (compiled with /EHsc), or None: the
    project flags enable no /EH. The image's code with __CxxFrameHandler3/4 or __GSHandlerCheck_EH/EH4 unwind data was
    built with /EH (try/catch, or locals destroyed during unwinding); such a unit declares it. Only models in
    toolchain.eh_models are accepted. The owner's ruling, 2026-12-20."""
    m = EH_LINE.findall(open(src, encoding='utf-8', errors='replace').read())
    if not m:
        return None
    allowed = CFG['toolchain'].get('eh_models', [])
    if len(set(m)) > 1 or m[0] not in allowed:
        die('%s: "// iblis: eh:%s" is not one of the accepted models (%s)' % (src, '/'.join(sorted(set(m))), ', '.join(allowed) or 'none'))
    return m[0]


FP_LINE = re.compile(r'^\s*//\s*iblis:\s*fp:(\S+)\s*$', re.M)


def unit_fp(src):
    """The floating-point model a unit declares with a line  // iblis: fp:fast  (compiled with /fp:fast), or None: the
    project flags' /fp:precise. 124 open functions compare floats for equality with no parity branch (ucomiss; je/jne,
    which /fp:precise never emits) and none of them mixes that with a precise compare, while 242 others do branch on
    parity: whole files of the image were built /fp:fast. Only models in toolchain.fp_models are accepted. Decided
    for the owner, 2026-12-21 (docs/notes/claude.md)."""
    m = FP_LINE.findall(open(src, encoding='utf-8', errors='replace').read())
    if not m:
        return None
    allowed = CFG['toolchain'].get('fp_models', [])
    if len(set(m)) > 1 or m[0] not in allowed:
        die('%s: "// iblis: fp:%s" is not one of the accepted models (%s)' % (src, '/'.join(sorted(set(m))), ', '.join(allowed) or 'none'))
    return m[0]


OPT_LINE = re.compile(r'^\s*//\s*iblis:\s*opt:(\S+)\s*$', re.M)
DEFINED_VA_LINE = re.compile(r'^\s*//\s*0x([0-9A-Fa-f]{16})\s*$', re.M)


class DirectiveRefused(Exception):
    """A unit's // iblis: directive is not accepted for it. compile_unit reports it as a failed compile, so match.py
    records that one unit as COMPILE_ERROR instead of ending the process (a verify worker keeps going)."""


def unit_opt(src):
    """The optimisation preference a unit declares with a line  // iblis: opt:s  (compiled with /Os added after the
    project flags), or None: the project flags alone. Closed to new use (owner, 2026-12-22): the directive is accepted
    only in a unit whose every defined function (its `// 0x<VA>` lines) is one of toolchain.opt_levels_units, the four
    Microsoft-library functions recorded with it before it was withdrawn and the cleanup they verify. Any other unit
    that declares it is refused."""
    text = open(src, encoding='utf-8', errors='replace').read()
    m = OPT_LINE.findall(text)
    if not m:
        return None
    allowed = CFG['toolchain'].get('opt_levels', [])
    if len(set(m)) > 1 or m[0] not in allowed:
        raise DirectiveRefused('%s: "// iblis: opt:%s" is not one of the accepted levels (%s)' % (src, '/'.join(sorted(set(m))), ', '.join(allowed) or 'none'))
    units = {int(v, 16) for v in CFG['toolchain'].get('opt_levels_units', [])}
    defined = {int(v, 16) for v in DEFINED_VA_LINE.findall(text)}
    if not defined or not defined <= units:
        raise DirectiveRefused('%s: "// iblis: opt:%s" is closed to new use (owner, 2026-12-22); it is kept only for the units already '
            'recorded with it (%s). Remove the line and match the function with the project flags.'
            % (src, m[0], ', '.join('0x%016X' % v for v in sorted(units)) or 'none'))
    return m[0]


def unit_opt_label(src):
    """unit_opt for reporting: the accepted level, or None when the unit declares none or its directive is refused
    (the compile has already failed for it then)."""
    try:
        return unit_opt(src)
    except DirectiveRefused:
        return None


TLS_LINE = re.compile(r'^\s*//\s*iblis:\s*tls:(\S+)\s*$', re.M)


def unit_tls(src):
    """'exe' when the unit declares a line  // iblis: tls:exe  (compiled with /GA, "optimize for a Windows application"), or
    None: the project flags alone. /GA tells the compiler that the code goes into the .exe, whose own thread-local block is
    number 0, so a thread-local read, and with it the guard of every function-local static, comes out as
        mov rax, gs:[58h] ; mov rcx, [rax]
    as the image has it, and not through _tls_index. tools/pgo.py makes that form out of the longer one and can't where the guard
    stands in a loop or the instructions around it moved. It isn't a project flag: 12 of 1,315 recorded functions with a guard
    are equal only without it (docs/handoff/lane14/application-switch/README.md). Only models in toolchain.tls_models are
    accepted; match.py refuses the line in a unit that reads nothing thread-local (tls_refusal)."""
    m = TLS_LINE.findall(open(src, encoding='utf-8', errors='replace').read())
    if not m:
        return None
    allowed = CFG['toolchain'].get('tls_models', [])
    if len(set(m)) > 1 or m[0] not in allowed:
        raise DirectiveRefused('%s: "// iblis: tls:%s" is not one of the accepted models (%s)' % (src, '/'.join(sorted(set(m))), ', '.join(allowed) or 'none'))
    return m[0]


def unit_tls_label(src):
    """unit_tls for reporting: None too when the directive is refused (the compile has already failed for it then)."""
    try:
        return unit_tls(src)
    except DirectiveRefused:
        return None


def tls_refusal(src, obj):
    """Why the line  // iblis: tls:exe  makes no sense in the unit `src` compiled to `obj` (an Obj), or None."""
    if not unit_tls_label(src):
        return None
    kinds, names = set(), set()
    for sec in obj.sections:
        if sec['name'].startswith('.text'):
            kinds |= {k for _, _, k in sec['relocs']}
            names |= {obj.symbols[i]['name'] for _, i, _ in sec['relocs'] if i in obj.symbols}
    if '_tls_index' in names:
        return '"// iblis: tls:exe" had no effect: the object still reads _tls_index'
    if 'SECREL' not in kinds:
        return '"// iblis: tls:exe" does nothing here: no function of the unit reads a thread-local variable or the guard of a static. Remove the line'
    return None


def system_includes():
    """The toolset's own header folders, pinned in build/config.json toolchain.system_headers: MSVC's include folder
    beside cl.exe (<MSVC>/bin/HostX64/x64/cl.exe) and the Windows SDK's ucrt, shared and um, beside the toolset (the
    cloud bootstrap's layout) or in Program Files (a Visual Studio install). [] if not found (setup.py says so)."""
    pin = CFG['toolchain'].get('system_headers')
    if not pin:
        return []
    s = settings()
    cl = s.get('cl', '')
    if re.match(r'^[A-Za-z]:[\\/]', cl):           # a Windows path (native, or wine with a drive letter)
        import ntpath as P
    else:
        P = os.path
    msvc = P.normpath(P.join(P.dirname(cl), '..', '..', '..'))
    out = []
    if P.basename(msvc) == pin['msvc']:
        out.append(P.join(msvc, 'include'))
    root = P.normpath(P.join(msvc, '..', '..', '..', '..'))
    bases = [P.join(root, 'Windows Kits', '10', 'Include'),
             'C:\\Program Files (x86)\\Windows Kits\\10\\Include', 'C:\\Program Files\\Windows Kits\\10\\Include']
    checkable = P is os.path                       # a path of this machine's own kind can be looked at
    for base in bases:
        d = P.join(base, pin['windows_sdk'])
        if not checkable or os.path.isdir(d):
            out += [P.join(d, sub) for sub in ('ucrt', 'shared', 'um')]
            break
    return out


def unit_flags(src):
    """The switches a unit's own directives add to the project flags (raises DirectiveRefused)."""
    extra = []
    std = unit_standard(src)
    if std:
        extra += ['/std:' + std]
    if unit_language(src) == 'c':
        extra += ['/TC']
    eh = unit_eh(src)
    if eh:
        extra += ['/EH' + eh]
    fp = unit_fp(src)
    if fp:
        extra += ['/fp:' + fp]
    opt = unit_opt(src)
    if opt:
        extra += ['/O' + opt]
    if unit_tls(src):
        extra += ['/GA']
    return extra


def run_cl(srcs, out, extra):
    """One run of the compiler over `srcs` (one folder) with the project flags and `extra`; `out` is /Fo's value.
    Returns (exit code, output)."""
    s = settings()
    wine = s.get('runner') == 'wine'
    # under wine, cl reads '/home/...' as a switch: pass absolute paths through wine's Z: drive
    p = (lambda x: 'Z:' + os.path.abspath(x).replace('/', '\\')) if wine else os.path.abspath
    srcdir = os.path.dirname(os.path.abspath(srcs[0]))
    fo = p(out) + (('\\' if wine else os.sep) if os.path.isdir(out) else '')
    args = flags() + list(extra) + ['/I' + p(d) for d in INCLUDE_DIRS] + ['/Fo' + fo] + [p(x) for x in srcs]
    if wine:
        env = {'HOME': os.path.expanduser('~'), 'PATH': '/usr/bin:/bin', 'WINEDEBUG': '-all',
               'WINEPREFIX': s.get('wineprefix', os.path.expanduser('~/.wine'))}
        cmd = [s.get('wine', 'wine'), s['cl']] + args
    else:
        env = dict(os.environ)
        cmd = [s['cl']] + args
    inc_dirs = [(p(d) if wine and d.startswith('/') else d) for d in system_includes()]
    inc_dirs += s.get('include', [])
    if inc_dirs:
        env['INCLUDE'] = ';'.join(inc_dirs)
    if not wine:
        r = subprocess.run(cmd, cwd=srcdir, env=env, capture_output=True, text=True, errors='replace')
        return r.returncode, (r.stdout + r.stderr).strip()
    # a file, not a pipe: the first compile starts wine's services, which inherit the pipe and keep it open for as long
    # as any other compile keeps them alive, and the reader would wait for them
    with tempfile.TemporaryFile() as f:
        r = subprocess.run(cmd, cwd=srcdir, env=env, stdout=f, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
        f.seek(0)
        return r.returncode, f.read().decode(errors='replace').strip()


def linker():
    """link.exe of the toolset cl.exe is from, or None."""
    p = os.path.join(os.path.dirname(settings()['cl']), 'link.exe')
    return p if os.path.exists(p) else None


def stub_object(obj, path):
    """Write an object that defines every symbol `obj` (an Obj) leaves undefined: a few bytes of code for a function,
    zeroed data for the rest. It carries no information about them, so code generated against it calls and loads them
    as it would the real ones in another library."""
    names = {s['name']: s['type'] == 0x20 for s in obj.symbols.values() if s['sec'] == 0 and s['name']}
    names.setdefault('__security_check_cookie', True)
    names.setdefault('__security_cookie', False)
    names.setdefault('__GSHandlerCheck', True)
    code = [n for n, f in names.items() if f and not n.startswith('__imp_')]
    data = [n for n, f in names.items() if not f or n.startswith('__imp_')]
    text, blob = b'\xc3' + b'\xcc' * 15, bytes(256)
    raw = [text * max(1, len(code)), blob * max(1, len(data))]
    flags = [0x60500020, 0xC0500040]
    at = 20 + 40 * 2
    head, body = b'', b''
    for name, r, fl in zip((b'.text', b'.data'), raw, flags):
        head += struct.pack('<8sIIIIIIHHI', name, 0, 0, len(r), at + len(body), 0, 0, 0, 0, fl)
        body += r
    syms, strings = b'', b''
    for sec, lst, step, typ in ((1, code, 16, 0x20), (2, data, 256, 0)):
        for k, n in enumerate(lst):
            syms += struct.pack('<IIIhHBB', 0, 4 + len(strings), k * step, sec, typ, 2, 0)
            strings += n.encode() + b'\0'
    with open(path, 'wb') as f:
        f.write(struct.pack('<HHIIIHH', 0x8664, 2, 0, at + len(body), len(code) + len(data), 0, 0) + head + body + syms
                + struct.pack('<I', 4 + len(strings)) + strings)


def compile_ltcg(src, out_obj, unit_obj=None):
    """Compile one candidate the way retail was built: /GL with the project flags, then the toolset's own linker with
    /LTCG, which writes the code it generates to `out_obj` (/LTCGOUT), an ordinary object. `unit_obj` is the unit's plain
    object, whose undefined symbols get stubs (undefined, the linker would call them as imports). Nothing linked is kept.
    Returns (ok, output)."""
    if not linker():
        return False, 'no link.exe beside cl.exe'
    try:
        extra = unit_flags(src)
    except DirectiveRefused as e:
        return False, 'error: %s' % e
    s = settings()
    wine = s.get('runner') == 'wine'
    p = (lambda x: 'Z:' + os.path.abspath(x).replace('/', '\\')) if wine else os.path.abspath
    with tempfile.TemporaryDirectory() as d:
        il = os.path.join(d, 'il.obj')
        code, out = run_cl([src], il, ['/GL'] + list(extra))
        if code or not os.path.exists(il):
            return False, out
        if os.path.exists(out_obj):
            os.remove(out_obj)
        plain = unit_obj or os.path.join(d, 'plain.obj')
        if not unit_obj:
            ok, out = compile_unit(src, plain)
            if not ok:
                return False, out
        stubs = os.path.join(d, 'stubs.obj')
        stub_object(Obj(plain), stubs)
        # /FORCE: anything only the linker's inlining brings up; /OPT:NOREF: the target has no caller here
        args = ['/nologo', '/LTCG', '/LTCGOUT:' + p(out_obj), '/DLL', '/NOENTRY', '/FORCE:UNRESOLVED', '/NODEFAULTLIB',
                '/OPT:NOREF', '/OPT:NOICF', '/INCREMENTAL:NO', '/MACHINE:X64', '/OUT:' + p(os.path.join(d, 'x.dll')), p(il), p(stubs)]
        env = dict(os.environ)
        cmd = [linker()] + args
        if wine:
            env = {'HOME': os.path.expanduser('~'), 'PATH': '/usr/bin:/bin', 'WINEDEBUG': '-all',
                   'WINEPREFIX': s.get('wineprefix', os.path.expanduser('~/.wine'))}
            cmd = [s.get('wine', 'wine')] + cmd
        with open(os.path.join(d, 'out.txt'), 'w+b') as f:      # a file, not a pipe: see run_cl
            subprocess.run(cmd, cwd=d, env=env, stdout=f, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
            f.seek(0)
            out = f.read().decode(errors='replace')
    return os.path.exists(out_obj), out


def compile_unit(src, out_obj, extra=()):
    """Compile one candidate with the project flags (plus /std:<x> if the unit declares one). Returns (ok, compiler output)."""
    try:
        extra = list(extra) + unit_flags(src)
    except DirectiveRefused as e:
        return False, 'error: %s' % e
    code, out = run_cl([src], out_obj, extra)
    return code == 0 and os.path.exists(out_obj), out


def compile_units(srcs):
    """Compile several candidates of one folder at once, each to <name>.obj beside it: one compiler start for all that
    take the same switches. For searches over variants of a source; match.py still judges the one that is submitted.
    Returns {src: object path, or None where it did not compile}."""
    groups = {}
    for x in srcs:
        try:
            groups.setdefault(tuple(unit_flags(x)), []).append(x)
        except DirectiveRefused:
            pass
    done = {}
    for extra, xs in groups.items():
        for x in xs:
            if os.path.exists(os.path.splitext(x)[0] + '.obj'):
                os.remove(os.path.splitext(x)[0] + '.obj')
        run_cl(xs, os.path.dirname(os.path.abspath(xs[0])), extra)
        for x in xs:
            o = os.path.splitext(x)[0] + '.obj'
            done[x] = o if os.path.exists(o) else None
    return {x: done.get(x) for x in srcs}


# ---------------------------------------------------------------- the repo lock and git

def lock_path():
    r = subprocess.run(['git', '-C', ROOT, 'rev-parse', '--git-common-dir'], capture_output=True, text=True)
    d = r.stdout.strip() or '.git'
    return os.path.join(d if os.path.isabs(d) else os.path.join(ROOT, d), 'iblis.lock')


_HELD = []


def _clear_dead_lock(p):
    """Remove the lock when the process that took it is gone (killed by a timeout, say): it would hold up every command
    for two minutes each. Only where a process can be asked for without touching it (not on Windows)."""
    if os.name != 'posix':
        return
    try:
        pid = int(open(os.path.join(p, 'owner')).read().split()[0])
        os.kill(pid, 0)
    except ProcessLookupError:
        gone = '%s.%d' % (p, os.getpid())
        try:
            os.rename(p, gone)      # one of several waiting commands gets it
        except OSError:
            return
        shutil.rmtree(gone, ignore_errors=True)
    except (OSError, ValueError, IndexError):
        pass                        # alive, another user's, or its owner is just being written


def acquire_lock(wait=120):
    p = lock_path()
    t0 = time.time()
    while True:
        try:
            os.mkdir(p)
            open(os.path.join(p, 'owner'), 'w').write('%d %s\n' % (os.getpid(), time.ctime()))
            _HELD.append(p)
            return
        except FileExistsError:
            if time.time() - t0 > wait:
                die('the repo lock %s is held (another command is running); wait and retry, '
                    'and only delete it if no tool is running' % p)
            _clear_dead_lock(p)
            time.sleep(1)


def release_lock():
    while _HELD:
        shutil.rmtree(_HELD.pop(), ignore_errors=True)


def git(*args, check=True):
    r = subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True, text=True)
    if check and r.returncode:
        die('git %s failed:\n%s' % (' '.join(args), (r.stdout + r.stderr).strip()))
    return r


GENERATED = ['docs/index.html', 'docs/grid.svg']   # rewritten whole by grid.py


def _strip_key(text):
    return re.sub(r'<!-- key:start -->.*?<!-- key:end -->', '', text, flags=re.S)


def discard_generated():
    """Drop local changes to files grid.py regenerates, so a pull never conflicts on them (apply() rewrites them).
    README.md counts only when the change is inside its generated key table; hand edits elsewhere stop the tool."""
    changed = git('diff', '--name-only', 'HEAD', check=False).stdout.split()
    drop = [f for f in GENERATED if f in changed]
    if 'README.md' in changed:
        head = git('show', 'HEAD:README.md', check=False).stdout
        if _strip_key(head) != _strip_key(open(os.path.join(ROOT, 'README.md')).read()):
            die('README.md has uncommitted edits outside the generated key table: commit or stash them first')
        drop.append('README.md')
    if drop:
        git('checkout', '-q', 'HEAD', '--', *drop)


def commit_and_push(paths, message, apply, tries=12):
    """Serialise one queue change: pull, apply(), commit the given paths, push; on a rejected push, redo from the pull.
    apply() re-reads the queue and must be idempotent (it may run more than once)."""
    acquire_lock()
    try:
        for attempt in range(tries):
            discard_generated()
            git('pull', '--rebase', '--autostash', '-q', 'origin', 'main', check=False)
            result = apply()
            git('add', '-A', '--', *paths)
            if not git('diff', '--cached', '--quiet', check=False).returncode:
                return result   # nothing to commit
            git('commit', '-q', '-m', message)
            if not git('push', '-q', 'origin', 'HEAD:main', check=False).returncode:
                return result
            # someone pushed first: replay this commit on top of theirs and push again, rather than redoing apply()
            # (a verification's apply takes the better part of an hour, and the remote moves faster than that)
            if _push_replayed():
                return result
            for _ in range(12):
                if not _replay_on_remote():
                    break
                if not git('push', '-q', 'origin', 'HEAD:main', check=False).returncode:
                    return result
            # undo the commit and everything apply() wrote, so the next pull is clean: apply() runs again on top of
            # what the other contributor pushed (left in place, our files would block the pull of theirs, e.g. when
            # two chats claim the same functions at the same moment)
            git('reset', '-q', '--soft', 'HEAD~1')
            git('restore', '--staged', '.', check=False)
            git('checkout', '-q', 'HEAD', '--', *paths, check=False)
            git('clean', '-fdq', '--', *paths, check=False)
            time.sleep(1 + attempt + random.random() * 2)
        # leave nothing behind: another command's commit would otherwise take this one's half-done changes
        # (claim files of a claim that never pushed, queue moves of a submit)
        git('checkout', '-q', 'HEAD', '--', *paths, check=False)
        git('clean', '-fdq', '--', *paths, check=False)
        die('could not push after %d tries; nothing was changed, run the command again' % tries)
    finally:
        release_lock()


def commit_files(paths, message, tries=40):
    """Commit and push files edited by hand (tools, docs, headers). commit_and_push restores its paths from HEAD
    before each retry, which is right for queue files its apply() rewrites but would drop a hand edit: this keeps
    a snapshot of each file and writes it back on every attempt."""
    snap = {}
    for p in paths:
        full = os.path.join(ROOT, p)
        if os.path.isfile(full):
            snap[full] = open(full, 'rb').read()

    def apply():
        for full, data in snap.items():
            os.makedirs(os.path.dirname(full), exist_ok=True)
            open(full, 'wb').write(data)
    return commit_and_push(paths, message, apply, tries)


def _readme_by_hand(c):
    """Whether commit c changed README.md outside its generated key table."""
    return len({_strip_key(git('show', x + ':README.md', check=False).stdout) for x in (c + '~1', c)}) != 1


def _changes(a, b):
    """{path: "mode object"} for every file that differs between commits a and b, a moved file under both names
    ("0 000..." where b has none)."""
    out = git('diff-tree', '-r', '-z', '--no-renames', a, b).stdout.split('\0')
    return {path: '%s %s' % (meta.split()[1], meta.split()[3]) for meta, path in zip(out[0::2], out[1::2])}


def _in_queue(paths):
    return {p for p in paths if p.startswith('queue/')}


def _overlay_tree(tip, c, ours, theirs):
    """The tree of tip with commit c's files (`ours`, from _changes) laid over it, or None when tip changed one of them
    since (`theirs`). The merge's rename detection reports conflicts between functions that have nothing to do with each
    other: it pairs one's deleted NOTES.md with another's new one, and git before 2.50 ignores merge.renames=false. Paths
    decide here. The generated files (grid.svg, index.html, the README's key table) keep the remote's copy when both sides
    rewrote them; a README change outside the table is a hand edit, never dropped."""
    both = set(ours) & set(theirs)
    if both - set(GENERATED + ([] if _readme_by_hand(c) else ['README.md'])):
        return None
    fd, index = tempfile.mkstemp(prefix='iblis-index-')
    os.close(fd)
    os.remove(index)        # git makes it
    env = dict(os.environ, GIT_INDEX_FILE=index)

    def run(*args, **kw):
        return subprocess.run(['git', '-C', ROOT] + list(args), env=env, text=True, capture_output=True, **kw)
    try:
        files = ''.join('%s\t%s\0' % (ours[p], p) for p in ours if p not in both)
        if run('read-tree', tip).returncode or run('update-index', '-z', '--index-info', input=files).returncode:
            return None
        return run('write-tree').stdout.strip() or None
    finally:
        if os.path.exists(index):
            os.remove(index)


def _merge_tree(tip, base, c):
    """The tree of the change from commit base to commit c on top of tip, or None on a conflict."""
    m = git('merge-tree', '--write-tree', '--merge-base=' + base, tip, c, check=False)
    return None if m.returncode else m.stdout.split()[0]


def _push_replayed(tries=40):
    """Push the unpushed commits on top of whatever the remote has now, without touching the working tree: each is
    replayed with `git merge-tree` in the object store (well under a second; a rebase of 90,000 files takes longer
    than the few seconds between two pushes when many chats work, so it kept losing the race). True once pushed, with
    the branch and working tree moved to the pushed commit. Generated files take the remote's copy. False on any other
    conflict: the caller falls back to a rebase, then to apply() on top of what the remote has.

    A queue file that the remote changed too since our commit was made is a conflict, even where git could merge the two
    (it also merges into a folder the other side moved the file to): a queue entry has one author at a time.

    All that depends on our commits alone is read before the loop: the fewer git calls between the fetch and the push,
    the less often someone else gets in between."""
    base = git('merge-base', 'origin/main', 'HEAD').stdout.strip()
    ours = []
    for c in git('rev-list', '--reverse', '--no-merges', base + '..HEAD').stdout.split():
        name, mail, date, message = git('log', '-1', '--format=%an%n%ae%n%aI%n%B', c).stdout.split('\n', 3)
        ours.append((c, dict(os.environ, GIT_AUTHOR_NAME=name, GIT_AUTHOR_EMAIL=mail, GIT_AUTHOR_DATE=date),
                     message.rstrip('\n') + '\n', _changes(c + '~1', c)))
    for k in range(tries):
        if git('fetch', '-q', 'origin', 'main', check=False).returncode:
            time.sleep(1 + random.random())
            continue
        tip = git('rev-parse', 'FETCH_HEAD').stdout.strip()
        theirs = _changes(base, tip)
        for c, env, message, changed in ours:
            tree = _merge_tree(tip, c + '~1', c) or _overlay_tree(tip, c, changed, theirs)
            if tree and tree == git('rev-parse', tip + '^{tree}').stdout.strip():
                continue        # already there
            if tree is None or _in_queue(changed) & set(theirs):
                return False    # a conflict, or a git older than 2.40
            r = subprocess.run(['git', '-C', ROOT, 'commit-tree', tree, '-p', tip, '-F', '-'], env=env, text=True,
                               input=message, capture_output=True)
            if r.returncode:
                return False
            tip = r.stdout.strip()
        if not git('push', '-q', 'origin', tip + ':main', check=False).returncode:
            if git('reset', '-q', '--keep', tip, check=False).returncode:       # an edit in progress is in the way
                git('pull', '--rebase', '--autostash', '-q', 'origin', 'main', check=False)     # drops the pushed copy
            return True
        time.sleep(random.random() * 0.5)       # waiting longer wins nothing: the others push at the same pace
    return False


def _replay_on_remote():
    """Rebase the commit just made onto origin/main. Conflicts in the generated files (grid, README key) take the
    remote's copy: the verifier regenerates them. Any other conflict aborts: the caller redoes apply()."""
    if git('fetch', '-q', 'origin', 'main', check=False).returncode:
        return False
    tip = git('rev-parse', 'FETCH_HEAD').stdout.strip()
    new = git('rev-list', '--no-merges', tip + '..HEAD').stdout.split()
    base = git('merge-base', tip, 'HEAD').stdout.strip()
    if set(_changes(base, tip)) & set().union(*(_in_queue(_changes(c + '~1', c)) for c in new)):
        return False
    by_hand = any(_readme_by_hand(c) for c in new)
    if not git('rebase', '--autostash', '-q', tip, check=False).returncode:
        return True     # (--autostash: an edit in progress elsewhere in the tree made every replay fail at once)
    for _ in range(10):
        if not os.path.isdir(os.path.join(ROOT, '.git', 'rebase-merge')) and \
                not os.path.isdir(os.path.join(ROOT, '.git', 'rebase-apply')):
            return True
        bad = git('diff', '--name-only', '--diff-filter=U', check=False).stdout.split()
        if not bad or set(bad) - set(GENERATED + ([] if by_hand else ['README.md'])):
            git('rebase', '--abort', check=False)
            return False
        git('checkout', '-q', '--ours', '--', *bad, check=False)    # during a rebase, ours is the remote
        git('add', '--', *bad, check=False)
        r = subprocess.run(['git', '-C', ROOT, '-c', 'core.editor=true', 'rebase', '--continue'],
                           capture_output=True, text=True)
        if r.returncode and 'rebase-merge' not in r.stderr and not bad:
            break
    git('rebase', '--abort', check=False)
    return False


# ---------------------------------------------------------------- the queue

def functions():
    """va -> {'va','size','state','name'} from build/functions.json."""
    out = {}
    for e in json.load(open(os.path.join(ROOT, 'build', 'functions.json')))['functions']:
        va, size, state = e[0], e[1], e[2]
        out[va] = dict(va=va, size=size, state=state, name=e[3] if len(e) > 3 and e[3] != 'leaf' else None)
    return out


RUNTIME_BASE = int(CFG['image'].get('runtime_base', '0'), 16) or None
SIZE_OF_IMAGE = int(CFG['image'].get('size_of_image', '0'), 16)


def unrebase(v):
    """An absolute pointer read from the image, in the image's own terms: the image holds its pointers at the base it
    was loaded at (build/config.json image.runtime_base), not at 0x140000000."""
    if RUNTIME_BASE and RUNTIME_BASE <= v < RUNTIME_BASE + SIZE_OF_IMAGE:
        return v - RUNTIME_BASE + BASE
    return v


_SAID = set()


def read_history(path, keep=False):
    """The attempts recorded in a history.json, oldest first: a list of dicts, [] where there is no file. The tools write a
    list; a file written by hand can hold one record alone, which is read as a list of one, so that it can't stop every
    chat's claim. Anything else in it (no JSON, entries that aren't records) is named once on stderr and left out; with
    `keep`, for a caller that writes the file anew, it is first copied to history.json.broken, so that nothing is lost."""
    if not os.path.exists(path):
        return []
    try:
        h = json.load(open(path))
    except ValueError:
        h = None
    h = [h] if isinstance(h, dict) else h
    good = [x for x in h if isinstance(x, dict)] if isinstance(h, list) else []
    if not isinstance(h, list) or len(good) != len(h):
        said = '%s is not a list of attempts: release with tools/release.py, and repair the file' % path
        if keep:
            shutil.copy(path, path + '.broken')
        if path not in _SAID:
            _SAID.add(path)
            print('warning: ' + said, file=sys.stderr)
    return good


def queue_state():
    """va -> (state, info) for every VA in the queue folders.

    claimed    queue/claimed/<VA>.json: a chat holds it now (info: the claim, plus 'history' if others tried it)
    attempted  queue/attempted/<VA>/history.json: tried and released, open again (info: dict(history=[...]))
    submitted  queue/submitted/<VA>/result.json: EQUAL on a contributor's machine, awaiting verification
    matched    queue/matched/<VA>/result.json: the verifier recompiled it and got EQUAL
    """
    st = {}
    d = os.path.join(Q, 'attempted')
    for f in (os.listdir(d) if os.path.isdir(d) else []):
        hp = os.path.join(d, f, 'history.json')
        if os.path.exists(hp):
            st[va_key(f)] = ('attempted', dict(va=va_key(f), history=read_history(hp)))
    d = os.path.join(Q, 'claimed')
    for f in (os.listdir(d) if os.path.isdir(d) else []):
        if f.endswith('.json'):
            info = json.load(open(os.path.join(d, f)))
            prev = st.get(info['va'])
            if prev:
                info['history'] = prev[1]['history']
            st[info['va']] = ('claimed', info)
    for state in ('submitted', 'matched'):
        d = os.path.join(Q, state)
        for f in (os.listdir(d) if os.path.isdir(d) else []):
            p = os.path.join(d, f)
            if not os.path.isdir(p):
                continue
            rp = os.path.join(p, 'result.json')
            info = json.load(open(rp)) if os.path.exists(rp) else {}
            k = va_key(f)
            if state == 'matched' and k in st and st[k][0] in ('claimed', 'submitted'):
                # a rework (claim.py --rework): the verified source stays matched until a better one verifies
                st[k][1]['rework'] = info
                continue
            st[k] = (state, info)
    return st


def new_chat_id():
    return '2r-' + ''.join(random.choice(string.ascii_lowercase + string.digits) for _ in range(4))


def attempts(va):
    p = os.path.join(WORK, short(va), 'attempts.json')
    return json.load(open(p)) if os.path.exists(p) else []


def regenerate_grid():
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'grid.py')], capture_output=True, text=True)
    if r.returncode:
        die('grid.py failed, nothing committed:\n' + (r.stdout + r.stderr)[-1500:])


# ---------------------------------------------------------------- D2RLoader's patches (build/loader_patches.json)

_PATCHES = None


def loader_patches():
    """Sorted list of (start va, end va, record) for every byte range D2RLoader changed."""
    global _PATCHES
    if _PATCHES is None:
        p = os.path.join(ROOT, 'build', 'loader_patches.json')
        recs = json.load(open(p))['patches'] if os.path.exists(p) else []
        _PATCHES = sorted((int(r['va'], 16), int(r['va'], 16) + r['length'], r) for r in recs)
    return _PATCHES


def patches_in(lo, hi):
    """Patch records overlapping [lo, hi)."""
    import bisect
    ps = loader_patches()
    i = bisect.bisect_left([p[0] for p in ps], lo - 32)
    out = []
    while i < len(ps) and ps[i][0] < hi:
        if ps[i][1] > lo:
            out.append(ps[i])
        i += 1
    return out


def show_notes(name):
    """Print docs/notes/<name>.md if the owner left this contributor notes."""
    p = os.path.join(ROOT, 'docs', 'notes', name + '.md')
    if os.path.exists(p):
        print('\n--- notes for %s (docs/notes/%s.md) ---' % (name, name))
        print(open(p).read().strip())
        print('---\n')
