"""Drafts a protobuf message's ByteSize, or an out-of-line WireFormatLite::MessageSizeNoVirtual<T>, from its own code.

    python tools/pbdecode.py <VA> [--ipra] [--try]

pbsize.py needs the message's parser to know the fields. A size function describes them itself: this emulates it (one
function, on a made-up object, with Unicorn: pip install unicorn; nothing of the game runs) with one has-bit set at a
time and one element in one repeated field at a time, and reads from the result and the object's reads what each
field is: its offset, its wire type and the size of its tag. Fields whose value the size does not need (bool, fixed32,
double, ...) leave no offset; types that size alike (int32 and enum; uint32 and a 32-bit bit field) take one name.

A MessageSizeNoVirtual<T> is the length-prefixed size of T with T's ByteSize inlined. --ipra defines the sub-message
size functions that are called instead of declaring them: LTCG knew which registers they leave alone, and the compiler
knows that only of a function with internal linkage defined in the unit (google/protobuf/wire_format_ltcg.h does it
for the library's own). Each is compared at its own address.
The draft goes to work/<VA>/pbdecode_draft.cpp; --try copies it to candidate.cpp and compares it in scratch.
"""
import json, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone

VARINT64, UNKNOWN_SIZE, FIELD_COUNT = 0x140A6BCC0, 0x140A6CFB0, 0x140A6C3E0
OBJ, SUB, DEF, DSUB, ELEM, ESUB, STACK, STOP = (0x10000000, 0x20000000, 0x30000000, 0x38000000, 0x50000000, 0x51000000,
                                                0x60000000, 0x70000000)
SPAN = 0x1000              # the object's size, at most

_IMG = None
_MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
_FN = None


def image():
    global _IMG, _FN
    if _IMG is None:
        _IMG = Image(settings()['image'])
        _FN = functions()
    return _IMG


def code(va):
    image()
    f = _FN.get(va_key(va))
    if not f:
        raise ValueError('0x%X is not a function' % va)
    return list(_MD.disasm(_IMG.read(va - BASE, f['size']), va))


