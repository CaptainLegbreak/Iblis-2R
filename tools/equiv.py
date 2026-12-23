#!/usr/bin/env python3
"""Functions that do the same as the original but are not byte-equal: a category of their own, never counted as verified.

(Owner, 2026-12-22.) A function belongs here when its source compiles to the original's own instructions and only the
register choice or the order of independent instructions differs. It is usable for modding; it stays open in the queue for a
byte-equal match, and tools/board.py shows it on a line of its own.

  equiv.py <VA>                       check work/<VA>/candidate.cpp (or --src FILE); writes nothing
  equiv.py --file <VA> [<VA> ...]     check, then file under queue/equivalent/<VA>/ (one commit, one push)
  equiv.py --recheck                  recompile and check everything filed; --drop also removes what no longer holds
  equiv.py --best                     check the best source of every released function (a report; --file-found files them)

What is checked, on the unit's object after the reviewed dropped-argument removal (tools/ltcg.py):
  * both sides hold the same instructions: the same number of each, registers aside, with the same constants, frame offsets
    and referenced addresses (alignment padding aside). One copy or one spill more is not equivalent here;
  * both sides are run together, symbolically, from the entry over every branch. At each branch the same condition is tested on
    the same values; each call goes to the same address with the same arguments and the same memory before it; stores are the
    same, in the same order wherever two of them (or a load and a store) could overlap; at a return the result, the memory, the
    stack and the callee-saved registers agree. Loops are handled as a fixed point: what is equal at a loop's head has to stay so.
Whatever the check does not understand (jump tables, exception handling, string instructions, an argument count it cannot
read) is refused, not guessed.
"""
import argparse, collections, json, os, re, shutil, struct, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import match

FOLDER = os.path.join(Q, 'equivalent')
NORETURN = {0x1415765C8, 0x14156E750}               # exit, __report_rangecheckfailure
SAVED = ('rbx', 'rbp', 'rsi', 'rdi', 'r12', 'r13', 'r14', 'r15')
SAVED_X = tuple('xmm%d' % i for i in range(6, 16))
GPR = ('rax', 'rcx', 'rdx', 'r8', 'r9', 'r10', 'r11', 'rsp') + SAVED
XMM = tuple('xmm%d' % i for i in range(16))
ARGS = ('rcx', 'rdx', 'r8', 'r9')
M64 = (1 << 64) - 1


class Refused(Exception):
    """Not equivalent, or not something this check can decide."""


class Restart(Exception):
    pass


def _parts():
    p = {}
    for r in ('ax', 'bx', 'cx', 'dx'):
        p['r' + r], p['e' + r], p[r], p[r[0] + 'l'], p[r[0] + 'h'] = ('r' + r, 64), ('r' + r, 32), ('r' + r, 16), ('r' + r, 8), ('r' + r, -8)
    for r in ('si', 'di', 'bp', 'sp'):
        p['r' + r], p['e' + r], p[r], p[r + 'l'] = ('r' + r, 64), ('r' + r, 32), ('r' + r, 16), ('r' + r, 8)
    for i in range(8, 16):
        p['r%d' % i], p['r%dd' % i], p['r%dw' % i], p['r%db' % i] = (('r%d' % i, w) for w in (64, 32, 16, 8))
    for i in range(16):
        p['xmm%d' % i] = ('xmm%d' % i, 128)
    return p


PARTS = _parts()

# -- values: interned expressions, so that equal values have equal numbers on both sides
_NODES, _IDS = [], {}


def N(*t):
    i = _IDS.get(t)
    if i is None:
        i = _IDS[t] = len(_NODES)
        _NODES.append(t)
    return i


def const(v):
    return N('c', v & M64)


def lin(c, terms):
    """c + sum(coefficient * term), 64 bits."""
    terms = tuple(sorted((t, k & M64) for t, k in terms.items() if k & M64))
    if not terms:
        return const(c)
    if len(terms) == 1 and terms[0][1] == 1 and not c & M64:
        return terms[0][0]
    return N('lin', c & M64, terms)


def split(v):
    n = _NODES[v]
    if n[0] == 'c':
        return n[1], {}
    if n[0] == 'lin':
        return n[1], dict(n[2])
    return 0, {v: 1}


def add(a, b, k=1):
    (ca, ta), (cb, tb) = split(a), split(b)
    ta = dict(ta)
    for t, m in tb.items():
        ta[t] = ta.get(t, 0) + m * k
    return lin(ca + cb * k, ta)


FRAME = N('frame')          # rsp at the function's entry


def low(v, w):
    """The low w bits of a value."""
    n = _NODES[v]
    if w == 64 or w == 128:
        return v
    if n[0] == 'c':
        return N('c', n[1] & ((1 << w) - 1))
    if n[0] == 'zx':                        # zero-extended from n[1] bits
        if n[1] == w:
            return n[2]
        if n[1] > w:
            return low(n[2], w)
    if n[0] == 'entry':                     # what is known at a block's start, by width
        return dict(n[1])[w] if w in dict(n[1]) else N('low', w, dict(n[1])[32])
    if n[0] == 'ins' and n[1] >= w:         # the low n[1] bits replaced
        return low(n[3], w)
    if n[0] == 'low' and n[1] >= w:
        return low(n[2], w)
    return N('low', w, v)


def zext(v, w):
    n = _NODES[v]
    return v if w >= 64 or n[0] == 'c' else N('zx', w, v)


