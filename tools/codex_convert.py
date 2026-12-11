#!/usr/bin/env python3
"""Turn Iblis-Codex's 1.14d body of a paired function into a D2R candidate, and try it.

  codex_convert.py <VA>                 write work/<VA>/codex_draft.cpp and try it (scratch, not logged)
  codex_convert.py --all                try every paired function nobody holds, drafts in /tmp/codex_auto/<VA>/

It only writes drafts. Claiming, matching and submitting stay with a person, through the normal loop.

The conversion is mechanical:
  - calling conventions go (x64 has one);
  - each Codex assert `X_ASSERT(expr, line)` becomes `#line <D2R line> "<D2R file>"` + `D2_ASSERT(expr)`, in order,
    using the sites the D2R function actually has;
  - each callee is declared with Codex's prototype and the D2R address: from build/codex_pairs.json where the callee
    is paired, else by the order of calls when the two sides have the same number of distinct callees;
  - the structs, enums and typedefs the function names are copied from Codex's headers and made x64 the way D2R
    made them: pointers widen naturally, `#pragma pack` goes, and the memory-pool pointer D2R removed is dropped.
    That layout is a prediction; an EQUAL match proves every offset the function uses.
A draft that is not EQUAL is still the best starting point: brief.py points at it.
"""
import argparse, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import capstone

CODEX = os.path.expanduser(os.environ.get('IBLIS_CODEX', '~/refs/Iblis-Codex'))
LAMBDA = bytes.fromhex('4889542410 4c89442418 4c894c2420')
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'case', 'do', 'else', 'D2_ASSERT', 'defined',
            'static_cast', 'reinterpret_cast', 'const_cast', 'int', 'unsigned', 'char', 'short', 'long', 'void',
            'float', 'double', 'bool', 'new', 'delete', '__int64'}
LAYOUT = os.path.join(ROOT, 'build', 'struct_layout.json')
CRT_DECL = {
    'memset': 'extern "C" void* memset(void* pDst, int nValue, unsigned __int64 nSize);',
    'memcpy': 'extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned __int64 nSize);',
    'memcmp': 'extern "C" int memcmp(const void* p1, const void* p2, unsigned __int64 nSize);',
    'memmove': 'extern "C" void* memmove(void* pDst, const void* pSrc, unsigned __int64 nSize);',
    'strlen': 'extern "C" unsigned __int64 strlen(const char* sz);',
    'strcpy': 'extern "C" char* strcpy(char* pDst, const char* pSrc);',
    'strcmp': 'extern "C" int strcmp(const char* s1, const char* s2);',
    'strncpy': 'extern "C" char* strncpy(char* pDst, const char* pSrc, unsigned __int64 n);',
    'strncmp': 'extern "C" int strncmp(const char* s1, const char* s2, unsigned __int64 n);',
    'strcat': 'extern "C" char* strcat(char* pDst, const char* pSrc);',
    '_stricmp': 'extern "C" int _stricmp(const char* s1, const char* s2);',
    '_strnicmp': 'extern "C" int _strnicmp(const char* s1, const char* s2, unsigned __int64 n);',
    'isspace': 'extern "C" int isspace(int c);', 'isdigit': 'extern "C" int isdigit(int c);',
    'isalpha': 'extern "C" int isalpha(int c);', 'tolower': 'extern "C" int tolower(int c);',
    'toupper': 'extern "C" int toupper(int c);', 'atoi': 'extern "C" int atoi(const char* sz);',
    'strtol': 'extern "C" long strtol(const char* sz, char** pEnd, int nBase);',
    'strchr': 'extern "C" char* strchr(const char* sz, int c);', 'strrchr': 'extern "C" char* strrchr(const char* sz, int c);',
    'strstr': 'extern "C" char* strstr(const char* sz, const char* szFind);',
}
CONV = re.compile(r'\b(__stdcall|__fastcall|__thiscall|__cdecl)\b\s*')


def balanced(s, i):
    """s[i] == '(' -> index just past its matching ')'."""
    depth = 0
    for j in range(i, len(s)):
        if s[j] == '(':
            depth += 1
        elif s[j] == ')':
            depth -= 1
            if not depth:
                return j + 1
    return len(s)


def blocks(text):
    """Top-level struct/union/enum definitions: name -> source text (with trailing ';')."""
    out = {}
    for m in re.finditer(r'^(struct|union|enum)\s+(\w+)\s*(?::\s*(?:(?:public|private|protected)\s+)?\w+\s*)?\n?\{', text, re.M):
        depth, j = 0, m.end() - 1
        while j < len(text):
            if text[j] == '{':
                depth += 1
            elif text[j] == '}':
                depth -= 1
                if not depth:
                    break
            j += 1
        end = text.find(';', j)
        out.setdefault(m.group(2), (m.group(1), text[m.start():end + 1]))
    return out