class Machine:
    """One size function and the made-up memory it runs on."""

    def __init__(self, va):
        import unicorn as U, unicorn.x86_const as X
        self.U, self.X, self.va = U, X, va
        self.ins = code(va)
        self.end = self.ins[-1].address + self.ins[-1].size
        self.globals = []
        uc = self.uc = U.Uc(U.UC_ARCH_X86, U.UC_MODE_64)
        self.pages = set()
        for base, size in ((OBJ, SPAN), (SUB, SPAN * 0x1000 // 8), (DEF, SPAN), (DSUB, SPAN * 0x1000 // 8), (ELEM, 0x1000),
                           (ESUB, 0x10000), (STACK, 0x10000), (STOP, 0x1000)):
            uc.mem_map(base, size)
        for i in self.ins:
            m = re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]', i.op_str)
            if m:
                t = i.address + i.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1)
                if i.mnemonic != 'mov' or 'qword ptr' not in i.op_str:
                    raise ValueError('global operand at 0x%X' % i.address)
                self.need(t, 8)
                uc.mem_write(t, struct.pack('<Q', DEF))
                if t not in self.globals:
                    self.globals.append(t)
        self.load(va, self.end - va)
        self.load(VARINT64, 0x100)
        uc.hook_add(U.UC_HOOK_MEM_READ, self._read)
        uc.hook_add(U.UC_HOOK_MEM_WRITE, self._write)
        uc.hook_add(U.UC_HOOK_CODE, self._code)
        self.fill()

    def need(self, a, n):
        for p in range(a & ~0xFFF, a + n, 0x1000):
            if p not in self.pages:
                self.uc.mem_map(p, 0x1000)
                self.pages.add(p)

    def load(self, a, n):
        self.need(a, n)
        self.uc.mem_write(a, image().read(a - BASE, n))

    def fill(self):
        ptrs = b''.join(struct.pack('<Q', SUB + (o // 8) * 0x1000) for o in range(0, SPAN, 8))
        self.uc.mem_write(OBJ, ptrs)
        self.uc.mem_write(OBJ, b'\0' * 0x10)
        self.uc.mem_write(DEF, b''.join(struct.pack('<Q', DSUB + (o // 8) * 0x1000) for o in range(0, SPAN, 8)))

    def put(self, a, fmt, v):
        self.uc.mem_write(a, struct.pack(fmt, v))

    def _read(self, uc, access, addr, size, value, data):
        if not (STACK <= addr < STACK + 0x10000):
            self.trace.append(('r', addr, size))

    def _write(self, uc, access, addr, size, value, data):
        if not (STACK <= addr < STACK + 0x10000):
            self.trace.append(('w', addr, size))

    def _code(self, uc, addr, size, data):
        self.steps += 1
        if self.steps > 20000:
            uc.emu_stop()
            return
        if self.va <= addr < self.end or VARINT64 <= addr < VARINT64 + 0x100 or addr == STOP:
            if addr == VARINT64:
                self.trace.append(('v64', uc.reg_read(self.X.UC_X86_REG_RCX)))
            return
        raise RuntimeError('ran to 0x%X' % addr)

    def run(self, bits=(), ret=0):
        """(size, trace) with the given has-bits set; every other call returns ret."""
        uc, X = self.uc, self.X
        words = {}
        for b in bits:
            words[b // 32] = words.get(b // 32, 0) | 1 << (b % 32)
        for w in range(self.nwords):
            self.put(OBJ + 0x10 + 4 * w, '<I', words.get(w, 0))
        self.trace, self.steps = [], 0
        rsp = STACK + 0x8000 - 8
        self.put(rsp, '<Q', STOP)
        uc.reg_write(X.UC_X86_REG_RSP, rsp)
        uc.reg_write(X.UC_X86_REG_RCX, OBJ)
        pc = self.va
        while True:
            # stop before each call that leaves the function, and answer it here
            stop = self._next_call(pc)
            if stop is None:
                break
            pc = stop
        if self.steps > 20000:
            raise ValueError('does not end')
        return uc.reg_read(X.UC_X86_REG_EAX), self.trace[:]

    def _next_call(self, pc):
        uc, X = self.uc, self.X
        self.pending = None
        calls = {i.address: i for i in self.ins if i.mnemonic in ('call', 'jmp') and not self._inside(i)}
        self.calls = calls
        h = uc.hook_add(self.U.UC_HOOK_CODE, self._stopper)
        try:
            uc.emu_start(pc, STOP)
        except self.U.UcError as e:
            raise ValueError('emulation: %s' % e)
        finally:
            uc.hook_del(h)
        if self.pending is None:
            return None
        i = self.pending
        rcx = uc.reg_read(X.UC_X86_REG_RCX)
        if not i.op_str.startswith('0x'):
            raise ValueError('an indirect call at 0x%X' % i.address)
        self.trace.append(('c', int(i.op_str, 16), rcx))
        uc.reg_write(X.UC_X86_REG_RAX, self.ret)
        if i.mnemonic == 'jmp':
            raise ValueError('a tail call at 0x%X' % i.address)
        return i.address + i.size

    def _inside(self, i):
        if not i.op_str.startswith('0x'):
            return False
        t = int(i.op_str, 16)
        return self.va <= t < self.end or t == VARINT64

    def _stopper(self, uc, addr, size, data):
        if addr in self.calls:
            self.pending = self.calls[addr]
            uc.emu_stop()

    nwords, ret = 1, 0


WIDTH = {2: (1, 1), 3: (1, 2), 4: (1, 3), 5: (4, 1), 6: (4, 2), 7: (4, 3), 9: (8, 1), 10: (8, 2), 11: (8, 3)}
CTYPE = {'int32': '::google::protobuf::int32', 'uint32': '::google::protobuf::uint32', 'sint32': '::google::protobuf::int32',
         'int64': '::google::protobuf::int64', 'uint64': '::google::protobuf::uint64', 'sint64': '::google::protobuf::int64',
         'string': '::google::protobuf::string*'}
SIZEFN = {'int32': 'Int32Size', 'uint32': 'UInt32Size', 'sint32': 'SInt32Size', 'uint64': 'UInt64Size',
          'sint64': 'SInt64Size', 'string': 'StringSize'}
FIXTYPE = {1: 'bool', 4: 'fixed32', 8: 'fixed64'}


def decode(va):
    m = Machine(va)
    # the end of the has-bits: the total is stored right behind them
    m.uc.mem_write(OBJ, b'\0' * SPAN)
    m.nwords = 0
    size0, tr = m.run()
    if size0 not in (0, 1):
        raise ValueError('an empty message has size %d' % size0)
    wrapped = size0 == 1
    writes = [t[1] - OBJ for t in tr if t[0] == 'w' and OBJ <= t[1] < OBJ + SPAN]
    if not writes:
        raise ValueError('no cached size')
    cached = writes[-1]
    m.nwords = (cached - 0x10) // 4
    if not 1 <= m.nwords <= 16:
        raise ValueError('cached size at +0x%X' % cached)
    counts = []
    for t in tr:
        if t[0] == 'r' and t[2] == 4 and cached < t[1] - OBJ < SPAN and t[1] - OBJ not in counts:
            counts.append(t[1] - OBJ)
    top = any(t[0] == 'r' and t[1] in m.globals for t in tr)
    packed_at = writes[:-1]
    m.fill()

    def clear_counts():
        for c in counts:
            m.put(OBJ + c, '<I', 0)

    def total(size):
        if not wrapped:
            return size
        for n in range(1, 6):
            s = size - n
            if s >= 0 and max(1, (s.bit_length() + 6) // 7) == n:
                return s
        raise ValueError('not a length-prefixed size: %d' % size)

    def run(bits=(), ret=0):
        m.ret = ret
        s, t = m.run(bits)
        return total(s), t

    def value32(a, bits, base):
        """The tag's (or tag's and prefix's) size and the type of a 32-bit varint at address a."""
        m.put(a, '<I', 0)
        t0 = run(bits)[0]
        m.put(a, '<I', 0xFFFFFFFF)
        t1 = run(bits)[0]
        kind = {t0 + 9: 'int32', t0 + 4: 'uint32', t0: 'sint32'}.get(t1)
        if not kind:
            raise ValueError('32-bit value at %s: %d for 0, %d for -1' % (base, t0, t1))
        return t0 - 1, kind

    def pointer(a, ptr, tr, bits):
        """What the 8-byte value at address a (ptr) is, from a run that read it: (kind, tag size, callee)."""
        sub = [t for t in tr if t[0] == 'r' and ptr <= t[1] < ptr + 0x1000]
        calls = [t for t in tr if t[0] == 'c']
        if calls:
            if len(calls) != 1 or calls[0][2] != ptr or sub:
                raise ValueError('calls %s' % ' '.join('0x%X' % c[1] for c in calls))
            t0, t1 = run(bits, 0)[0], run(bits, 200)[0]
            return ('message', t0 - 1 if t1 - t0 == 201 else t0, calls[0][1], t1 - t0 == 201)
        if sub:
            if any(t[1] != ptr + 8 for t in sub):
                raise ValueError('a sub-message is sized inline')
            return ('string', run(bits)[0] - 1, None, False)
        m.put(a, '<Q', 0)
        t0 = run(bits)[0]
        m.put(a, '<Q', 0xFFFFFFFFFFFFFFFF)
        t1 = run(bits)[0]
        m.put(a, '<Q', ptr)
        kind = {t0 + 9: 'uint64', t0: 'sint64'}.get(t1)
        if not kind:
            raise ValueError('64-bit value: %d for 0, %d for -1' % (t0, t1))
        return (kind, t0 - 1, None, False)

    singular, hoisted = [], set()
    for b in range(32 * m.nwords):
        m.fill(); clear_counts()
        s, tr = run([b])
        if s == 0 and not any(t[0] == 'c' for t in tr):
            continue
        reads = [t for t in tr if t[0] == 'r' and OBJ + cached < t[1] < OBJ + SPAN and t[1] - OBJ not in counts]
        if any(t[0] == 'r' and t[1] in m.globals for t in tr):
            hoisted.add(b // 8)
        f = dict(index=b)
        offs = sorted(set((t[1] - OBJ, t[2]) for t in reads))
        if not offs:
            if s not in WIDTH:
                raise ValueError('has-bit %d adds %d' % (b, s))
            f['kind'], f['tag'], f['off'] = FIXTYPE[WIDTH[s][0]], WIDTH[s][1], None
        elif len(offs) > 1:
            raise ValueError('has-bit %d reads %s' % (b, offs))
        else:
            off, w = offs[0]
            f['off'] = off
            if w == 4:
                f['tag'], f['kind'] = value32(OBJ + off, [b], '+0x%X' % off)
            elif w == 8:
                f['kind'], f['tag'], f['callee'], f['prefix'] = pointer(OBJ + off, SUB + off // 8 * 0x1000, tr, [b])
            else:
                raise ValueError('a %d-byte read at +0x%X' % (w, off))
        singular.append(f)
    repeated = []
    for c in counts:
        m.fill(); clear_counts()
        f = dict(off=c - 8, packed=False)
        m.put(OBJ + c, '<I', 1)
        m.put(OBJ + c - 8, '<Q', ELEM)
        for k in range(0x10):
            m.put(ELEM + 8 * k, '<Q', ESUB + 0x1000 * k)
        s1, tr = run()
        wr = [t[1] - OBJ for t in tr if t[0] == 'w' and OBJ <= t[1] < OBJ + SPAN and t[1] - OBJ != cached]
        er = sorted(set((t[1] - ELEM, t[2]) for t in tr if t[0] == 'r' and ELEM <= t[1] < ELEM + 0x1000))
        after = c + 8
        f['packed'] = after in packed_at
        if not er:
            m.put(OBJ + c, '<I', 2)
            s2 = run()[0]
            if f['packed']:
                w = s2 - s1
                f['tag'] = s1 - 1 - w
            else:
                if s1 not in WIDTH:
                    raise ValueError('a repeated field adds %d' % s1)
                w, f['tag'] = WIDTH[s1]
            f['kind'] = FIXTYPE[w]
        elif er[0][1] == 4:
            f['tag'], f['kind'] = value32(ELEM, (), 'an element')
            if f['packed']:
                f['tag'] -= 1
        else:
            f['kind'], f['tag'], f['callee'], f['prefix'] = pointer(ELEM, ESUB, tr, ())
            if f['packed']:
                f['tag'] -= 1
        repeated.append(f)
    if len(m.globals) > 1:
        raise ValueError('%d globals' % len(m.globals))
    return dict(va=va, wrapped=wrapped, nwords=m.nwords, cached=cached, singular=singular, repeated=repeated,
                default=m.globals[0] if m.globals else None, top=top, hoisted=hoisted)


# ---------------------------------------------------------------- the source

_REG = None


def registry_name(va):
    global _REG
    if _REG is None:
        _REG = json.load(open(os.path.join(ROOT, 'build', 'registry.json')))['functions']
    return (_REG.get(va_key(va)) or {}).get('name')


WFL = '::google::protobuf::internal::WireFormatLite::'
NS = ('namespace google {\nnamespace protobuf {\nnamespace internal {\n',
      '}  // namespace internal\n}  // namespace protobuf\n}  // namespace google\n')


def class_of(callee):
    """The class whose ByteSize is at callee: the tree's name for it, or one from the address."""
    n = registry_name(callee) or ''
    m = re.match(r'(\w+)::ByteSize$', n)
    return m.group(1) if m else 'Message_%X' % callee


def size_body(d, cls, calls):
    """ByteSize's body, from 'int total_size'. calls: {callee: expression format for a message of that type}."""
    out = ['  int total_size = 0;', '']
    local = 'const %s* default_instance = default_instance_;' % cls
    if d['top']:
        out += ['  // read once for the function, as the image does (LTCG)', '  ' + local, '']
    last = -1
    for f in d['singular']:
        i = f['index']
        if last < 0 or i // 8 != last // 8:
            if last >= 0:
                out.append('  }')
            out.append('  if (_has_bits_[%d / 32] & (0xffu << (%d %% 32))) {' % (i, i))
            if not d['top'] and i // 8 in d['hoisted']:
                out += ['    // read once for the group, as the image does (LTCG)', '    ' + local]
        last = i
        out += ['    // optional %s' % (f['kind'] if f['kind'] != 'message' else '.' + class_of(f['callee'])),
                '    if (has_%s()) {' % f['name']]
        if f['kind'] in FIXTYPE.values():
            w = {v: k for k, v in FIXTYPE.items()}[f['kind']]
            out.append('      total_size += %d + %d;' % (f['tag'], w))
        elif f['kind'] == 'message':
            arg = 'this->%s(%s)' % (f['name'], 'default_instance' if d['top'] or i // 8 in d['hoisted'] else '')
            out += ['      total_size += %d +' % f['tag'], '        %s;' % (calls[f['callee']] % arg)]
        else:
            out += ['      total_size += %d +' % f['tag'],
                    '        %s%s(' % (WFL, SIZEFN[f['kind']]), '          this->%s());' % f['name']]
        out += ['    }', '']
    if last >= 0:
        out.append('  }')
    for f in d['repeated']:
        nm = f['name']
        if f['kind'] in ('string', 'message'):
            t = 'string' if f['kind'] == 'string' else '.' + class_of(f['callee'])
            one = (calls[f['callee']] % ('this->%s(i)' % nm)) if f['kind'] == 'message' else \
                '%sStringSize(\n      this->%s(i))' % (WFL, nm)
            out += ['  // repeated %s' % t, '  total_size += %d * this->%s_size();' % (f['tag'], nm),
                    '  for (int i = 0; i < this->%s_size(); i++) {' % nm, '    total_size += %s;' % one, '  }', '']
            continue
        out += ['  // repeated %s%s' % (f['kind'], ' [packed = true]' if f['packed'] else ''), '  {',
                '    int data_size = 0;']
        if f['kind'] in FIXTYPE.values():
            out.append('    data_size = %d * this->%s_size();' % ({v: k for k, v in FIXTYPE.items()}[f['kind']], nm))
        else:
            out += ['    for (int i = 0; i < this->%s_size(); i++) {' % nm, '      data_size += %s%s(' % (WFL, SIZEFN[f['kind']]),
                    '        this->%s(i));' % nm, '    }']
        if f['packed']:
            out += ['    if (data_size > 0) {', '      total_size += %d +' % f['tag'],
                    '        %sInt32Size(data_size);' % WFL, '    }',
                    '    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();', '    _%s_cached_byte_size_ = data_size;' % nm,
                    '    GOOGLE_SAFE_CONCURRENT_WRITES_END();', '    total_size += data_size;']
        else:
            out.append('    total_size += %d * this->%s_size() + data_size;' % (f['tag'], nm))
        out += ['  }', '']
    out += ['  if (!unknown_fields().empty()) {', '    total_size +=',
            '      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(', '        unknown_fields());', '  }',
            '  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();', '  _cached_size_ = total_size;',
            '  GOOGLE_SAFE_CONCURRENT_WRITES_END();', '  return total_size;']
    return out


def class_text(d, cls, bytesize):
    """The class, with the members its size reads; bytesize: the line declaring ByteSize."""
    acc, mem = [], []
    for f in d['singular']:
        nm, hot = f['name'], d['top'] or f['index'] // 8 in d['hoisted']
        acc.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }'
                   % (nm, f['index'] // 32, 1 << f['index'] % 32))
        if f['kind'] == 'message':
            t = class_of(f['callee'])
            acc += ['    inline const %s& %s(%s) const {' % (t, nm, 'const %s* default_instance' % cls if hot else ''),
                    '      return %s_ != NULL ? *%s_ : *%s->%s_;' % (nm, nm, 'default_instance' if hot else 'default_instance_', nm),
                    '    }']
            mem.append((f['off'], 8, '%s* %s_;' % (t, nm)))
        elif f['kind'] == 'string':
            acc.append('    inline const ::google::protobuf::string& %s() const { return *%s_; }' % (nm, nm))
            mem.append((f['off'], 8, '::google::protobuf::string* %s_;' % nm))
        elif f['kind'] in CTYPE:
            acc.append('    inline %s %s() const { return %s_; }' % (CTYPE[f['kind']], nm, nm))
            mem.append((f['off'], 8 if '64' in f['kind'] else 4, '%s %s_;' % (CTYPE[f['kind']], nm)))
    for f in d['repeated']:
        nm = f['name']
        acc.append('    inline int %s_size() const { return %s_.size(); }' % (nm, nm))
        if f['kind'] in ('string', 'message'):
            t = '::google::protobuf::string' if f['kind'] == 'string' else class_of(f['callee'])
            acc.append('    inline const %s& %s(int index) const { return %s_.Get(index); }' % (t, nm, nm))
            mem.append((f['off'], 0x18, '::google::protobuf::RepeatedPtrField< %s > %s_;' % (t, nm)))
        else:
            t = CTYPE.get(f['kind']) or {'bool': 'bool', 'fixed32': '::google::protobuf::uint32',
                                         'fixed64': '::google::protobuf::uint64'}[f['kind']]
            acc.append('    inline %s %s(int index) const { return %s_.Get(index); }' % (t, nm, nm))
            mem.append((f['off'], 0x10, '::google::protobuf::RepeatedField< %s > %s_;' % (t, nm)))
            if f['packed']:
                mem.append((f['off'] + 0x10, 4, 'mutable int _%s_cached_byte_size_;' % nm))
    acc.append('    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }')
    out = ['class %s : public ::google::protobuf::Message' % cls, '{', 'public:'] + acc
    if d['default']:
        out.append('    static %s* default_instance_;   // 0x%016X' % (cls, d['default']))
    out += [bytesize, 'private:', '    ::google::protobuf::UnknownFieldSet _unknown_fields_;',
            '    ::google::protobuf::uint32 _has_bits_[%d];' % d['nwords'], '    mutable int _cached_size_;']
    at = d['cached'] + 4
    for off, size, text in sorted(mem):
        if off < at:
            raise ValueError('members overlap at +0x%X' % off)
        if off - at >= 8 or (off - at and off % 8 and size == 4) or (off - at and at % 8 == 0):
            out.append('    char aUnknown%03X[0x%X - 0x%X];' % (at, off, at))
        out.append('    %s   // 0x%02X' % (text, off))
        at = off + size
    return out + ['};', '']


def name_fields(d):
    for f in d['singular']:
        f['name'] = 'field_%x' % f['off'] if f['off'] is not None else 'bit%d' % f['index']
    for f in d['repeated']:
        f['name'] = 'field_%x' % f['off']


def draft(va, ipra=False):
    d = decode(va)
    out, calls, done = [], {}, {}

    def declare(callee, prefix):
        """Make calls[callee] usable: a declaration, or (ipra) the definition with internal linkage."""
        if callee in calls:
            return
        t = class_of(callee)
        if ipra:
            sub = decode(callee)
            name_fields(sub)
            for f in sub['singular'] + sub['repeated']:
                if f.get('callee'):
                    declare(f['callee'], f['prefix'])
            fn = '%s_%X' % ('ByteSize' if prefix else 'MessageSize', callee)
            out.extend(class_text(sub, t, '    __forceinline int ByteSize() const;'))
            out.extend(['__forceinline int %s::ByteSize() const {' % t] + size_body(sub, t, calls) + ['}', ''])
            body = 'value.%s::ByteSize()' % t
            out.extend(['namespace {', '',
                        '// %s, out of line in the image; defined here so its registers are known, as LTCG knew them.'
                        % ('%s::ByteSize' % t if prefix else 'WireFormatLite::MessageSizeNoVirtual<%s>' % t),
                        '// 0x%016X' % callee, '__declspec(noinline) int %s(const %s& value)' % (fn, t), '{',
                        '    return %s;' % (body if prefix else '%sLengthDelimitedSize(%s)' % (WFL, body)), '}', '',
                        '}  // namespace', ''])
            calls[callee] = ('%sLengthDelimitedSize(%s(%%s))' % (WFL, fn)) if prefix else fn + '(%s)'
            return
        out.extend(['class %s : public ::google::protobuf::Message' % t, '{', 'public:'])
        if prefix:
            out.append('    int ByteSize() const;   // 0x%016X' % callee)
            n = registry_name(callee)
            if n and not n.endswith('::ByteSize'):
                out.append('    // iblis: differs this is the message\'s ByteSize (slot 8 of its vtable), sized here by a direct call')
        out.extend(['};', ''])
        uses = [f for f in d['singular'] + d['repeated'] if f.get('callee') == callee]
        if not prefix:
            out.append(NS[0] + 'template <>\nint WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value);   // 0x%016X\n'
                       % (t, t, callee) + NS[1])
        elif len(uses) > 1:
            out.append(NS[0] + 'template <>\n__forceinline int WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value) {\n'
                       '  return LengthDelimitedSize(value.%s::ByteSize());\n}\n' % (t, t, t) + NS[1])
        calls[callee] = WFL + 'MessageSizeNoVirtual(\n          %s)'

    name_fields(d)
    for f in d['singular'] + d['repeated']:
        if f.get('callee'):
            declare(f['callee'], f['prefix'])
    cls = 'Message_%X' % va
    n = registry_name(va) or ''
    if re.match(r'\w+::ByteSize$', n):
        cls = n.split('::')[0]
    head = ['// %s' % ('WireFormatLite::MessageSizeNoVirtual for a protobuf 2.6 generated message, out of line, with its ByteSize inlined'
                       if d['wrapped'] else 'A protobuf 2.6 generated message\'s ByteSize'),
            '// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).']
    head += ['#include "google/protobuf/%s"' % h for h in (
        'io/coded_stream.h', 'message.h', 'unknown_field_set.h', 'wire_format_lite.h', 'repeated_field.h',
        'wire_format_lite_inl.h', 'io/coded_stream_ltcg.h', 'wire_format.h', 'wire_format_ltcg.h')] + ['']
    body = size_body(d, cls, calls)
    if d['wrapped']:
        out += class_text(d, cls, '    __forceinline int ByteSize() const;')
        out += ['__forceinline int %s::ByteSize() const {' % cls] + body + ['}', '']
        out += [NS[0], 'template <>', '// 0x%016X' % va,
                'int WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value)' % (cls, cls), '{',
                '  return LengthDelimitedSize(value.%s::ByteSize());' % cls, '}', '', NS[1]]
    else:
        out += class_text(d, cls, '    int ByteSize() const;')
        out += ['// 0x%016X' % va, 'int %s::ByteSize() const {' % cls] + body + ['}', '']
    return '\n'.join(head + out)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 1:
        sys.exit(__doc__)
    va = int(args[0], 16)
    text = draft(va, '--ipra' in sys.argv)
    w = os.path.join(ROOT, 'work', '%X' % va)
    os.makedirs(w, exist_ok=True)
    open(os.path.join(w, 'pbdecode_draft.cpp'), 'w').write(text)
    print('wrote work/%X/pbdecode_draft.cpp' % va)
    if '--try' in sys.argv:
        open(os.path.join(w, 'candidate.cpp'), 'w').write(text)
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'match.py'), va_key(va), '--scratch'],
                           capture_output=True, text=True)
        print('\n'.join(l for l in r.stdout.splitlines() if 'bodies not compared' not in l)[:1500])


if __name__ == '__main__':
    main()