# -- the two sides
class Code:
    """One side's instructions, with every relocated or rip-relative field as the address it means."""

    def __init__(self, data, base, fields=None):
        import capstone
        from capstone import x86
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        md.detail = True
        self.md, self.base, self.end = md, base, base + len(data)
        self.at, self.order, self.addr = {}, [], {}
        for i in md.disasm(data, base):
            self.at[i.address] = i
            self.order.append(i)
        if not self.order or self.order[-1].address + self.order[-1].size != self.end:
            raise Refused('a side does not disassemble to its end (a jump table, or data in the code)')
        for i in self.order:
            for off, val in (fields or {}).items():
                if i.address <= off < i.address + i.size:
                    where = 'disp' if off - i.address == i.disp_offset and i.disp_offset else 'imm'
                    self.addr[i.address, where] = val

    def disp(self, i, o):
        """(absolute address, True) for a rip-relative operand or (displacement, False)."""
        got = self.addr.get((i.address, 'disp'))
        if o.mem.base and i.reg_name(o.mem.base) == 'rip':
            return (got if got is not None else i.address + i.size + o.mem.disp), True
        return (got if got is not None else o.mem.disp), False

    def imm(self, i, o):
        got = self.addr.get((i.address, 'imm'))
        return got if got is not None else o.imm


IGNORED = ('nop', 'int3')


def signature(code, i):
    """An instruction with its registers left out."""
    from capstone import x86
    out = [i.mnemonic]
    jump = i.mnemonic.startswith('j')
    for o in i.operands:
        if o.type == x86.X86_OP_REG:
            out.append(('r', o.size))
        elif o.type == x86.X86_OP_IMM:
            v = code.imm(i, o)
            out.append(('i', 'inside' if jump and code.base <= v < code.end else v & M64))
        else:
            d, rip = code.disp(i, o)
            out.append(('m', o.size, rip, bool(o.mem.base), bool(o.mem.index), o.mem.scale if o.mem.index else 1, d & M64))
    return tuple(out)