class CodexIndex:
    def __init__(self):
        inc = os.path.join(CODEX, 'Source', 'Include')
        self.types, self.typedefs, self.protos, self.enumconst, self.defines, self.inlines = {}, {}, {}, {}, {}, {}
        self.globals, self.files = {}, {}
        for f in sorted(os.listdir(inc)):
            if f.endswith('.h'):
                self.scan(open(os.path.join(inc, f), errors='replace').read())
        # every function Codex defines: its signature is a prototype, its marker the 1.14d address
        for u in json.load(open(os.path.join(CODEX, 'build', 'units.json')))['units']:
            path = os.path.join(CODEX, u['file'])
            if not os.path.exists(path):
                continue
            text = open(path, errors='replace').read()
            for m in re.finditer(r'^//\s*0x([0-9A-Fa-f]{6,8})\s*\n((?:[^\n{;]*\n?){1,4}?)\s*\{', text, re.M):
                sig = ' '.join(m.group(2).split())
                n = re.findall(r'(\w+)\s*\(', sig)
                if n and sig.endswith(')'):
                    self.protos.setdefault(n[0], (sig, int(m.group(1), 16)))
                    self.files.setdefault(n[0], path)

    def body(self, name):
        """The definition of `name` in whichever Codex file has it, or None."""
        p = self.files.get(name)
        return same_file_body(open(p, errors='replace').read(), name) if p else None

    def scan(self, text):
        text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
        for name, (kind, body) in blocks(text).items():
            self.types.setdefault(name, (kind, body))
            if kind == 'enum':
                for c in re.findall(r'^\s*(\w+)\s*(?:=|,|$)', body.split('{', 1)[1], re.M):
                    self.enumconst.setdefault(c, name)
        for m in re.finditer(r'^typedef\s+[^;{]+;', text, re.M):
            n = re.findall(r'(\w+)\s*(?:\)\s*\(|\[|;)', m.group(0))
            if n and n[0] not in ('size_t', 'ptrdiff_t', 'intptr_t', 'uintptr_t', 'wchar_t'):
                self.typedefs.setdefault(n[0], m.group(0))
        for m in re.finditer(r'^#define\s+(\w+)(\([^)]*\))?[ \t]+(?:[^\n]*\\\n)*[^\n]+', text, re.M):
            self.defines.setdefault(m.group(1), m.group(0))
        if not hasattr(self, 'inlines'):
            self.inlines = {}
        for m in re.finditer(r'^(?:(?:static|inline|__forceinline)\s+)+[^\n;=]*?\b(\w+)\s*\([^;{]*\)\s*\{', text, re.M):
            depth, j = 0, m.end() - 1
            while j < len(text):
                depth += {'{': 1, '}': -1}.get(text[j], 0)
                if not depth:
                    break
                j += 1
            self.inlines.setdefault(m.group(1), text[m.start():j + 1])
        if not hasattr(self, 'globals'):
            self.globals = {}
        for line in text.splitlines():
            m = re.match(r'^\s*(?:extern\s+"C"\s+)?([^;()=#/]*?\b(\w+)\s*\([^;]*\)\s*);\s*//\s*0x([0-9A-Fa-f]{6,8})', line)
            if m:
                self.protos.setdefault(m.group(2), (m.group(1).strip(), int(m.group(3), 16)))
                continue
            m = re.match(r'^\s*(extern\s+(?:"C"\s+)?[^;()=#/]*?\b(\w+)\s*(?:\[[^\]]*\])?)\s*;\s*//\s*0x([0-9A-Fa-f]{6,8})', line)
            if m:
                self.globals.setdefault(m.group(2), (m.group(1).strip(), int(m.group(3), 16)))


def d2r_side(img, va, size):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    calls, asserts, data = [], [], []
    PARAM = {'rcx': 0, 'ecx': 0, 'cl': 0, 'rdx': 1, 'edx': 1, 'dl': 1, 'r8': 2, 'r8d': 2, 'r9': 3, 'r9d': 3}
    W32 = {'eax': 'rax', 'ebx': 'rbx', 'ecx': 'rcx', 'edx': 'rdx', 'esi': 'rsi', 'edi': 'rdi', 'ebp': 'rbp',
           'r8d': 'r8', 'r9d': 'r9', 'r10d': 'r10', 'r11d': 'r11', 'r12d': 'r12', 'r13d': 'r13', 'r14d': 'r14', 'r15d': 'r15'}
    recent = []
    holds = {'rcx': 0, 'rdx': 1, 'r8': 2, 'r9': 3}
    for ins in md.disasm(img.read(va - BASE, size), va):
        ops = [o.strip() for o in ins.op_str.split(',')]
        if ins.mnemonic == 'mov' and len(ops) == 2 and W32.get(ops[0], ops[0]) in holds | {'rbx': 0, 'rsi': 0, 'rdi': 0, 'rbp': 0, 'r12': 0, 'r13': 0, 'r14': 0, 'r15': 0, 'rax': 0, 'r10': 0, 'r11': 0}:
            src_ = W32.get(ops[1], ops[1])
            dst = W32.get(ops[0], ops[0])
            if src_ in holds:
                holds[dst] = holds[src_]
            else:
                holds.pop(dst, None)
        recent = (recent + [ins])[-8:]
        mr = re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]', ins.op_str)
        if mr and ins.mnemonic != 'lea' or (mr and ins.mnemonic == 'lea'):
            t = ins.address + ins.size + int(mr.group(2), 16) * (1 if mr.group(1) == '+' else -1)
            sec = img.section(t - BASE)
            try:
                lit = sec == '.rdata' and len(img.cstr(t - BASE, 64)) >= 2
            except ValueError:
                lit = False
            if sec in ('.data', '.rdata', '.bss') and not lit and t not in data:
                data.append(t)
        if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
            t = int(ins.op_str, 16)
            if va <= t < va + size:
                continue
            try:
                head = img.read(t - BASE, 15)
            except ValueError:
                continue
            if head == LAMBDA:
                for i in md.disasm(img.read(t - BASE, 40), t):
                    if i.mnemonic == 'lea' and 'rip +' in i.op_str:
                        site = i.address + i.size + int(i.op_str.split('rip + ')[1].rstrip(']'), 16)
                        try:
                            f, line = struct.unpack('<QI', img.read(site - BASE, 12))
                            par = None
                            for r in reversed(recent):
                                o = [x.strip() for x in r.op_str.split(',')]
                                if r.mnemonic == 'test' and len(o) == 2 and o[0] == o[1]:
                                    par = holds.get(W32.get(o[0], o[0]))
                                    break
                            asserts.append((img.cstr(f - BASE), line, par))
                            break
                        except (ValueError, struct.error):
                            continue
            elif t in RETAIL_ASSERT:
                if t == 0x1407C0350:
                    asserts.append(('', 0, None))     # a retail D2_ASSERT site: no file, no line (D2Assert.h)
            elif t not in calls:
                calls.append(t)
    return calls, asserts, data


