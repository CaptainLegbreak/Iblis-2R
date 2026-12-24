"""Drafts a protobuf message's ByteSize, or an out-of-line WireFormatLite::MessageSizeNoVirtual<T>, from its own code.

    python tools/pbdecode.py <VA> [--ipra | --helpers] [--nolocal] [--noreload] [--force] [--try]

pbsize.py needs the message's parser to know the fields. A size function describes them itself: this emulates it (one
function, on a made-up object, with Unicorn: pip install unicorn; nothing of the game runs) with one has-bit set at a
time and one element in one repeated field at a time, and reads from the result and the object's reads what each
field is: its offset, its wire type and the size of its tag. Fields whose value the size does not need (bool, fixed32,
double, ...) leave no offset; types that size alike (int32 and enum; uint32 and a 32-bit bit field) take one name.

A MessageSizeNoVirtual<T> is the length-prefixed size of T with T's ByteSize inlined. --ipra defines the sub-message
size functions that are called instead of declaring them: LTCG knew which registers they leave alone, and the compiler
knows that only of a function with internal linkage defined in the unit (google/protobuf/wire_format_ltcg.h does it
for the library's own). --helpers defines only the out-of-line MessageSizeNoVirtuals and declares the ByteSizes. Each
is compared at its own address.
--nolocal leaves the read of default_instance_ in each accessor, as protoc writes it, where the default draft reads it
once when the image does, and again behind a call where the image does (--noreload: not again; with --ipra the
register allocator reads it again itself when a callee takes its register).
--force forces inline the small size helpers our inliner would leave a call where the image inlined them.
The draft goes to work/<VA>/pbdecode_draft.cpp; --try copies it to candidate.cpp and compares it in scratch.
"""
import json, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone

VARINT64, EXTENSIONS_SIZE = 0x1409F1FB0, 0x140A32D00
EXTENSIONS = 0x28          # the size of an ExtensionSet, which comes before the unknown fields
OBJ, DEF, STACK, STOP = 0x10000000, 0x30000000, 0x60000000, 0x70000000
SPAN = 0x1000              # an object's size, at most; also the spacing of the pages its members point to
DEPTH = 5                  # sub-messages sized inline, one in another, at most


def member_page(depth, off):
    """Where the pointer member at off of the object at this depth points."""
    return 0x100000000 * (depth + 1) + off // 8 * SPAN


def element_array(depth):
    return 0x100000000 * (depth + 1) + 0x10000000