class Side:
    def __init__(self, run, code, name):
        self.run, self.code, self.name = run, code, name

    # state: regs {reg: value}, slots {(offset, size): value}, flags, mem (epoch, frozenset of store events)
    def start(self, st):
        self.regs, self.slots, (self.epoch, self.stores), (self.flags, self.flagger) = dict(st[0]), dict(st[1]), st[2], st[3]

    def reg(self, name):
        r, w = PARTS[name]
        return N('high', self.regs[r]) if w == -8 else low(self.regs[r], w)

    def set(self, name, v):
        r, w = PARTS[name]
        if w == 32:
            v = zext(v, 32)
        elif w in (8, 16):
            v = N('ins', w, self.regs[r], v)
        elif w == -8:
            v = N('inshigh', self.regs[r], v)
        self.regs[r] = v

    def address(self, i, o):
        d, rip = self.code.disp(i, o)
        if o.mem.segment:
            raise Refused('a segment-relative access')
        v = const(d)
        if not rip and o.mem.base:
            v = add(v, self.regs[PARTS[i.reg_name(o.mem.base)][0]])
        if o.mem.index:
            v = add(v, self.regs[PARTS[i.reg_name(o.mem.index)][0]], o.mem.scale)
        return v

    def used(self, v):
        """A value leaves the registers: a frame address in it makes that part of the frame reachable through pointers."""
        c, t = split(v)
        if FRAME in t:
            off = c if c < 1 << 63 else c - (1 << 64)
            if set(t) != {FRAME}:
                off = -(1 << 40)
            if off < self.run.taken:
                self.run.taken = off
                raise Restart()
        return v

    @staticmethod
    def frame_offset(a):
        c, t = split(a)
        if t == {FRAME: 1}:
            return c if c < 1 << 63 else c - (1 << 64)
        return None

    def overlap(self, a, n, b, m):
        """Whether n bytes at a and m bytes at b could overlap."""
        (ca, ta), (cb, tb) = split(a), split(b)
        if ta == tb:
            d = (cb - ca) & M64
            return d < n or (-d & M64) < m
        fa, fb = FRAME in ta, FRAME in tb
        if fa != fb and (not ta or not tb or self.run.taken == float('inf')):
            return False                    # the frame against a global, or a frame nothing points into
        return True

    def load(self, a, n):
        off = self.frame_offset(a)
        if off is not None:
            if (off, n) in self.slots:
                return self.slots[off, n]
            for (o, m), v in self.slots.items():
                if o < off + n and off < o + m:
                    if o == off and n < m <= 8:
                        return low(v, n * 8)
                    raise Refused('%s reads part of a stack slot' % self.name)
            if off < self.run.taken and off < 8:
                raise Refused('%s reads a stack slot nothing on this path wrote' % self.name)
        near = frozenset(s for s in self.stores if self.overlap(a, n, _NODES[s][1], _NODES[s][2]))
        for s in near:
            t = _NODES[s]
            if t[1] == a and t[2] == n and near - {s} <= t[4]:
                return t[3]
        return N('load', n, a, self.epoch, near)

    def store(self, a, n, v):
        off = self.frame_offset(a)
        if off is not None:
            save = _NODES[v][0] == 'init' and _NODES[v][1] in SAVED + SAVED_X
            if save or off < self.run.taken:
                for k in [k for k in self.slots if k[0] < off + n and off < k[0] + k[1]]:
                    del self.slots[k]
                self.slots[off, n] = v
                return
            for k in [k for k in self.slots if k[0] < off + n and off < k[0] + k[1]]:
                raise Refused('%s writes over a saved register' % self.name)
        self.used(v)
        near = frozenset(s for s in self.stores if self.overlap(a, n, _NODES[s][1], _NODES[s][2]))
        self.stores = self.stores | {N('store', a, n, v, near)}

    def memory(self):
        return N('memory', self.epoch, self.stores)

    # -- one instruction
    def value(self, i, o, n=None):
        from capstone import x86
        if o.type == x86.X86_OP_REG:
            v = self.reg(i.reg_name(o.reg))
            return low(v, n * 8) if n and n * 8 < PARTS[i.reg_name(o.reg)][1] else v
        if o.type == x86.X86_OP_IMM:
            v = self.code.imm(i, o) & M64
            return const(v) if o.size == 8 else N('c', v & ((1 << o.size * 8) - 1))
        return self.load(self.address(i, o), n or o.size)

    def put(self, i, o, v, n=None):
        from capstone import x86
        if o.type == x86.X86_OP_REG:
            self.set(i.reg_name(o.reg), v)
        else:
            self.store(self.address(i, o), n or o.size, v)

    def step(self, i):
        """Run a plain instruction."""
        from capstone import x86
        m, ops = i.mnemonic, i.operands
        R = x86.X86_OP_REG
        if m in ('call', 'jmp') or m.startswith(('l', 'j')) and m not in ('lea', 'lddqu'):
            raise Refused('%s: not modelled here' % m)
        if m in IGNORED:
            return
        if i.prefix[0] in (0xF0, 0xF2, 0xF3) and (m.startswith(('rep', 'lock')) or not i.opcode[0] == 0x0F):
            raise Refused('%s: a string or locked instruction' % m)
        if any(o.type == R and i.reg_name(o.reg) not in PARTS for o in ops):
            raise Refused('%s: a register this check does not model' % m)
        if m in ('mov', 'movabs'):
            v = self.value(i, ops[1])
            if ops[0].type == R and ops[0].size == 8 and ops[1].type == x86.X86_OP_IMM and ops[1].size != 8:
                v = const(self.code.imm(i, ops[1]))
            return self.put(i, ops[0], v)
        if m == 'lea':
            v = self.address(i, ops[1])
            return self.put(i, ops[0], v if ops[0].size == 8 else low(v, ops[0].size * 8))
        if m == 'push':
            v = self.value(i, ops[0])
            self.regs['rsp'] = add(self.regs['rsp'], const(-8))
            return self.store(self.regs['rsp'], 8, v)
        if m == 'pop':
            v = self.load(self.regs['rsp'], 8)
            self.regs['rsp'] = add(self.regs['rsp'], const(8))
            return self.put(i, ops[0], v)
        if m == 'movzx':
            return self.put(i, ops[0], zext(self.value(i, ops[1]), ops[1].size * 8) if ops[0].size > 2
                            else N('op', m, 0, ops[0].size, (self.value(i, ops[1]),)))
        if m in ('xor', 'pxor', 'xorps', 'xorpd', 'sub') and ops[0].type == ops[1].type == R and ops[0].reg == ops[1].reg:
            self.put(i, ops[0], N('c', 0))
            if m in ('xor', 'sub'):
                self.flags, self.flagger = N('flags', m, (N('c', 0),)), m
            return
        if m in ('movups', 'movaps', 'movdqa', 'movdqu', 'movapd', 'movupd'):
            return self.put(i, ops[0], self.value(i, ops[1], 16), 16)
        if m in ('movss', 'movsd', 'movd', 'movq') and len(ops) == 2:
            n = 4 if m in ('movss', 'movd') else 8
            v = self.value(i, ops[1], n)
            if ops[0].type != R:
                return self.put(i, ops[0], v, n)
            to = i.reg_name(ops[0].reg)
            if not to.startswith('xmm'):
                return self.set(to, v)
            if m in ('movss', 'movsd') and ops[1].type == R:
                self.regs[to] = N('ins', n * 8, self.regs[to], v)
            else:
                self.regs[to] = N('zx', n * 8, v)
            return
        if m in ('add', 'sub') and ops[0].size == 8 and ops[0].type == R:
            a, b = self.value(i, ops[0]), self.value(i, ops[1])
            if ops[1].type == x86.X86_OP_IMM:
                b = const(self.code.imm(i, ops[1]))
            rsp = i.reg_name(ops[0].reg) == 'rsp'
            self.put(i, ops[0], add(a, b, 1 if m == 'add' else -1))
            self.flags, self.flagger = N('flags', m, (N('rsp'),) if rsp else (a, b)), m
            return
        self.generic(i)

    def generic(self, i):
        """Any other instruction: an unknown function of what it reads, the same on both sides."""
        from capstone import x86
        import capstone
        m, ops = i.mnemonic, i.operands
        scalar = {'ss': 4, 'sd': 8}.get(m[-2:]) if any(o.type == x86.X86_OP_REG and i.reg_name(o.reg).startswith('xmm')
                                                      for o in ops) else None
        src = 4 if re.match(r'cvtt?ss2|u?comiss', m) else 8 if re.match(r'cvtt?sd2|u?comisd', m) else scalar
        rd, wr = i.regs_access()
        rd, wr = [i.reg_name(r) for r in rd], [i.reg_name(r) for r in wr]
        address = {i.reg_name(r) for o in ops if o.type == x86.X86_OP_MEM for r in (o.mem.base, o.mem.index) if r}
        read_here, written_here = set(address), {i.reg_name(o.reg) for o in ops if o.type == x86.X86_OP_REG
                                                 and o.access & capstone.CS_AC_WRITE}
        reads = []
        for k, o in enumerate(ops):
            first = k == 0 and len(ops) > 1 or len(ops) == 1
            reads_it = o.access & capstone.CS_AC_READ or m.startswith('cmov') or not first
            if m.startswith('set'):
                reads_it = False
            if reads_it:
                if o.type == x86.X86_OP_REG:
                    read_here.add(i.reg_name(o.reg))
                xmm = o.type == x86.X86_OP_REG and i.reg_name(o.reg).startswith('xmm')
                v = self.value(i, o, src if (xmm or o.type == x86.X86_OP_MEM) and src and
                               not (o.type == x86.X86_OP_MEM and m.startswith('cvtsi2')) else None)
                reads.append(v if m == 'xor' and v == self.regs['rsp'] else self.used(v))
        for r in sorted(set(rd) - read_here - (written_here if m.startswith('set') else set())):
            if r in ('rflags', 'eflags'):
                reads.append(self.flag(i))
            elif r in PARTS:
                reads.append(self.used(self.reg(r)))
            else:
                raise Refused('%s reads %s' % (m, r))
        if m in ('add', 'and', 'or', 'xor', 'imul', 'test') and len(reads) == 2 and len(ops) == 2:
            reads.sort()
        size = ops[0].size if ops else 0
        key = (m, size, tuple(reads))
        out = []
        for k, o in enumerate(ops):
            if o.access & capstone.CS_AC_WRITE:
                out.append((o, N('op', m, len(out), size, tuple(reads))))
        for r in sorted(set(wr) - written_here):
            if r in ('rflags', 'eflags'):
                continue
            if r not in PARTS or r == 'rsp':
                raise Refused('%s writes %s' % (m, r))
            out.append((r, N('op', m, 'implicit ' + r, size, tuple(reads))))
        # an explicit register that is also written implicitly (cdqe, one-operand mul of rax) is covered by one of the two
        if not out and not any(r in ('rflags', 'eflags') for r in wr):
            raise Refused('%s: nothing known about what it does' % m)
        for o, v in out:
            if isinstance(o, str):
                self.set(o, v)
            elif o.type == x86.X86_OP_REG and scalar and i.reg_name(o.reg).startswith('xmm'):
                n = 4 if m.endswith('2ss') or (scalar == 4 and '2' not in m) else 8
                r = i.reg_name(o.reg)
                self.regs[r] = N('ins', n * 8, self.regs[r], v)
            else:
                self.put(i, o, v)
        if any(r in ('rflags', 'eflags') for r in wr):
            self.flags, self.flagger = N('flags', *key), m

    def flag(self, i):
        if self.flags is None:
            raise Refused('%s: flags set before this block' % i.mnemonic)
        partial = self.flagger in ('inc', 'dec') or self.flagger[:2] in ('sh', 'sa', 'ro', 'rc') or self.flagger.startswith('bt')
        if partial and not (self.flagger.startswith('bt') and re.search(r'(b|ae)$', i.mnemonic)) and \
                re.search(r'(^|[a-z])(j|set|cmov)?(a|ae|b|be)$|adc|sbb', i.mnemonic) or self.flagger[:2] in ('sh', 'sa', 'ro', 'rc'):
            raise Refused('%s after %s: flags only partly set' % (i.mnemonic, self.flagger))
        return self.flags