RETAIL_ASSERT = {0x1407C0760, 0x1407C0350, 0x1415765C8}   # FOG_GetReturnAddress, FOG_DisplayHalt, exit
FLAG_OF_UNIT = 0    # 93847 had (unit) -> data-table set at 0x14034A0E0; not located in 95032 yet
DATA_TABLES = 0     # 93847: (data-table set) -> the data tables at 0x140300A90; not located in 95032 yet
GAME_TABLESET = 0x106          # D2GameStrc::nTableSet in 93847; unproved in 95032
POOL = re.compile(r'^[ph]?mem(ory)?pool$', re.I)


def split_args(s):
    """'a, f(b, c), d' -> ['a', 'f(b, c)', 'd'] (top-level commas only)."""
    out, depth, cur = [], 0, ''
    for c in s:
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        if c == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += c
    if cur.strip():
        out.append(cur.strip())
    return out


def rewrite_calls(text, name, fn):
    """Replace the argument list of every call of `name` with fn(list of arguments)."""
    out, i = [], 0
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
        if m.start() < i:
            continue
        end = balanced(text, m.end() - 1)
        args = split_args(text[m.end():end - 1])
        out.append(text[i:m.end()] + ', '.join(fn(args)) + ')')
        i = end
    out.append(text[i:])
    return ''.join(out)


def params(proto):
    """[(declaration, name)] of a prototype's or signature's parameter list."""
    inner = proto[proto.find('(') + 1:proto.rfind(')')]
    out = []
    for x in split_args(inner):
        if x and x != 'void':
            m = re.search(r'(\w+)\s*(\[[^\]]*\])?\s*$', x)
            out.append((x, m.group(1) if m else ''))
    return out


def with_params(proto, plist):
    return proto[:proto.find('(') + 1] + ', '.join(plist) + proto[proto.rfind(')'):]


def reads_game_table_set(img, va, size):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    return any('+ 0x%x]' % GAME_TABLESET in i.op_str and i.mnemonic == 'movzx' for i in md.disasm(img.read(va - BASE, size), va))