def element_page(depth, k=0):
    return 0x100000000 * (depth + 1) + 0x11000000 + k * SPAN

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
        for base, size in [(OBJ, SPAN), (STACK, 0x10000), (STOP, 0x1000)] + [
                (a, n) for k in range(DEPTH) for a, n in ((member_page(k, 0), SPAN // 8 * SPAN), (element_array(k), SPAN),
                                                          (element_page(k), 0x10 * SPAN))]:
            uc.mem_map(base, size)
        for i in self.ins:
            m = re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]', i.op_str)
            if m:
                t = i.address + i.size + int(m.group(2), 16) * (1 if m.group(1) == '+' else -1)
                if i.mnemonic == 'lea' and t == BASE:
                    continue             # a jump table's base: the tables sit behind the function's code
                if i.mnemonic != 'mov' or 'qword ptr' not in i.op_str:
                    raise ValueError('global operand at 0x%X' % i.address)
                self.need(t, 8)
                if t not in self.globals:
                    # a default instance of its own, whose members point to empty objects
                    base = DEF + len(self.globals) * 0x1000000
                    uc.mem_map(base, SPAN + SPAN // 8 * SPAN)
                    uc.mem_write(base, b''.join(struct.pack('<Q', base + SPAN + o // 8 * SPAN) for o in range(0, SPAN, 8)))
                    uc.mem_write(t, struct.pack('<Q', base))
                    self.globals.append(t)
        self.load(va, self.end - va + 0x100)
        self.load(VARINT64, 0x100)
        uc.hook_add(U.UC_HOOK_MEM_READ, self._read)
        uc.hook_add(U.UC_HOOK_MEM_WRITE, self._write)
        uc.hook_add(U.UC_HOOK_CODE, self._code)

    def need(self, a, n):
        for p in range(a & ~0xFFF, a + n, 0x1000):
            if p not in self.pages:
                self.uc.mem_map(p, 0x1000)
                self.pages.add(p)

    def load(self, a, n):
        self.need(a, n)
        self.uc.mem_write(a, image().read(a - BASE, n))

    def default_of(self, trace):
        """The global whose default instance's members the trace reads, if any."""
        for k, g in enumerate(self.globals):
            base = DEF + k * 0x1000000
            if any(t[0] == 'r' and base <= t[1] < base + SPAN for t in trace):
                return g
        return None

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

    def run(self):
        """(size, trace) on the memory as it is; calls that leave the function return self.ret."""
        uc, X = self.uc, self.X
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
        uc.reg_write(X.UC_X86_REG_RAX, 0 if int(i.op_str, 16) == EXTENSIONS_SIZE else self.ret)
        if i.mnemonic == 'jmp':
            raise ValueError('a tail call at 0x%X' % i.address)
        return i.address + i.size

    def _inside(self, i):
        if not i.op_str.startswith('0x'):
            return i.mnemonic == 'jmp' and re.match(r'r\w+$', i.op_str) is not None   # a jump table's
        t = int(i.op_str, 16)
        return self.va <= t < self.end or t == VARINT64

    def _stopper(self, uc, addr, size, data):
        if addr in self.calls:
            self.pending = self.calls[addr]
            uc.emu_stop()

    ret = 0


WIDTH = {2: (1, 1), 3: (1, 2), 4: (1, 3), 5: (4, 1), 6: (4, 2), 7: (4, 3), 9: (8, 1), 10: (8, 2), 11: (8, 3)}
CTYPE = {'int32': '::google::protobuf::int32', 'uint32': '::google::protobuf::uint32', 'sint32': '::google::protobuf::int32',
         'int64': '::google::protobuf::int64', 'uint64': '::google::protobuf::uint64', 'sint64': '::google::protobuf::int64',
         'string': '::google::protobuf::string*'}
SIZEFN = {'int32': 'Int32Size', 'uint32': 'UInt32Size', 'sint32': 'SInt32Size', 'uint64': 'UInt64Size',
          'sint64': 'SInt64Size', 'string': 'StringSize'}
FIXTYPE = {1: 'bool', 4: 'fixed32', 8: 'fixed64'}


def unprefix(size):
    """The length whose length-prefixed size this is."""
    for n in range(1, 6):
        v = size - n
        if v >= 0 and max(1, (v.bit_length() + 6) // 7) == n:
            return v
    raise ValueError('not a length-prefixed size: %d' % size)


def decode(va):
    m = Machine(va)
    m.uc.mem_write(OBJ, b'\0' * SPAN)
    size0, tr = m.run()
    if size0 not in (0, 1):
        raise ValueError('an empty message has size %d' % size0)
    d = decode_object(m, OBJ, 0, unprefix if size0 else (lambda size: size))
    d.update(va=va, wrapped=size0 == 1)
    return d


def decode_object(m, obj, depth, total):
    """What the size of the message at obj is made of. The memory around it is set up so that the function sizes it;
    total() takes the function's result to this message's size."""
    if depth >= DEPTH:
        raise ValueError('sub-messages sized inline %d deep' % depth)
    zero = b'\0' * SPAN
    quiet = False              # leave the call that sizes the extensions out of the trace

    def run(ret=0):
        m.ret = ret
        size, trace = m.run()
        return total(size), [t for t in trace if not (t[0] == 'c' and t[1] == EXTENSIONS_SIZE)] if quiet else trace

    # the end of the has-bits: the total is stored right behind them
    m.uc.mem_write(obj, zero)
    size0, tr = run()
    if size0:
        raise ValueError('an empty message has size %d' % size0)
    writes = [t[1] - obj for t in tr if t[0] == 'w' and obj <= t[1] < obj + SPAN]
    if not writes:
        raise ValueError('no cached size')
    cached, packed_at = writes[-1], writes[:-1]
    ext = any(t[0] == 'c' and t[1] == EXTENSIONS_SIZE and t[2] == obj + 8 for t in tr)
    bits_at = 0x10 + (EXTENSIONS if ext else 0)
    nwords = (cached - bits_at) // 4
    if not 1 <= nwords <= 16:
        raise ValueError('cached size at +0x%X' % cached)
    counts = []
    for t in tr:
        if t[0] == 'r' and t[2] == 4 and cached < t[1] - obj < SPAN and t[1] - obj not in counts:
            counts.append(t[1] - obj)
    read0 = [t[1] for t in tr if t[0] == 'r' and t[1] in m.globals]
    quiet = True

    def reset(bits=()):
        """Every member a pointer to an empty object, every repeated field empty, these has-bits set."""
        m.uc.mem_write(obj, bytes(bits_at) + b''.join(struct.pack('<Q', member_page(depth, o)) for o in range(bits_at, SPAN, 8)))
        for w in range(nwords):
            m.put(obj + bits_at + 4 * w, '<I', sum(1 << b % 32 for b in bits if b // 32 == w))
        for c in counts:
            m.put(obj + c, '<I', 0)

    def value32(a, base):
        """The size of the tag (and of a packed field's length) and the type of the 32-bit varint at address a."""
        m.put(a, '<I', 0)
        t0 = run()[0]
        m.put(a, '<I', 0xFFFFFFFF)
        t1 = run()[0]
        kind = {t0 + 9: 'int32', t0 + 4: 'uint32', t0: 'sint32'}.get(t1)
        if not kind:
            raise ValueError('32-bit value at %s: %d for 0, %d for -1' % (base, t0, t1))
        return dict(tag=t0 - 1, kind=kind)

    def pointer(a, ptr):
        """What the 8-byte value at address a is; ptr: the empty object it points to now."""
        m.uc.mem_write(ptr, zero)
        t0, tr = run()
        inside = [t for t in tr if t[0] in 'rw' and ptr <= t[1] < ptr + SPAN]
        calls = [t for t in tr if t[0] == 'c']
        if any(t[0] == 'w' for t in inside):
            tag = t0 - 1
            sub = decode_object(m, ptr, depth + 1, lambda size: unprefix(total(size) - tag))
            m.uc.mem_write(ptr, zero)
            return dict(kind='message', tag=tag, inline=sub, callee=None, prefix=True)
        if calls:
            if len(calls) != 1 or calls[0][2] != ptr or inside:
                raise ValueError('calls %s' % ' '.join('0x%X' % c[1] for c in calls))
            t1 = run(200)[0]
            return dict(kind='message', tag=t0 - 1 if t1 - t0 == 201 else t0, callee=calls[0][1], prefix=t1 - t0 == 201)
        if inside:
            if any(t[1] != ptr + 8 for t in inside):
                raise ValueError('an object read at %s' % ' '.join('+0x%X' % (t[1] - ptr) for t in inside))
            return dict(kind='string', tag=t0 - 1)
        m.put(a, '<Q', 0)
        t0 = run()[0]
        m.put(a, '<Q', 0xFFFFFFFFFFFFFFFF)
        t1 = run()[0]
        m.put(a, '<Q', ptr)
        kind = {t0 + 9: 'uint64', t0: 'sint64'}.get(t1)
        if not kind:
            raise ValueError('64-bit value: %d for 0, %d for -1' % (t0, t1))
        return dict(kind=kind, tag=t0 - 1)

    singular, hoisted, default = [], set(), None
    for b in range(32 * nwords):
        reset([b])
        size, tr = run()
        if size == 0 and not any(t[0] == 'c' for t in tr):
            continue
        f = dict(index=b, off=None)
        offs = sorted(set((t[1] - obj, t[2]) for t in tr if t[0] == 'r' and obj + cached < t[1] < obj + SPAN
                          and t[1] - obj not in counts))
        if not offs:
            if size not in WIDTH:
                raise ValueError('has-bit %d adds %d' % (b, size))
            f['kind'], f['tag'] = FIXTYPE[WIDTH[size][0]], WIDTH[size][1]
        elif len(offs) > 1:
            raise ValueError('has-bit %d reads %s' % (b, offs))
        else:
            off, w = offs[0]
            f['off'] = off
            if w == 4:
                f.update(value32(obj + off, '+0x%X' % off))
            elif w == 8:
                f.update(pointer(obj + off, member_page(depth, off)))
            else:
                raise ValueError('a %d-byte read at +0x%X' % (w, off))
            if f['kind'] == 'message':
                m.put(obj + off, '<Q', 0)
                g = m.default_of(run()[1])
                if g is None or default not in (None, g):
                    raise ValueError('no one default instance')
                default = g
                reads = sum(t[0] == 'r' and t[1] == g for t in tr)
                if reads:
                    hoisted.add(b // 8)
                f['reload'] = reads > 1   # read again behind this field's call, which LTCG took to change it
        singular.append(f)
    # where in its group the default instance is read: behind the last earlier field whose value is read before it
    place = {}
    for grp in hoisted:
        fs = [f for f in singular if f['index'] // 8 == grp]
        reset([f['index'] for f in fs])
        tr = run()[1]
        at = [i for i, t in enumerate(tr) if t[0] == 'r' and t[1] == default]
        before = set(t[1] - obj for t in tr[:at[0]] if t[0] == 'r') if at else set()
        done = [i for i, f in enumerate(fs) if f['off'] in before]
        place[grp] = fs[done[-1] + 1]['index'] if done and done[-1] + 1 < len(fs) else fs[0]['index']
    repeated, oneofs = [], []
    for c in counts:
        # a oneof's case is an int too: past its last case it sizes nothing, where an array of so many would
        reset()
        m.put(obj + c, '<I', 1000)
        m.put(obj + c - 8, '<Q', element_array(depth))
        try:
            is_case = run()[0] == 0
        except ValueError:
            is_case = False
        if is_case:
            o = dict(case=c, off=None, fields=[])
            for number in range(1, 200):
                reset()
                m.put(obj + c, '<I', number)
                size, tr = run()
                if size == 0 and not any(t[0] == 'c' for t in tr):
                    continue
                f = dict(number=number, off=None)
                offs = sorted(set((t[1] - obj, t[2]) for t in tr if t[0] == 'r' and obj + cached < t[1] < obj + SPAN
                                  and t[1] - obj not in counts))
                if not offs:
                    if size not in WIDTH:
                        raise ValueError('case %d adds %d' % (number, size))
                    f['kind'], f['tag'] = FIXTYPE[WIDTH[size][0]], WIDTH[size][1]
                elif len(offs) > 1:
                    raise ValueError('case %d reads %s' % (number, offs))
                else:
                    f['off'] = o['off'] = offs[0][0]
                    f.update(value32(obj + f['off'], 'case %d' % number) if offs[0][1] == 4
                             else pointer(obj + f['off'], member_page(depth, f['off'])))
                o['fields'].append(f)
            if o['off'] is None:
                o['off'] = c - 8
            oneofs.append(o)
            continue
        reset()
        f = dict(off=c - 8, packed=c + 8 in packed_at)
        array = element_array(depth)
        m.put(obj + c, '<I', 1)
        m.put(obj + c - 8, '<Q', array)
        for k in range(0x10):
            m.put(array + 8 * k, '<Q', element_page(depth, k))
        s1, tr = run()
        er = sorted(set((t[1] - array, t[2]) for t in tr if t[0] == 'r' and array <= t[1] < array + SPAN))
        if not er:
            if f['packed']:
                m.put(obj + c, '<I', 2)
                w = run()[0] - s1
                f['tag'] = s1 - 1 - w
            else:
                if s1 not in WIDTH:
                    raise ValueError('a repeated field adds %d' % s1)
                w, f['tag'] = WIDTH[s1]
            f['kind'] = FIXTYPE[w]
        else:
            f.update(value32(array, 'an element') if er[0][1] == 4 else pointer(array, element_page(depth)))
            if f['packed']:
                f['tag'] -= 1
        repeated.append(f)
    reset()
    return dict(nwords=nwords, cached=cached, ext=ext, bits_at=bits_at, oneofs=oneofs, singular=singular, repeated=repeated, default=default,
                top=default is not None and default in read0, hoisted=hoisted, place=place)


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


def type_of(f):
    return f['type'] if f.get('inline') else class_of(f['callee'])


def key_of(f):
    return f['type'] if f.get('inline') else f['callee']


def size_body(d, cls, calls):
    """ByteSize's body, from 'int total_size'. calls: {key_of(field): expression format for a message of that type}."""
    out = ['  int total_size = 0;', '']
    local = 'const %s* default_instance = default_instance_;' % cls
    if d['top']:
        out += ['  // read once for the function, as the image does (LTCG)', '  ' + local, '']
    last, words = -1, word_groups(d)
    for f in d['singular']:
        i = f['index']
        word = '_has_bits_[%d]' % (i // 32)
        if last < 0 or i // 8 != last // 8:
            if last >= 0:
                out.append('  }')
            out.append('  if (_has_bits_[%d / 32] & (0xffu << (%d %% 32))) {' % (i, i))
            if i // 8 in words:
                out.append('    ::google::protobuf::uint32 has_bits = %s;' % word)
        if not d['top'] and i // 8 in d['hoisted'] and d['place'][i // 8] == i:
            out += ['    // read once for the group, as the image does (LTCG)', '    ' + local]
        last = i
        out += ['    // optional %s' % (f['kind'] if f['kind'] != 'message' else '.' + type_of(f)),
                '    if (has_%s(%s)) {' % (f['name'], 'has_bits' if i // 8 in words else '')]
        if f['kind'] in FIXTYPE.values():
            w = {v: k for k, v in FIXTYPE.items()}[f['kind']]
            out.append('      total_size += %d + %d;' % (f['tag'], w))
        elif f['kind'] == 'message':
            arg = 'this->%s(%s)' % (f['name'], 'default_instance' if shares(d, f) else '')
            if rereads(d, f):
                out += ['      const int size = %s;' % (calls[key_of(f)] % arg), '      has_bits = %s;' % word,
                        '      default_instance = default_instance_;   // again, behind this call, as the image does',
                        '      total_size += %d + size;' % f['tag']]
            else:
                out += ['      total_size += %d +' % f['tag'], '        %s;' % (calls[key_of(f)] % arg)]
                if i // 8 in words:
                    out.append('      has_bits = %s;' % word)
        else:
            out += ['      total_size += %d +' % f['tag'],
                    '        %s%s(' % (WFL, SIZEFN[f['kind']]), '          this->%s());' % f['name']]
        out += ['    }', '']
    if last >= 0:
        out.append('  }')
    for f in d['repeated']:
        nm = f['name']
        if f['kind'] in ('string', 'message'):
            t = 'string' if f['kind'] == 'string' else '.' + type_of(f)
            one = (calls[key_of(f)] % ('this->%s(i)' % nm)) if f['kind'] == 'message' else \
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
    for o in d['oneofs']:
        out.append('  switch (static_cast<int>(%s_case_)) {' % o['name'])
        twice = sum(f['kind'] == 'string' for f in o['fields']) > 1
        for f in o['fields']:
            out += ['    // optional %s = %d;' % (type_of(f) if f['kind'] == 'message' else f['kind'], f['number']),
                    '    case %d: {' % f['number']]
            if f['kind'] in FIXTYPE.values():
                out.append('      total_size += %d + %d;' % (f['tag'], {v: k for k, v in FIXTYPE.items()}[f['kind']]))
            else:
                v = '%s_.%s_' % (o['name'], f['name'])
                one = calls[key_of(f)] % ('*' + v) if f['kind'] == 'message' else \
                    '%s(%s%s)' % ('StringSizeInline' if f['kind'] == 'string' and twice else WFL + SIZEFN[f['kind']],
                                   '*' if f['kind'] == 'string' else '', v)
                if f.get('inline'):
                    one = one.replace('*' + v + '.', v + '->')
                out += ['      total_size += %d +' % f['tag'], '        %s;' % one]
            out += ['      break;', '    }']
        out += ['    case 0: {', '      break;', '    }', '  }']
    if d['ext']:
        out += ['  total_size += _extensions_.ByteSize();', '']
    out += ['  if (!unknown_fields().empty()) {', '    total_size +=',
            '      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(', '        unknown_fields());', '  }',
            '  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();', '  _cached_size_ = total_size;',
            '  GOOGLE_SAFE_CONCURRENT_WRITES_END();', '  return total_size;']
    return out


def class_text(d, cls, bytesize):
    """The class, with the members its size reads; bytesize: the line declaring ByteSize."""
    acc, mem, words = [], [], word_groups(d)
    for f in d['singular']:
        nm, hot = f['name'], shares(d, f)
        if f['index'] // 8 in words:
            acc.append('    static inline bool has_%s(::google::protobuf::uint32 has_bits) { return (has_bits & 0x%08xu) != 0; }'
                       % (nm, 1 << f['index'] % 32))
        else:
            acc.append('    inline bool has_%s() const { return (_has_bits_[%d] & 0x%08xu) != 0; }'
                       % (nm, f['index'] // 32, 1 << f['index'] % 32))
        if f['kind'] == 'message':
            t = type_of(f)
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
            t = '::google::protobuf::string' if f['kind'] == 'string' else type_of(f)
            acc.append('    inline const %s& %s(int index) const { return %s_.Get(index); }' % (t, nm, nm))
            mem.append((f['off'], 0x18, '::google::protobuf::RepeatedPtrField< %s > %s_;' % (t, nm)))
        else:
            t = CTYPE.get(f['kind']) or {'bool': 'bool', 'fixed32': '::google::protobuf::uint32',
                                         'fixed64': '::google::protobuf::uint64'}[f['kind']]
            acc.append('    inline %s %s(int index) const { return %s_.Get(index); }' % (t, nm, nm))
            mem.append((f['off'], 0x10, '::google::protobuf::RepeatedField< %s > %s_;' % (t, nm)))
            if f['packed']:
                mem.append((f['off'] + 0x10, 4, 'mutable int _%s_cached_byte_size_;' % nm))
    for o in d['oneofs']:
        ms = []
        for f in o['fields']:
            if f['kind'] in FIXTYPE.values():
                continue
            t = '%s*' % type_of(f) if f['kind'] == 'message' else CTYPE[f['kind']]
            ms.append('%s %s_;' % (t, f['name']))
        mem.append((o['off'], 8, 'union { %s } %s_;' % (' '.join(ms) or 'void* pAny;', o['name'])))
        mem.append((o['case'], 4, '::google::protobuf::uint32 %s_case_;' % o['name']))
    acc.append('    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }')
    out = ['class %s : public ::google::protobuf::Message' % cls, '{', 'public:'] + acc
    if d['default']:
        out.append('    static %s* default_instance_;   // 0x%016X' % (cls, d['default']))
    out += [bytesize, 'private:'] + (['    Extensions _extensions_;'] if d['ext'] else []) + [
            '    ::google::protobuf::UnknownFieldSet _unknown_fields_;',
            '    ::google::protobuf::uint32 _has_bits_[%d];' % d['nwords'], '    mutable int _cached_size_;']
    at = d['cached'] + 4
    for off, size, text in sorted(mem):
        if off < at:
            raise ValueError('members overlap at +0x%X' % off)
        if off != (at if size == 4 else (at + 7) & ~7):
            out.append('    char aUnknown%03X[0x%X - 0x%X];' % (at, off, at))
        out.append('    %s   // 0x%02X' % (text, off))
        at = off + size
    return out + ['};', '']


def all_fields(d):
    return d['singular'] + d['repeated'] + [f for o in d['oneofs'] for f in o['fields']]


def shares(d, f):
    """Whether this message field's accessor takes the default instance from the local."""
    g = f['index'] // 8
    return d['top'] or g in d['hoisted'] and f['index'] >= d['place'][g]


def rereads(d, f):
    """Whether the default instance is read again behind this field's call."""
    return bool(f.get('reload')) and d.get('again', True) and shares(d, f)


def word_groups(d):
    """The groups that read it again: they keep the has-bits in a local, read again behind each call just before it."""
    return set(f['index'] // 8 for f in d['singular'] if f['kind'] == 'message' and rereads(d, f))


def name_fields(d, cls):
    for f in d['singular']:
        f['name'] = 'field_%x' % f['off'] if f['off'] is not None else 'bit%d' % f['index']
    for f in d['repeated']:
        f['name'] = 'field_%x' % f['off']
    for o in d['oneofs']:
        o['name'] = 'union_%x' % o['off']
        for f in o['fields']:
            f['name'] = 'case%d' % f['number']
            if f.get('inline'):
                f['type'] = '%s_%x_%d' % (cls, o['off'], f['number'])
    for f in d['singular'] + d['repeated']:
        if f.get('inline'):
            f['type'] = '%s_%x' % (cls, f['off'])


def no_local(d):
    """protoc's own form: each accessor reads default_instance_."""
    d['top'], d['hoisted'] = False, set()
    for f in all_fields(d):
        if f.get('inline'):
            no_local(f['inline'])


def draft(va, ipra=False, local=True, reload=True, force=False):
    d = decode(va)
    d['again'] = reload
    if not local:
        no_local(d)
    out, calls, done = [], {}, {}

    def declare_fields(d):
        fs = [f for f in all_fields(d) if f['kind'] == 'message']
        for f in fs:
            if key_of(f) in calls:
                continue
            if f.get('inline'):
                sub, t = f['inline'], f['type']
                name_fields(sub, t)
                declare_fields(sub)
                out.extend(class_text(sub, t, '    __forceinline int ByteSize() const;'))
                out.extend(['// sized inline: LTCG inlined this message\'s ByteSize',
                            '__forceinline int %s::ByteSize() const {' % t] + size_body(sub, t, calls) + ['}', ''])
                calls[t] = '%sLengthDelimitedSize(\n          %%s.%s::ByteSize())' % (WFL, t)
            else:
                declare(f['callee'], f['prefix'], sum(g.get('callee') == f['callee'] for g in fs))

    def declare(callee, prefix, uses):
        """Make calls[callee] usable: a declaration, or (ipra) the definition with internal linkage."""
        t = class_of(callee)
        if ipra and not (ipra == 'helpers' and prefix):
            sub = decode(callee)
            sub['again'] = reload
            name_fields(sub, t)
            declare_fields(sub)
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
        if not prefix:
            out.append(NS[0] + 'template <>\nint WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value);   // 0x%016X\n'
                       % (t, t, callee) + NS[1])
        elif force or uses > 1 or any('inline' in f for f in all_fields(d)):
            out.append(NS[0] + 'template <>\n__forceinline int WireFormatLite::MessageSizeNoVirtual<%s>(const %s& value) {\n'
                       '  return LengthDelimitedSize(value.%s::ByteSize());\n}\n' % (t, t, t) + NS[1])
        calls[callee] = WFL + 'MessageSizeNoVirtual(\n          %s)'

    cls = 'Message_%X' % va
    n = registry_name(va) or ''
    if re.match(r'\w+::ByteSize$', n):
        cls = n.split('::')[0]
    if d['ext']:
        out.extend(['// the message\'s extensions: google::protobuf::internal::ExtensionSet', 'class Extensions', '{', 'public:',
                    '    int ByteSize() const;   // 0x%016X' % EXTENSIONS_SIZE, 'private:', '    char aUnknown00[0x%X];' % EXTENSIONS, '};', ''])
    name_fields(d, cls)
    declare_fields(d)
    if any('StringSizeInline(' in l for l in out + size_body(d, cls, calls)):
        out[:0] = ['// WireFormatLite::StringSize, which our inliner would leave a call where the image has it inlined twice',
                   'static __forceinline int StringSizeInline(const ::google::protobuf::string& value) {',
                   '  return ::google::protobuf::io::CodedOutputStream::VarintSize32(value.size()) + value.size();', '}', '']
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
    text = '\n'.join(out)
    if force:
        defs = ''
        for fn, arg, body in (('StringSize', 'const ::google::protobuf::string& value', 'value.size()'), ('LengthDelimitedSize', 'int length', 'length')):
            if WFL + fn + '(' in text:
                text = text.replace(WFL + fn + '(', fn + 'Inline(')
                if 'int %sInline(' % fn not in text:
                    defs += ('// WireFormatLite::%s, which our inliner would leave a call where the image has it inlined\n'
                             'static __forceinline int %sInline(%s) {\n'
                             '  return ::google::protobuf::io::CodedOutputStream::VarintSize32(%s) + %s;\n}\n\n' % (fn, fn, arg, body, body))
        text = defs + text
    return '\n'.join(head) + '\n' + text


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 1:
        sys.exit(__doc__)
    va = int(args[0], 16)
    text = draft(va, 'helpers' if '--helpers' in sys.argv else '--ipra' in sys.argv, '--nolocal' not in sys.argv, '--noreload' not in sys.argv,
                 '--force' in sys.argv)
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