class Run:
    def __init__(self, ours, theirs, count_args, returns, tail_ok):
        self.o, self.t = Side(self, ours, 'ours'), Side(self, theirs, 'the original')
        self.count_args, self.returns = count_args, returns
        self.taken = float('inf')

    def go(self):
        for _ in range(200):
            try:
                return self.fixpoint()
            except Restart:
                continue
        raise Refused('the frame\'s use does not settle')

    def fixpoint(self):
        regs = {r: N('init', r) for r in GPR + XMM}
        regs['rsp'] = FRAME
        first = (regs, {}, (N('memory at entry'), frozenset()), (None, None))
        self.classes, self.known, self.fresh = {}, {}, 0
        entry = (self.o.code.base, self.t.code.base)
        self.states = {entry: (first, first)}
        todo, steps = [entry], 0
        while todo:
            steps += 1
            if steps > 6000:
                raise Refused('too many paths')
            at = todo.pop()
            for nxt, so, st in self.block(at):
                if self.join(nxt, so, st):
                    if nxt not in todo:
                        todo.append(nxt)
        return len(self.states)

    # -- what is equal at a block's start
    def join(self, at, so, st):
        """Merge a path into the state at a pair of addresses; True when that state changed (or is new)."""
        now = {}
        for side, s in (('o', so), ('t', st)):
            for r in GPR:
                for w in (64, 32, 16, 8):
                    now[side, r, w] = low(s[0][r], w)
            for r in XMM:
                for w in (128, 64, 32):
                    now[side, r, w] = low(s[0][r], w)
            for k, v in s[1].items():
                now[side, k, 0] = v
            now[side, 'mem', 0] = N('memory', *s[2])
            if s[3][0] is not None:
                now[side, 'flags ' + s[3][1], 0] = s[3][0]
        if now['o', 'mem', 0] != now['t', 'mem', 0]:
            raise Refused('the memory differs at %#x: a store of one side is missing, different, or in another place' % at[1])
        old = self.classes.get(at)
        if old is None:
            groups, known, cls = {}, {}, {}
            for k, v in now.items():
                cls[k] = groups.setdefault(v, len(groups))
                known[cls[k]] = v if _NODES[v][0] in ('c', 'init', 'frame', 'gone') or self.o.frame_offset(v) is not None else None
            self.lost(now, cls, known)
            self.classes[at], self.known[at] = cls, known
            self.enter(at, so, st)
            return True
        groups, known, cls = {}, {}, {}
        for k in old:
            if k not in now:
                continue                    # a slot one path never wrote: nothing is known about it
            g = groups.setdefault((old[k], now[k]), len(groups))
            cls[k] = g
            was = self.known[at][old[k]]
            known[g] = was if was is not None and was == now[k] else None
        same = len(cls) == len(old) and len(groups) == len(set(old.values())) and \
            all(known[cls[k]] == self.known[at][old[k]] for k in cls)
        if same:
            return False
        self.lost(now, cls, known)
        self.classes[at], self.known[at] = cls, known
        self.enter(at, so, st)
        return True

    def lost(self, now, cls, known):
        """A frame address that is no longer known as one after a join counts as a pointer into the frame."""
        for k, g in cls.items():
            if known[g] is None and k[2] in (64, 0):
                self.o.used(now[k])

    def enter(self, at, so, st):
        cls, known = self.classes[at], self.known[at]
        self.fresh += 1
        tag = (at, self.fresh)

        def val(k):
            g = cls[k]
            return known[g] if known[g] is not None else N('at', tag, g)
        out = []
        for side, s in (('o', so), ('t', st)):
            regs = {}
            for r in GPR + XMM:
                ws = (64, 32, 16, 8) if r in GPR else (128, 64, 32)
                full = val((side, r, ws[0]))
                regs[r] = full if known[cls[side, r, ws[0]]] is not None else N('entry', tuple((w, val((side, r, w))) for w in ws))
            # the full value stands for itself where the whole register is used
            slots = {k: val((side, k, 0)) for k in s[1] if (side, k, 0) in cls}
            f = next((k for k in cls if k[0] == side and str(k[1]).startswith('flags ')), None)
            out.append((regs, slots, (N('at', tag, cls[side, 'mem', 0]), frozenset()),
                        (val(f), f[1][6:]) if f else (None, None)))
        self.states[at] = tuple(out)

    # -- one straight run on both sides, to the next branch, tail call or return
    def block(self, at):
        so, st = self.states[at]
        self.o.start(so)
        self.t.start(st)
        eo, et = self.travel(self.o, at[0]), self.travel(self.t, at[1])
        for a, b in zip(eo[1], et[1]):
            if a[0] != b[0]:
                raise Refused('call %#x: its target, an argument or the memory before it differs' % b[1])
        if len(eo[1]) != len(et[1]):
            raise Refused('one side makes a call the other does not, before %#x' % et[2])
        ko, kt = eo[0], et[0]
        if ko[0] != kt[0]:
            raise Refused('one side ends in %s, the other in %s, at %#x' % (ko[0], kt[0], et[2]))
        kind = ko[0]
        if kind == 'stop':
            self.same_memory(et[2])
            return []
        if kind in ('ret', 'tail'):
            self.same_memory(et[2])
            for s in (self.o, self.t):
                if s.regs['rsp'] != FRAME or any(s.regs[r] != N('init', r) for r in SAVED + SAVED_X):
                    raise Refused('%s does not restore a register it has to keep' % s.name)
            if kind == 'ret' and self.returns:
                r, w = self.returns
                if low(self.o.regs[r], w) != low(self.t.regs[r], w):
                    raise Refused('the result differs at the return at %#x' % et[2])
            return []
        if kind == 'jump':
            return [((ko[1], kt[1]), self.leave(self.o), self.leave(self.t))]
        if ko[1] != kt[1]:
            raise Refused('the condition differs at %#x' % et[2])
        a, b = self.leave(self.o), self.leave(self.t)
        return [((ko[2], kt[2]), a, b), ((ko[3], kt[3]), a, b)]

    def same_memory(self, where):
        if self.o.memory() != self.t.memory():
            raise Refused('the memory differs at %#x: a store of one side is missing, different, or in another place' % where)

    @staticmethod
    def leave(s):
        regs = dict(s.regs)
        return regs, dict(s.slots), (s.epoch, s.stores), (s.flags, s.flagger)

    def travel(self, s, pc):
        """((how it ends, ...), [calls], address of the last instruction)."""
        from capstone import x86
        calls, code, seen = [], s.code, set()
        while True:
            i = code.at.get(pc)
            if i is None:
                raise Refused('%s leaves its own code at %#x' % (s.name, pc))
            m = i.mnemonic
            if i.opcode[0] == 0xFF and (i.modrm >> 3) & 7 in (3, 5):
                raise Refused('a far call or jump')
            if m == 'int3':
                return ('stop',), calls, pc
            if m == 'ret':
                if i.operands:
                    raise Refused('ret with an operand')
                return ('ret',), calls, pc
            if m == 'jmp':
                o = i.operands[0]
                if o.type != x86.X86_OP_IMM:
                    raise Refused('an indirect jump (a switch\'s table, or a tail call through a pointer)')
                to = code.imm(i, o)
                if code.base <= to < code.end:
                    if to in seen:
                        return ('jump', to), calls, pc
                    seen.add(to)
                    pc = to
                    continue
                calls.append(self.call(s, i, to, True))
                return ('tail',), calls, pc
            if m.startswith('j'):
                to = code.imm(i, i.operands[0])
                if not code.base <= to < code.end:
                    raise Refused('a conditional jump out of the function')
                return ('branch', (m, s.flag(i)), to, i.address + i.size), calls, pc
            if m == 'call':
                o = i.operands[0]
                if o.type == x86.X86_OP_IMM:
                    to = code.imm(i, o)
                elif o.type == x86.X86_OP_MEM and code.disp(i, o)[1]:
                    to = N('import', code.disp(i, o)[0]) + (1 << 70)       # an import slot, or a function pointer in a global
                    if code.disp(i, o)[0] - BASE not in self.imports:
                        to = N('pointer', s.value(i, o)) + (1 << 70)
                else:
                    to = N('pointer', s.value(i, o)) + (1 << 70)
                calls.append(self.call(s, i, to, False))
                if to in NORETURN:
                    return ('stop',), calls, pc
            else:
                s.step(i)
            pc += i.size

    def call(self, s, i, to, tail):
        if to == self.chkstk:
            return ('chkstk', 0)
        widths, dropped = self.count_args(to)
        n = None if widths is None else len(widths)
        args = []
        for k, r in enumerate(ARGS):
            if n is not None and k >= n:
                break
            if k in dropped:
                continue
            if n is None and _NODES[s.regs[r]][0] == 'gone':
                args.append(N('nothing passed'))
                continue
            v = s.used(s.regs[r])
            args.append(low(v, widths[k]) if n is not None else v)
        out = s.frame_offset(s.regs['rsp'])
        if out is None:
            raise Refused('the stack pointer is not a fixed distance from the entry')
        if n is None or n > 4:
            # arguments on the stack: whatever this side put there. A count nobody knows takes every slot written so far.
            for k in range(4, n if n is not None else 12):
                at = out + (8 if tail else 0) + 8 * k
                here = [(q, v) for q, v in s.slots.items() if q[0] == at]
                if not here and n is not None:
                    raise Refused('%s: argument %d is not on the stack' % (s.name, k + 1))
                if k in dropped:
                    continue
                args += [low(s.used(v), min(q[1] * 8, widths[k])) if n is not None else (q[1], s.used(v)) for q, v in here]
        xm = tuple(low(s.regs['xmm%d' % k], 128) if _NODES[s.regs['xmm%d' % k]][0] != 'gone' else N('nothing passed')
                   for k in range(4)) if self.floats(to) else ()
        what = N('call', to, tuple(args), xm, s.memory())
        if tail:
            return what, i.address
        s.epoch, s.stores = N('after', what), frozenset()
        for r in ('rcx', 'rdx', 'r8', 'r9', 'r10', 'r11') + tuple('xmm%d' % k for k in range(1, 6)):
            s.regs[r] = N('gone', s.name)
        s.regs['rax'], s.regs['xmm0'] = N('result', what), N('result in xmm0', what)
        s.flags = None
        for k in [k for k in s.slots if out <= k[0] < out + 8 * max(4, n or 12) and k[0] < -8 and _NODES[s.slots[k]][0] != 'init']:
            if k[0] < out + 32 or (n or 0) > 4:
                del s.slots[k]
        return what, i.address