def takes_data_flag(img, va):
    """True when a D2R function passes its first argument, unchanged, to the data-table getter."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    try:
        code = img.read(va - BASE, 96)
    except ValueError:
        return False
    moved = {'rcx'}
    for k, ins in enumerate(md.disasm(code, va)):
        if k > 24:
            break
        ops = [o.strip() for o in ins.op_str.split(',')]
        if ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
            return int(ins.op_str, 16) == DATA_TABLES and 'rcx' in moved
        if ins.mnemonic in ('mov', 'movzx') and len(ops) == 2:
            dst = {'ecx': 'rcx', 'cl': 'rcx', 'cx': 'rcx'}.get(ops[0], ops[0])
            src_ = {'ecx': 'rcx', 'cl': 'rcx', 'cx': 'rcx'}.get(ops[1], ops[1])
            if dst == 'rcx':
                if src_ in moved:
                    continue
                moved.discard('rcx')
            elif src_ in moved:
                moved.add(dst)
        elif ops and {'ecx': 'rcx', 'cl': 'rcx'}.get(ops[0], ops[0]) == 'rcx' and ins.mnemonic not in ('test', 'cmp', 'push'):
            moved.discard('rcx')
    return False


def same_file_body(ctext, name):
    """The definition of `name` in a Codex source file, or None."""
    m = re.search(r'^(?://\s*0x[0-9A-Fa-f]+\s*\n)?(?![ \t]*(?:if|while|for|switch|else|return|do)\b)[^\n;{}()]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(name), ctext, re.M)
    if not m:
        return None
    depth, j = 0, m.end() - 1
    while j < len(ctext):
        depth += {'{': 1, '}': -1}.get(ctext[j], 0)
        if not depth:
            return ctext[m.start():j + 1]
        j += 1
    return None


def convert(va, img, idx, pairs, names, sizes, pads=None, more=()):
    """-> (source text, list of reasons it is incomplete)."""
    p = pairs[va_key(va)]
    caddr = int(p['codex'], 16)
    cfile = os.path.join(CODEX, p['codex_file'])
    ctext = open(cfile, errors='replace').read()
    lines = ctext.splitlines()
    import brief
    body = brief.codex_text(p['codex_file'], caddr)
    if not body:
        return None, ['Codex source not found']
    gaps = []
    local = CodexIndex.__new__(CodexIndex)
    local.types, local.typedefs, local.protos, local.enumconst, local.defines, local.inlines = {}, {}, {}, {}, {}, {}
    local.globals = {}
    local.scan(ctext)
    get = lambda attr, k: getattr(local, attr).get(k) or getattr(idx, attr).get(k)
    body = '\n'.join(l for l in body.splitlines() if not re.match(r'^//\s*0x', l))
    body = CONV.sub('', body)
    sig, _, rest = body.partition('{')
    sig = re.sub(r'^(\s*)(?:(?:static|inline|__forceinline)\s+)+', r'\1', sig)   # the target must be emitted
    calls, asserts, data = d2r_side(img, int(va, 16), sizes[va_key(va)])

    # asserts, in source order: D2R's sites by line; the extra ones D2R added come first and test a parameter
    am = re.compile(r'\b(\w*ASSERT\w*)\s*\(')
    ncodex = len(am.findall(rest))
    # D2R often asserts where 1.14d only returned: `if (!p) return 0;` gained a D2_ASSERT(p) in front. When the
    # asserts Codex has plus those guards add up to D2R's sites, give every guard its assert.
    guards = list(re.finditer(r'(?m)^([ \t]*)if\s*\(\s*!\s*(\w+)\s*\)', rest))
    pn = [re.findall(r'(\w+)\s*$', x.strip())[0] for x in split_args(sig[sig.find('(') + 1:sig.rfind(')')])
          if x.strip() and x.strip() != 'void' and re.findall(r'(\w+)\s*$', x.strip())]
    if ncodex == 0 and asserts and guards and len(guards) >= len(asserts):
        # each site: a parameter test takes that parameter's guard; another takes the guard whose distance in
        # lines from the previous one best fits D2R's (D2R adds lines, so not more than D2R's distance)
        gl = [rest[:g.start()].count('\n') for g in guards]
        chosen, prev_d, prev_c, k = [], None, None, 0
        for f_, line_, par in sorted(asserts, key=lambda x: x[1]):
            pick = None
            if par is not None and par < len(pn):
                pick = next((i for i in range(k, len(guards)) if guards[i].group(2) == pn[par]), None)
            if pick is None:
                cands = [i for i in range(k, len(guards)) if not (par is not None and par < len(pn) and guards[i].group(2) != pn[par])]
                if prev_d is not None:
                    fit = [i for i in cands if gl[i] - gl[prev_c] <= line_ - prev_d]
                    cands = sorted(fit, key=lambda i: (line_ - prev_d) - (gl[i] - gl[prev_c])) or cands
                pick = cands[0] if cands else None
            if pick is None:
                chosen = None
                break
            chosen.append(pick)
            prev_d, prev_c, k = line_, pick, pick + 1
        if chosen:
            for i in reversed(chosen):
                g = guards[i]
                rest = rest[:g.start()] + '%sD2_ASSERT(%s, 0);\n' % (g.group(1), g.group(2)) + rest[g.start():]
            ncodex = len(am.findall(rest))
    asserts = sorted(asserts, key=lambda x: x[1])
    extra = len(asserts) - ncodex
    pnames = [re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*$', x.strip())[0] if re.findall(r'(\w+)\s*$', x.strip()) else None
              for x in sig[sig.rfind('(') + 1:sig.rfind(')')].split(',') if x.strip() and x.strip() != 'void']
    pre = []
    if extra > 0:
        for f, line, par in asserts[:extra]:
            if par is None or par >= len(pnames):
                pre = None
                break
            pre.append(('#line %d "%s"\n    D2_ASSERT(%s);\n' % (line, f.replace('\\', '\\\\'), pnames[par])) if f else
                       '    D2_ASSERT(%s);\n' % pnames[par])
        if pre is None:
            pre = []
            gaps.append('D2R has %d asserts, Codex %d: add the missing ones (brief: Asserts)' % (len(asserts), ncodex))
        else:
            asserts = asserts[extra:]
    out, i, k = [], 0, 0
    while True:
        m = am.search(rest, i)
        if not m:
            out.append(rest[i:])
            break
        end = balanced(rest, m.end() - 1)
        args = rest[m.end():end - 1]
        parts = args.rsplit(',', 1)
        expr = parts[0].strip() if len(parts) == 2 and parts[1].strip().isdigit() else args.strip()
        semi = end + 1 if rest[end:end + 1] == ';' else end
        indent = re.search(r'[ \t]*$', rest[:m.start()]).group(0)
        out.append(rest[i:m.start()].rstrip(' \t'))
        if k < len(asserts):
            f, line = asserts[k][:2]
            out.append(('#line %d "%s"\n%sD2_ASSERT(%s);' % (line, f.replace('\\', '\\\\'), indent, expr)) if f else
                       '%sD2_ASSERT(%s);' % (indent, expr))
        else:
            out.append('')     # an assert 1.14d had and D2R does not
            gaps.append('Codex has more asserts than D2R')
        k += 1
        i = semi
    rest = ''.join(out)
    if pre:
        rest = '\n' + ''.join(pre) + rest.lstrip('\n')
    if k < len(asserts) and not gaps:
        gaps.append('D2R has %d asserts, Codex %d: add the missing ones (brief: Asserts)' % (len(asserts), k))

    # D2R removed the memory pools: no pool parameters, no pool arguments
    sp = params(sig)
    if any(POOL.match(n) for _, n in sp):
        sig = with_params(sig, [d for d, n in sp if not POOL.match(n)])
    pool_drop = {}
    for n in set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', rest)):
        pr = get('protos', n) or (get('inlines', n) and (get('inlines', n).split('{', 1)[0], 0))
        if pr:
            drop_i = [k for k, (_, pn) in enumerate(params(pr[0])) if POOL.match(pn)]
            if drop_i:
                pool_drop[n] = drop_i
                rest = rewrite_calls(rest, n, lambda a, d_=drop_i: [x for k, x in enumerate(a) if k not in d_])
    rest = re.sub(r'\(\s*[^(),]*->\s*pMem(?:ory)?Pool\s*,\s*', '(', rest)
    rest = re.sub(r',\s*[^(),]*->\s*pMem(?:ory)?Pool\s*(?=[,)])', '', rest)

    # D2R keeps two data-table sets: record getters take the set first, and the set comes from the unit
    dflag = takes_data_flag(img, int(va, 16))
    flag_expr = None
    if dflag:
        sig = with_params(sig, ['unsigned char nDataFlag'] + [d for d, n in params(sig)])
        flag_expr = 'nDataFlag'
    elif FLAG_OF_UNIT in calls:
        unit = next((n for d, n in params(sig) if 'D2UnitStrc' in d), None)
        if unit:
            flag_expr = 'sub_000000014034A0E0_GetDataFlag(%s)' % unit
    if not flag_expr and reads_game_table_set(img, int(va, 16), sizes[va_key(va)]):
        game = next((n for d, n in params(sig) if 'D2GameStrc' in d), None)
        if game:
            flag_expr = 'D2_GAME_TABLESET(%s)' % game
    calls = [c for c in calls if c not in (FLAG_OF_UNIT, DATA_TABLES)]
    extra_decls = []
    if flag_expr and flag_expr.startswith('D2_GAME_TABLESET'):
        extra_decls.append('// D2GameStrc::nTableSet, the game\'s data-table set, is at +0x%X (Source/Include/D2R/Structs.h)\n'
                           '#define D2_GAME_TABLESET(pGame) (*((const unsigned char*)(pGame) + 0x%X))' % (GAME_TABLESET, GAME_TABLESET))
    elif flag_expr and flag_expr != 'nDataFlag':
        extra_decls.append('unsigned char sub_000000014034A0E0_GetDataFlag(D2UnitStrc* pUnit);   // 0x000000014034A0E0')
    if re.search(r'\bsgptDataTables\b', rest) and flag_expr:
        rest = re.sub(r'\bsgptDataTables\b', 'sub_0000000140300A90(%s)' % flag_expr, rest)
        extra_decls.append('D2DataTablesStrc* sub_0000000140300A90(unsigned char nDataFlag);   // 0x0000000140300A90')

    # callees
    tname0 = re.search(r'(\w+)\s*\(', sig).group(1)
    called = []
    for n in re.findall(r'\b([A-Za-z_]\w*)\s*\(', re.sub(r'"(?:\\.|[^"\\])*"', '', rest)):
        if n not in KEYWORDS and n not in called and n != tname0 and (get('protos', n) or get('inlines', n)):
            called.append(n)
    d2r_of = {int(q['codex'], 16): int(q['va'], 16) for q in pairs.values()}
    mapping, left = {}, []
    for n in called:
        ca = (get('protos', n) or (None, None))[1]
        if ca in d2r_of and d2r_of[ca] in calls:
            mapping[n] = d2r_of[ca]
        else:
            left.append(n)
    rem = [c for c in calls if c not in mapping.values()]
    # a D2R callee whose name is already known (verified or curated) and equals a Codex callee's
    for n in list(left):
        c = next((c for c in rem if names.get(c, {}).get('name') == n), None)
        if c:
            mapping[n] = c
            left.remove(n)
            rem.remove(c)
    # D2R reads some unit members through accessors (UNITS_GetStatListEx) where 1.14d read the field
    for c in list(rem):
        an = names.get(c, {}).get('name', '')
        m = re.match(r'^UNITS_Get(\w+)$', an)
        if not m:
            continue
        rx = re.compile(r'\b(\w+)\s*->\s*((?:p|n|dw|w|b|t)?%s)\b(?!\s*\()' % re.escape(m.group(1)), re.I)
        hit = rx.search(rest)
        if hit:
            member = hit.group(2)
            ub = (get('types', 'D2UnitStrc') or ('', ''))[1]
            mt = re.search(r'^[ \t]*([\w \t\*]+?)\b%s\s*;' % re.escape(member), ub, re.M)
            if mt:
                rest = rx.sub(lambda x: '%s(%s)' % (an, x.group(1)), rest)
                extra_decls.append('%s %s(D2UnitStrc* pUnit);   // 0x%016X' % (mt.group(1).strip(), an, c))
                rem.remove(c)
                calls = [x for x in calls if x != c]
    rem_flag = [c for c in rem if takes_data_flag(img, c)]
    def table_getter(n):
        b_ = get('inlines', n) or same_file_body(ctext, n) or ''
        return 'sgptDataTables' in b_ or bool(re.search(r'Txt(Record)?$|GetRecord|TxtRecord', n))
    left_tbl = [n for n in left if table_getter(n)]
    if left_tbl and len(left_tbl) == len(rem_flag):
        for n, c in zip(left_tbl, rem_flag):
            mapping[n] = c
            left.remove(n)
            rem.remove(c)
            local.inlines.pop(n, None)
            if not get('protos', n):
                b_ = get('inlines', n) or same_file_body(ctext, n)
                local.protos[n] = (re.sub(r'^\s*(?:(?:static|inline|__forceinline)\s+)+', '', b_.split('{', 1)[0].strip()), 0)
    if left and len(left) == len(rem):
        mapping.update(zip(left, rem))
    elif left:
        # D2R calls fewer functions than Codex: a callee was probably inlined, from the same file by /O2, or from any
        # file by the retail build's link-time code generation (LTCG). Bring its body along as an inline helper; the
        # compiler decides.
        fewer = len(rem) < len(left)
        for n in list(left):
            body_ = local.inlines.get(n) or (fewer and (same_file_body(ctext, n) or idx.body(n)))
            if body_:
                b_ = CONV.sub('', re.sub(r'^\s*//\s*0x[0-9A-Fa-f]+\s*\n', '', body_)).lstrip()
                local.inlines[n] = b_ if re.match(r'(static|inline|__forceinline)\b', b_) else 'static ' + b_
                called.remove(n)
                left.remove(n)
        if left and len(left) == len(rem):
            mapping.update(zip(left, rem))
        elif left:
            gaps.append('callees not mapped to D2R: ' + ', '.join(left))
    if len(called) != len(calls):
        gaps.append('Codex calls %d functions, D2R %d' % (len(called), len(calls)))

    def d2r_name(n, addr):
        r = names.get(addr)
        if r and not r['name'].startswith('sub_') and re.match(r'^[A-Za-z_]\w*$', r['name']) and r['source'] not in ('runtime', 'library'):
            return r['name']
        m = re.match(r'sub_[0-9A-Fa-f]{8}_?(\w*)', n)
        if m:
            return 'sub_%016X' % addr + ('_' + m.group(1) if m.group(1) else '')
        return n
    for n in called:
        if not get('protos', n) and get('inlines', n):
            local.protos[n] = (re.sub(r'^\s*(?:(?:static|inline|__forceinline)\s+)+', '', get('inlines', n).split('{', 1)[0].strip()), 0)
            local.inlines.pop(n, None)
    flag_callees = {n for n in called if n in mapping and takes_data_flag(img, mapping[n])}
    if flag_callees and not flag_expr:
        gaps.append('callees take the data-table set and no unit parameter gives it: ' + ', '.join(sorted(flag_callees)))
    for n in flag_callees:
        if flag_expr:
            rest = rewrite_calls(rest, n, lambda a: [flag_expr] + a)
    if flag_expr and '(' in flag_expr and flag_expr in rest:
        # D2R reads the unit's data-table set into a local first (0x1402F48C0 matched only that way)
        at = rest.index(flag_expr)
        ls = rest.rfind('\n', 0, at) + 1
        ind = re.match(r'[ \t]*', rest[ls:]).group(0)
        rest = rest.replace(flag_expr, 'nDataFlag')
        rest = rest[:ls] + '%sconst unsigned char nDataFlag = %s;\n' % (ind, flag_expr) + rest[ls:]
    decls, rename = list(extra_decls), {}
    for n in called:
        proto = CONV.sub('', get('protos', n)[0])
        proto = re.sub(r'__declspec\(\w+\)\s*', '', proto)
        proto = re.sub(r'^\s*(?:(?:static|inline|__forceinline)\s+)+', '', proto)
        if n in pool_drop:
            proto = with_params(proto, [d for k, (d, _) in enumerate(params(proto)) if k not in pool_drop[n]])
        if n in flag_callees:
            proto = with_params(proto, ['unsigned char nDataFlag'] + [d for d, _ in params(proto)])
        if n in mapping:
            nn = d2r_name(n, mapping[n])
            rename[n] = nn
            decls.append('%s;   // 0x%016X' % (re.sub(r'\b%s\b' % n, nn, proto, count=1), mapping[n]))
        else:
            decls.append('%s;   // TODO: D2R address' % proto)

    # globals: Codex's marked externs the body uses, against D2R's data references, by order of first use
    gused = []
    for n in re.findall(r'\b([A-Za-z_]\w*)\b', re.sub(r'"(?:\\.|[^"\\])*"', '', rest)):
        if n not in gused and get('globals', n) and n not in ('gszEmptyAssertText', 'sgptDataTables'):
            gused.append(n)
    if gused:
        if len(gused) == len(data):
            for n, t in zip(gused, data):
                decl = re.sub(r'__declspec\(\w+\)\s*', '', get('globals', n)[0])
                nn = n if not re.search(r'_[0-9A-Fa-f]{8}$', n) else re.sub(r'_[0-9A-Fa-f]{8}$', '_%016X' % t, n)
                rename[n] = nn
                decls.append('%s;   // 0x%016X' % (re.sub(r'\b%s\b' % n, nn, decl), t))
        else:
            gaps.append('globals: Codex uses %d, D2R references %d data addresses: declare them by hand' % (len(gused), len(data)))
            for n in gused:
                decls.append('%s;   // TODO: D2R address' % re.sub(r'__declspec\(\w+\)\s*', '', get('globals', n)[0]))

    # the target's own name
    tname = re.search(r'(\w+)\s*\(', sig).group(1)
    own = names.get(int(va, 16))
    if own and not own['name'].startswith('sub_') and re.match(r'^[A-Za-z_]\w*$', own['name']):
        rename[tname] = own['name']
    elif tname.startswith('sub_'):
        rename[tname] = d2r_name(tname, int(va, 16))
    text = sig + '{' + rest
    for a, b in rename.items():
        text = re.sub(r'\b%s\b' % a, b, text)

    # types: everything named that Codex defines, with by-value members pulled in
    helpers = []
    for w in sorted(set(re.findall(r'\b(\w+)\s*\(', text)) - set(called) - {tname}):
        h = get('inlines', w)
        if h:
            h = CONV.sub('', h)
            h = re.sub(r'\b\w*ASSERT\w*\s*\(((?:[^()]|\([^()]*\))*?),\s*\d+\s*\)', r'D2_ASSERT(\1)', h)
            hs, hb = h.split('{', 1)
            if any(POOL.match(n) for _, n in params(hs)):
                hs = with_params(hs, [d for d, n in params(hs) if not POOL.match(n)])
            h = hs + '{' + hb
            helpers.append(h)
    words = set(re.findall(r'\b\w+\b', text + '\n'.join(decls) + '\n'.join(helpers))) | set(more)
    need, order, seen = [w for w in words if get('types', w) or get('typedefs', w)], [], set()
    enums = {get('enumconst', w) for w in words if get('enumconst', w)}
    need += sorted(e for e in enums if e)
    defines = [get('defines', w) for w in words if get('defines', w) and not w.startswith('D2_')]

    def visit(n, depth=0):
        if n in seen or depth > 6:
            return
        seen.add(n)
        t = get('types', n)
        src = t[1] if t else get('typedefs', n)
        if not src:
            return
        base = re.match(r'\s*(?:struct|union)\s+\w+\s*:\s*(?:(?:public|private|protected)\s+)?(\w+)', src)
        if base:
            visit(base.group(1), depth + 1)
        for w in set(re.findall(r'\b\w+\b', src)) - {n}:
            if (get('types', w) or get('typedefs', w)) and not re.search(r'\b%s\s*\*' % w, src):
                visit(w, depth + 1)       # by value: its definition must come first
        order.append(n)
    for n in sorted(need):
        visit(n)
    defs = []
    fwd = set()
    for n in order:
        t = get('types', n)
        src = t[1] if t else get('typedefs', n)
        src = re.sub(r'^\s*#pragma\s+pack[^\n]*\n', '', src, flags=re.M)
        src = re.sub(r'^[^\n]*\b(pMemoryPool|pMemPool)\b[^\n]*;[^\n]*\n', '', src, flags=re.M)
        src = re.sub(r'\b(D2_CHECK_SIZE|D2_CHECK_OFFSET)\s*\([^)]*\)\s*;?', '', src)
        src = CONV.sub('', src)
        src = re.sub(r'[ \t]*//\s*0x[0-9A-Fa-f]+[^\n]*', '', src)   # Codex's x86 offsets would mislead
        for f, n_ in ((pads or {}).get(n) or {}).items():
            src = pad_member(src, f, n_)
        defs.append(src)
        for w in re.findall(r'\b(D2\w+Strc|D2\w+Txt|\w+Strc)\s*\*', src):
            if w not in seen:
                fwd.add(w)
    for w in re.findall(r'\b(D2\w+Strc|D2\w+Txt|\w+Strc)\b', text + '\n'.join(decls)):
        if w not in seen:
            fwd.add(w)
    for n in order:     # definitions can point at each other in any order
        t = get('types', n)
        if t and t[0] in ('struct', 'union'):
                fwd.add(n)
    crt = sorted(set(re.findall(r'\b(%s)\s*\(' % '|'.join(CRT_DECL), text + '\n'.join(helpers) + '\n'.join(defines))))
    head = ['// 0x%s  %s' % (va_key(va)[2:], asserts[0][0] if asserts and asserts[0][0] else '(converted draft)'),
            "// Converted by tools/codex_convert.py from Iblis-Codex's %s (1.14d 0x%08X, %s)." % (
                p['codex_name'], caddr, p['codex_file']),
            '// Struct layouts are Codex\'s made x64 (memory pool removed): a prediction an EQUAL match proves.',
            '#include "D2Assert.h"'] + [CRT_DECL[c] for c in crt if c in CRT_DECL] + ['']
    src = '\n'.join(head + ['%s %s;' % ((get('types', w) or ('struct',))[0] if (get('types', w) or ('struct',))[0] in ('struct', 'union') else 'struct', w) for w in sorted(fwd)] + [''] + defs + [''] + defines +
                    [''] + decls + [''] + helpers + ['', '// %s' % va_key(va), text.strip(), ''])
    fields = sorted({(n, f) for n in order if (get('types', n) or ('',))[0] in ('struct', 'union')
                     for f in set(re.findall(r'(?:->|\.)\s*(\w+)', text))
                     if re.search(r'\b%s\s*(\[|;|:)' % f, get('types', n)[1])})
    return src, gaps, fields


def pad_member(src, field, n):
    """Move member `field` by n bytes: a pad array before it (n > 0), or a shorter unknown array before it (n < 0)."""
    lines = src.split('\n')
    at = next((i for i, l in enumerate(lines) if re.search(r'\b%s\s*(\[|;|:)' % field, l) and '(' not in l), None)
    if at is None:
        return src
    depth = sum(lines[i].count('{') - lines[i].count('}') for i in range(at))
    j = at
    if depth > 1:       # inside a nested union/struct: move the whole block
        d = depth
        while j > 0 and d > 1:
            j -= 1
            d -= lines[j].count('{') - lines[j].count('}')
        while j > 0 and lines[j].strip() == '{':
            j -= 1
    if n > 0:
        lines.insert(j, '    char _pad_%s[0x%X];' % (field, n))
        return '\n'.join(lines)
    for i in range(j - 1, 0, -1):
        m = re.match(r'(\s*\w[\w\s]*?\b(?:unk|pad|unused|_pad)\w*\s*\[)\s*(0x[0-9A-Fa-f]+|\d+)\s*(\].*)', lines[i])
        if m:
            size = int(m.group(2), 0) + n
            if size > 0:
                lines[i] = '%s0x%X%s' % (m.group(1), size, m.group(3))
            elif size == 0:
                lines.pop(i)
            else:
                break
            return '\n'.join(lines)
    return src


def probe(src, fields):
    """{(struct, member): offset} as this compiler lays the draft's structs out (a compile-only probe unit)."""
    if not fields:
        return {}
    lines = [src]
    for k, (n, f) in enumerate(fields):
        lines.append('extern "C" const int iblis_probe_%d = (int)__builtin_offsetof(%s, %s);' % (k, n, f))
    d = os.path.join('/tmp', 'codex_probe')
    os.makedirs(d, exist_ok=True)
    path = os.path.join(d, 'probe.cpp')
    open(path, 'w').write('\n'.join(lines))
    ok, _ = compile_unit(path, os.path.join(d, 'probe.obj'))
    if not ok:
        return {}
    obj = Obj(os.path.join(d, 'probe.obj'))
    out = {}
    for sym in obj.symbols.values():
        m = re.match(r'iblis_probe_(\d+)$', sym['name'])
        if m and sym['sec'] > 0:
            out[fields[int(m.group(1))]] = struct.unpack_from('<i', obj.sections[sym['sec'] - 1]['data'], sym['value'])[0]
    return out