# -- a unit against the image
def parameters(decl):
    """The width in bits each parameter of a C++ declaration is passed in, or None when the declaration cannot be read."""
    m = re.search(r'\(', decl)
    if not m or '...' in decl or 'operator' in decl:
        return None
    depth, parts = 0, ['']
    for c in decl[m.start():]:
        if c in '(<[':
            depth += 1
            if depth == 1:
                continue
        elif c in ')>]':
            depth -= 1
            if depth == 0:
                break
        if c == ',' and depth == 1:
            parts.append('')
        else:
            parts[-1] += c
    parts = [re.sub(r'\s+', ' ', q.split('=')[0]).strip() for q in parts]
    if parts in ([''], ['void']):
        return []
    out = []
    for q in parts:
        if '*' in q or '&' in q:
            out.append(64)
            continue
        q = re.sub(r'^const ', '', q)
        t = next((t for t in sorted(WIDTH, key=len, reverse=True) if re.match(re.escape(t) + r'( \w+)?$', q)), None)
        out.append(WIDTH[t] if t else 64)
    return out


INT = re.compile(r'^(static |inline |constexpr |__declspec\(\w+\) |extern "C" |const )*(int|unsigned int|unsigned|long|unsigned long|float|'
                 r'double|bool|char|signed char|unsigned char|short|unsigned short|void|long long|unsigned long long|__int64)\s+(__\w+\s+)?[\w:~]+\s*\(')
WIDTH = {'int': 32, 'unsigned int': 32, 'unsigned': 32, 'long': 32, 'unsigned long': 32, 'bool': 8, 'char': 8, 'signed char': 8,
         'unsigned char': 8, 'short': 16, 'unsigned short': 16}


def compare(va, src, img):
    """Raises Refused, or returns a dict saying what differs. The source compiles and is byte-equal: status 'EQUAL'."""
    import ltcg
    va = va_key(va)
    v0 = int(va, 16)
    err = match.dry_check(src, va)
    if err:
        raise Refused('rejected: ' + err)
    if patches_in(v0, v0 + functions()[va]['size']):
        raise Refused('D2RLoader changed bytes of this function')
    text = open(src, encoding='utf-8', errors='replace').read()
    if re.search(r'_ReadWriteBarrier|\bvolatile\b', text):
        raise Refused('the source uses a barrier or volatile, which the verifier refuses')
    defs, refs = markers(src)
    target = [k for k, v in defs.items() if va_key(v) == va][0]
    if target.startswith('thunk:'):
        raise Refused('a compiler-made thunk')
    obj_path = os.path.join(os.path.dirname(os.path.abspath(src)), os.path.splitext(os.path.basename(src))[0] + '.obj')
    if os.path.exists(obj_path):
        os.remove(obj_path)
    ok, out = compile_unit(src, obj_path)
    if not ok:
        raise Refused('it does not compile')
    obj = Obj(obj_path)
    fs = [s for s in obj.functions() if undecorate_base(s['name']) == target] or \
        [s for s in obj.functions() if undecorate_base(s['name']).split('::')[-1] == target.split('::')[-1]]
    if len(fs) != 1:
        raise Refused('the target is not one function of the object')
    return compare_object(va, obj, fs[0], defs, refs, text, img)


def declarations(text):
    """{address: (declaration, is a class member)} for every declaration with a trailing marker, and every marked definition."""
    out = {}
    for m in re.finditer(r'(?m)^([ \t]*)([^\n/]*\([^\n]*?\)[^\n/]*;)[ \t]*//[ \t]*0x0*([0-9A-Fa-f]{6,16})', text):
        out[int(m.group(3), 16)] = (m.group(2).strip(), bool(m.group(1)))
    for m in re.finditer(r'(?m)^//[ \t]*0x0*([0-9A-Fa-f]{6,16})[ \t]*\n((?!//)[^\n{;]*\))', text):
        out.setdefault(int(m.group(1), 16), (m.group(2).strip(), '::' in m.group(2).split('(')[0]))
    return out