def disp_diffs(img, va, obj_path):
    """[(draft, original)] member displacements that differ while the two instruction streams stay in step."""
    obj = Obj(obj_path)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    out = []
    for sym in obj.functions():
        sec, a, b = obj.extent(sym)
        ours = sec['data'][a:b]
        orig = img.read(int(va, 16) - BASE, len(ours))
        for i, j in zip(md.disasm(ours, 0), md.disasm(orig, 0)):
            if i.size != j.size or i.mnemonic != j.mnemonic:
                break
            mi = re.search(r'\[(\w+) \+ (0x[0-9a-f]+)\]', i.op_str)
            mj = re.search(r'\[(\w+) \+ (0x[0-9a-f]+)\]', j.op_str)
            if mi and mj and mi.group(1) == mj.group(1) and mi.group(1) not in ('rsp', 'rip') and mi.group(2) != mj.group(2):
                out.append((int(mi.group(2), 16), int(mj.group(2), 16)))
        if out:
            break
    return out


def draft(va, img, idx, pairs, names, sizes, workdir, layout):
    """Convert, then place struct members at the offsets D2R's disassembly shows, as a person would by reading
    it. -> (src, gaps, scratch result, pads)."""
    import match
    pads, extra = {}, ()
    res = None
    for it in range(12):
        src, gaps, fields = convert(va, img, idx, pairs, names, sizes, pads, extra)
        if src is None:
            return None, gaps, None, pads
        want = {(n, f): layout[n][f] for n, f in fields if f in layout.get(n, {})}
        path = os.path.join(workdir, 'codex_draft.cpp')
        open(path, 'w').write(src)
        if True:
            res = match.run(va, path, img, log=False)
            if res['status'] == 'COMPILE_ERROR':
                miss = set()
                for pr in res['problems']:
                    miss |= set(re.findall(r"undefined type '(?:struct |union )?(\w+)'|'(\w+)': (?:undeclared identifier|identifier not found)", pr) and
                                [x for t in re.findall(r"undefined type '(?:struct |union )?(\w+)'|'(\w+)': (?:undeclared identifier|identifier not found)", pr) for x in t if x])
                for pr in res['problems']:
                    miss |= set(re.findall(r"cannot convert from '(?:const )?(\w+) \*'", pr))
                    miss |= set(re.findall(r"to '(?:const )?(\w+) \*'", pr))
                miss -= set(extra)
                if miss:
                    extra = tuple(extra) + tuple(sorted(miss))
                    continue
            if res['status'] != 'DIFF':
                break
        have = probe(src, fields)
        if res is not None and res['status'] == 'DIFF':
            for a, b in disp_diffs(img, va, os.path.join(workdir, 'codex_draft.obj')):
                cand = [k for k, v in have.items() if v == a and k not in want]
                if len({k[1] for k in cand}) == 1:
                    for k in cand:
                        want[k] = b
        moved = False
        for k, b in want.items():
            if k in have and have[k] != b:
                pads.setdefault(k[0], {})[k[1]] = pads.get(k[0], {}).get(k[1], 0) + b - have[k]
                moved = True
        if not moved:
            break
    if res is None:
        res = match.run(va, path, img, log=False)
    return src, gaps, res, pads


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('va', nargs='?')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--only', help='with --all: only the VAs listed in this file (one per line)')
    a = ap.parse_args()
    import match
    img = Image(settings()['image'])
    idx = CodexIndex()
    pairs = {q['va']: q for q in json.load(open(os.path.join(ROOT, 'build', 'codex_pairs.json')))['pairs']}
    names = {int(r['address'], 16): r for r in csv.DictReader(open(os.path.join(ROOT, 'names.csv')))}
    sizes = {f[0]: f[1] for f in json.load(open(os.path.join(ROOT, 'build', 'functions.json')))['functions']}
    held = {d for q in os.listdir(os.path.join(ROOT, 'queue')) for d in os.listdir(os.path.join(ROOT, 'queue', q))}
    todo = [va_key(a.va)] if a.va else sorted((v for v in pairs if short(v) not in held), key=lambda v: sizes.get(v, 0))
    if a.only:
        keep = {va_key(x.split()[0]) for x in open(a.only) if re.match(r'\s*0x[0-9A-Fa-f]+', x)}
        todo = [v for v in todo if v in keep]
    tally = collections.Counter()
    saved = json.load(open(LAYOUT)) if os.path.exists(LAYOUT) else {}
    layout, proof = saved.get('offsets', {}), saved.get('seen_in', {})
    for va in todo:
        d = os.path.join(WORK, short(va)) if a.va else os.path.join('/tmp', 'codex_auto', short(va))
        os.makedirs(d, exist_ok=True)
        try:
            src, gaps, res, pads = draft(va, img, idx, pairs, names, sizes, d, layout)
        except Exception as e:      # a body the converter does not understand: report, move on
            if a.va:
                raise
            src, gaps, res = None, ['converter: %s' % e], None
        if not src or res is None:
            tally['no draft'] += 1
            print('%s  no draft: %s' % (va, (gaps or ['?'])[0]))
            continue
        st = res['status']
        if st == 'EQUAL':     # a scratch EQUAL shows these offsets are D2R's: later drafts start from them
            _, _, fields = convert(va, img, idx, pairs, names, sizes, pads)
            for (n, f), off in probe(src, fields).items():
                layout.setdefault(n, {})[f] = off
                proof.setdefault('%s.%s' % (n, f), va)
            json.dump(dict(note='D2R x64 struct member offsets seen in scratch-EQUAL drafts of converted Codex bodies; '
                                'each member names the draft that showed it. A hint for drafts, not a verified header.',
                           offsets=layout, seen_in=proof), open(LAYOUT, 'w'), indent=1, sort_keys=True)
        tally[st] += 1
        print('%s %6d B  %-14s %s' % (va, sizes.get(va, 0), st, ((res.get('problems') if st == 'COMPILE_ERROR' else None) or gaps or res.get('problems') or [''])[0][:110]))
    print(dict(tally))


if __name__ == '__main__':
    import collections, csv, struct
    main()