def compare_object(va, obj, fsym, defs, refs, text, img, mutate=None):
    import ltcg
    v0 = int(va, 16)
    known = {int(v, 16): k for k, v in CFG.get('known_symbols', {}).items()}
    h = img.handler(v0 - BASE)
    if h and known.get(h[0]) != '__GSHandlerCheck':
        raise Refused('exception handling: the unwind tables are not compared here')
    c = match.Comparer(img, obj, defs, refs)
    try:
        o2, recs = ltcg.strip(obj, fsym, c.marker_for, ltcg.table(False))
    except Exception:
        o2, recs = None, []
    dropped = []
    if o2 is not None:
        obj, fsym, dropped = o2, o2.symbols[fsym['idx']], recs
        c = match.Comparer(img, obj, defs, refs)
    sec = obj.sections[fsym['sec'] - 1]
    later = [s['value'] for s in obj.symbols.values() if s['sec'] == fsym['sec'] and s['type'] == 0x20
             and s['value'] > fsym['value'] and not is_funclet_label(s['name'])]
    start, end = fsym['value'], min(later) if later else len(sec['data'])
    chain = img.unwind_chain(v0 - BASE)
    size = chain[-1][1] - chain[0][0] if chain else functions()[va]['size']
    theirs = Code(img.read(v0 - BASE, size), v0)
    # every address the original refers to: what our own constants and statics can be
    from capstone import x86
    spots = set()
    for i in theirs.order:
        for o in i.operands:
            if o.type == x86.X86_OP_MEM:
                d, rip = theirs.disp(i, o)
                spots.add(d if rip else BASE + d) if rip or d > 0x1000 else None
            elif o.type == x86.X86_OP_IMM and BASE <= o.imm < BASE + SIZE_OF_IMAGE:
                spots.add(o.imm)
    fields, at_symbol = {}, {}
    data = bytearray(sec['data'][start:end])

    def symbol(idx, a, where):
        sym = obj.symbols[idx]
        if sym['name'] == '__ImageBase':
            return BASE
        if idx == fsym['idx']:
            return v0
        mark = c.marker_for(sym)
        if mark is not None:
            return mark
        if sym['name'].startswith('__imp_'):
            slots = [k for k, v in img.imports().items() if v.split('!')[1] == sym['name'][6:]]
            if len(slots) != 1:
                raise Refused('import %s has no known slot' % sym['name'][6:])
            return slots[0] + BASE
        if not obj.defined(sym):
            raise Refused('%s has no address marker' % undecorate_base(sym['name']))
        if sym['type'] == 0x20:
            raise Refused('%s is defined here without a marker' % undecorate_base(sym['name']))
        key = (idx, a if c.is_section_sym(sym) else 0)
        if key not in at_symbol:
            fit = []
            for t in sorted(spots):
                try:
                    match.Comparer(img, obj, defs, refs).data(sym, t - a, a)
                    fit.append(t - a)
                except (match.Mismatch, ValueError, struct.error):
                    pass
            if len(fit) != 1:
                raise Refused('%s could be at %d places of the original' % (undecorate_base(sym['name']), len(fit)))
            at_symbol[key] = fit[0]
        return at_symbol[key]
    for off, idx, kind in sec['relocs']:
        if not start <= off < end:
            continue
        n = REL_SIZE.get(kind, 4)
        a = int.from_bytes(data[off - start:off - start + n], 'little', signed=True)
        S = symbol(idx, a, off - start)
        if kind.startswith('REL32') or kind == 'ADDR64':
            val = S + a
        elif kind == 'ADDR32NB':
            val = S + a - BASE
        elif kind == 'SECREL' and c.tls_start is not None:
            val = S + a - c.tls_start
        else:
            raise Refused('relocation %s' % kind)
        fields[off - start] = val
    if mutate:
        mutate(data, fields)
    ours = Code(bytes(data), 0x10000, {0x10000 + k: v for k, v in fields.items()})
    mine = collections.Counter(signature(ours, i) for i in ours.order if i.mnemonic not in IGNORED)
    want = collections.Counter(signature(theirs, i) for i in theirs.order if i.mnemonic not in IGNORED)
    if mine != want:
        only, miss = sum((mine - want).values()), sum((want - mine).values())
        if os.environ.get('EQUIV_SHOW'):          # for looking at a miss; prints instruction shapes, never commit them
            print('ours', mine - want, '\noriginal', want - mine)
        raise Refused('not the same instructions: %d only in ours, %d only in the original' % (only, miss))
    decl = {}
    for h in re.findall(r'(?m)^[ \t]*#include[ \t]*"([^"]+)"', text):
        hp = os.path.join(ROOT, 'Source', 'Include', h)
        if os.path.exists(hp):
            decl.update(declarations(open(hp, encoding='utf-8', errors='replace').read()))
    decl.update(declarations(text))
    MEMFN = {c.known.get(k): [64, 64, 64] for k in ('memcpy', 'memmove', 'memcmp') if c.known.get(k)}
    MEMFN[c.known.get('memset')] = [64, 32, 64]
    MEMFN[c.known.get('__security_check_cookie')] = [64]
    MEMFN[0x1415765C8] = [32]
    gone = {int(k, 16): set(v['dropped']) for k, v in
            json.load(open(os.path.join(ROOT, 'build', 'ltcg_dropped_args.json')))['callees'].items()}

    def count_args(to):
        drop = gone.get(to, set())
        if to in MEMFN:
            return MEMFN[to], drop
        d, member = decl.get(to, (None, False))
        if d is None or '::' in d.split('(')[0]:
            return None, drop
        d = re.sub(r'^(virtual |extern "C" |\[\[\w+\]\] )+', '', d)
        if not INT.match(d) and not re.match(r'^[\w:<> ]+\*+\s*(__\w+\s+)?\w+\s*\(', d):
            return None, drop               # a struct by value may take a hidden parameter; a member function takes `this`
        got = parameters(d[7:] if d.startswith('static ') else d)
        if got is not None and member and not d.startswith('static ') and not re.search(r'\bfriend\b', d):
            got = [64] + got                # a member function takes `this`
        return got, drop

    def floats(to):
        d = decl.get(to, (None,))[0]
        return to not in MEMFN and (d is None or re.search(r'\b(float|double|__m128\w*)\b', d) is not None)
    m = re.search(r'(?m)^[ \t]*//[ \t]*0x0*%X[ \t]*\n(?:[ \t]*//[^\n]*\n)*([^\n{;]*)' % v0, text, re.I)
    head = (m.group(1) if m else '').strip()
    g = INT.match(head)
    if g and g.group(2) == 'void':
        returns = None
    elif g and g.group(2) in WIDTH:
        returns = ('rax', WIDTH[g.group(2)])
    elif g and g.group(2) in ('float', 'double'):
        returns = ('xmm0', 32 if g.group(2) == 'float' else 64)
    else:
        returns = ('rax', 64)
    run = Run(ours, theirs, count_args, returns, True)
    run.floats, run.imports, run.chkstk = floats, img.imports(), c.known.get('__chkstk')
    states = run.go()
    a = [(i.mnemonic, i.op_str) for i in ours.order if i.mnemonic not in IGNORED]
    b = [(i.mnemonic, i.op_str) for i in theirs.order if i.mnemonic not in IGNORED]
    order = [signature(ours, i) for i in ours.order if i.mnemonic not in IGNORED] != \
        [signature(theirs, i) for i in theirs.order if i.mnemonic not in IGNORED]
    return dict(va=va, target=undecorate_base(fsym['name']), bytes=size, instructions=len(b), states=states,
                differs='instruction order' if order else 'register choice',
                ltcg=[dict(callee=r['callee'], argument=r['argument']) for r in dropped])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('va', nargs='*')
    ap.add_argument('--src')
    ap.add_argument('--file', action='store_true')
    ap.add_argument('--recheck', action='store_true')
    ap.add_argument('--drop', action='store_true')
    ap.add_argument('--best', action='store_true')
    ap.add_argument('--file-found', action='store_true')
    ap.add_argument('--max-distance', type=int, default=10**9, help='--best: only where the best source is this close '
                    '(match.py\'s distance: differing bytes, or 1000 + the difference in length)')
    ap.add_argument('--part', default='0/1', help='--best: this share of the work, e.g. 1/2 (several processes)')
    ap.add_argument('--chat', default=os.environ.get('IBLIS_CHAT'))
    a = ap.parse_args()
    img = Image(settings()['image'])
    if a.recheck:
        jobs = [(va_key(f), os.path.join(FOLDER, f, 'candidate.cpp')) for f in sorted(os.listdir(FOLDER))] if os.path.isdir(FOLDER) else []
    elif a.best:
        st = queue_state()
        jobs = [(va, os.path.join(Q, 'attempted', short(va), 'best.cpp')) for va, (s, i) in sorted(st.items()) if s == 'attempted']
        near = {va: min([h['distance'] for h in i.get('history', []) if h.get('distance') is not None] or [10**9]) for va, (s, i) in st.items()}
        jobs = [j for j in jobs if os.path.exists(j[1]) and near[j[0]] <= a.max_distance]
        k, n = map(int, a.part.split('/'))
        jobs = jobs[k::n]
    else:
        jobs = [(va_key(v), a.src or os.path.join(WORK, short(v), 'candidate.cpp')) for v in a.va]
    good, bad, why = [], [], collections.Counter()
    tmp = os.path.join(WORK, 'equiv', str(os.getpid()))
    os.makedirs(tmp, exist_ok=True)
    for va, src in jobs:
        copy = os.path.join(tmp, short(va) + '.cpp')
        shutil.copyfile(src, copy)
        try:
            good.append((va, src, compare(va, copy, img)))
            print('%s EQUIVALENT, not byte-equal (%s; %d instructions, %d bytes)' % (va, good[-1][2]['differs'],
                  good[-1][2]['instructions'], good[-1][2]['bytes']), flush=True)
        except (Refused, RecursionError, ValueError, KeyError, struct.error, match.Mismatch) as e:
            bad.append(va)
            if a.best:
                why[re.sub(r'0x[0-9a-f]+|\d+', '#', str(e))[:60]] += 1
            else:
                print('%s not filed: %s' % (va, e))
        finally:
            for x in ('.cpp', '.obj'):
                if os.path.exists(os.path.join(tmp, short(va) + x)):
                    os.remove(os.path.join(tmp, short(va) + x))
    if a.recheck:
        print('%d of %d still hold' % (len(good), len(jobs)))
    if a.best:
        print('%d of %d released sources are equivalent; the rest:' % (len(good), len(jobs)))
        for k, n in why.most_common(20):
            print('  %5d  %s' % (n, k))
    if a.recheck and a.drop and bad:
        commit_and_push(['queue'], 'equivalent: %d no longer hold' % len(bad),
                        lambda: [shutil.rmtree(os.path.join(FOLDER, short(v)), ignore_errors=True) for v in bad])
    if (a.file or a.file_found) and good:
        keep = [(va, open(src, 'rb').read(), r) for va, src, r in good]

        def apply():
            st = queue_state()
            for va, text, r in keep:
                if st.get(va, ('',))[0] in ('submitted', 'matched'):
                    continue
                d = os.path.join(FOLDER, short(va))
                os.makedirs(d, exist_ok=True)
                open(os.path.join(d, 'candidate.cpp'), 'wb').write(text)
                json.dump(dict(r, status='EQUIVALENT', contributor=settings()['name'], chat=a.chat,
                               time=time.strftime('%Y-%m-%d %H:%M:%SZ', time.gmtime())),
                          open(os.path.join(d, 'result.json'), 'w'), indent=1)
        commit_and_push(['queue'], 'equivalent (not byte-equal): %d function(s)' % len(keep), apply)
        print('filed %d under queue/equivalent/; they stay open for a byte-equal match' % len(keep))
    sys.exit(0 if good and not (bad and not a.best) else 1)


if __name__ == '__main__':
    main()
