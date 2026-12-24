#!/usr/bin/env python3
"""Write work/<VA>/BRIEF.md (annotated disassembly) and, if absent, a starter work/<VA>/candidate.cpp.

  brief.py 0x14048FF00

The brief resolves every call and RIP-relative operand: callees by name (names.csv), imports, strings, and D2R
asserts decoded to the file and line Blizzard's source had (use them in #line directives). It lists the unwind
codes (which registers the prologue saves and how much stack it reserves) and up to three verified functions of
similar size. work/ is git-ignored: never commit a brief, it contains the game's code.
"""
import argparse, csv, json, os, re, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

try:
    import capstone
except ImportError:
    die('brief.py needs capstone: pip install capstone')

RETAIL_ASSERT = {0x14074FF70, 0x14074FB60, 0x1414E7F88}   # Source/Include/D2Assert.h: FOG_GetReturnAddress, FOG_DisplayHalt, exit
ASSERT_LAMBDA = bytes.fromhex('4889542410 4c89442418 4c894c2420')   # spills rdx, r8, r9: a '(...)' lambda
UNWIND_OPS = {0: 'push', 1: 'alloc_large', 2: 'alloc_small', 3: 'set_fpreg', 4: 'save_nonvol', 5: 'save_nonvol_far',
              8: 'save_xmm128', 9: 'save_xmm128_far', 10: 'push_machframe'}
REGS = ['rax', 'rcx', 'rdx', 'rbx', 'rsp', 'rbp', 'rsi', 'rdi', 'r8', 'r9', 'r10', 'r11', 'r12', 'r13', 'r14', 'r15']


def load_names():
    out = {}
    with open(os.path.join(ROOT, 'names.csv')) as f:
        for r in csv.DictReader(f):
            out[int(r['address'], 16)] = r
    return out


def table_start(img, va, size):
    """Where the function's jump tables start: MSVC puts them behind the code, inside the function's range, and reads
    them as [image base + index*4 + rva] (or *1 for the byte table in front). va + size when there are none."""
    end = va + size
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True
    for ins in md.disasm(img.read(va - BASE, size), va):
        if ins.address >= end:
            break
        for op in ins.operands:
            if op.type == capstone.x86.X86_OP_MEM and op.mem.base and op.mem.base != capstone.x86.X86_REG_RIP and \
                    ins.address < BASE + op.mem.disp < end:
                end = BASE + op.mem.disp
    return end


def assert_site(img, lam):
    """If lam is a D2_ASSERT lambda, return (file, line)."""
    if img.read(lam - BASE, 15) != ASSERT_LAMBDA:
        return None
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    for i in md.disasm(img.read(lam - BASE, 40), lam):
        if i.mnemonic == 'lea' and 'rip +' in i.op_str:
            site = i.address + i.size + int(i.op_str.split('rip + ')[1].rstrip(']'), 16)
            try:
                f, line = struct.unpack('<QI', img.read(site - BASE, 12))
                return img.cstr(f - BASE), line
            except ValueError:
                continue   # this lea is not the site record (a lambda with other statics); try the next
    return None


def unwind_codes(img, rva):
    pd = img.unwind(rva)
    if not pd:
        return ['leaf function: no unwind entry (no stack frame, saves no registers)']
    u = pd[2]
    hdr = img.read(u, 4)
    flags, prolog, n, frame = hdr[0] >> 3, hdr[1], hdr[2], hdr[3]
    codes = img.read(u + 4, n * 2)
    out = ['prologue %d bytes; flags %s' % (prolog, {0: 'none', 1: 'exception handler', 2: 'termination handler',
                                                        3: 'both handlers', 4: 'chained'}.get(flags, flags))]
    i = 0
    while i < n:
        off, b = codes[2 * i], codes[2 * i + 1]
        op, info = b & 15, b >> 4
        if op == 0:
            out.append('  +%d push %s' % (off, REGS[info])); i += 1
        elif op == 2:
            out.append('  +%d sub rsp, %#x' % (off, info * 8 + 8)); i += 1
        elif op == 1:
            size = struct.unpack('<H', codes[2 * i + 2:2 * i + 4])[0] * 8 if info == 0 else struct.unpack('<I', codes[2 * i + 2:2 * i + 6])[0]
            out.append('  +%d sub rsp, %#x' % (off, size)); i += 2 if info == 0 else 3
        elif op == 4:
            out.append('  +%d save %s at [rsp+%#x]' % (off, REGS[info], struct.unpack('<H', codes[2 * i + 2:2 * i + 4])[0] * 8)); i += 2
        elif op == 8:
            out.append('  +%d save xmm%d at [rsp+%#x]' % (off, info, struct.unpack('<H', codes[2 * i + 2:2 * i + 4])[0] * 16)); i += 2
        else:
            out.append('  +%d %s' % (off, UNWIND_OPS.get(op, op))); i += 1 + (op in (5, 9))
    if flags & 3:
        h = BASE + struct.unpack('<I', img.read(u + 4 + ((n + 1) & ~1) * 2, 4))[0]
        known = {int(v, 16): k for k, v in CFG.get('known_symbols', {}).items()}
        name = known.get(h, '')
        if name == '__GSHandlerCheck':
            out.append('handler __GSHandlerCheck: the stack cookie (/GS), handled automatically')
        elif name in ('__CxxFrameHandler4', '__GSHandlerCheck_EH4'):
            data = u + 4 + ((n + 1) & ~1) * 2 + 4
            hd = img.read(struct.unpack('<I', img.read(data, 4))[0], 1)[0]
            model = 'eh:sc' if hd & 32 else 'eh:a'
            out.append('handler %s: C++ exception handling. Its tables say: built with %s, %s%s%s. Declare `// iblis: %s` '
                       '(match.py compares the EH tables and every catch/unwind funclet with the code)%s. A callee the '
                       'original treats as unable to throw (the tables start later than ours) is declared noexcept '
                       '(docs/MATCHING_LESSONS.md)'
                       % (name, '/EHs' if hd & 32 else '/EHa (asynchronous: the EHs flag is clear)',
                          'noexcept' if hd & 64 else 'not noexcept', ', a try block' if hd & 16 else '',
                          ', an unwind map' if hd & 8 else '', model,
                          '; the function is noexcept (a destructor already is; declare any other one noexcept)' if hd & 64
                          else '; do not declare it noexcept'))
        elif name in ('__CxxFrameHandler3', '__GSHandlerCheck_EH'):
            out.append('handler %s: C++ exception handling with __CxxFrameHandler3 tables, which this compiler does not '
                       'make (its /EH emits __CxxFrameHandler4): prebuilt third-party code. Release it with that reason '
                       'and say so in your notes' % name)
        elif name == '__GSHandlerCheck_SEH':
            out.append('handler __GSHandlerCheck_SEH: structured exception handling (__try/__except) with the stack '
                       'cookie; write the __try block, the flags allow it')
        else:
            out.append('handler %#x (%s): not one the project knows yet; say which in your notes, and release the function '
                       'if you cannot match it' % (h, name or 'no name in build/config.json known_symbols'))
    return out


CODEX = os.path.expanduser(os.environ.get('IBLIS_CODEX', '~/refs/Iblis-Codex'))


def codex_text(cfile, caddr):
    """The source of the Codex function marked '// 0x<caddr>' in cfile, or None."""
    path = os.path.join(CODEX, cfile)
    if not os.path.exists(path):
        return None
    lines = open(path, errors='replace').read().splitlines()
    for i, line in enumerate(lines):
        if re.match(r'^//\s*0x0*%X\s*$' % caddr, line, re.I):
            depth, started, body = 0, False, [line]
            for line2 in lines[i + 1:]:
                body.append(line2)
                code = re.sub(r'//.*|"(?:\\.|[^"\\])*"', '', line2)
                depth += code.count('{') - code.count('}')
                started = started or '{' in code
                if started and depth <= 0:
                    return '\n'.join(body)
    return None


def codex_reference(va, row, size):
    """Markdown lines pointing at Iblis-Codex's 1.14d version of this function, best evidence first."""
    if not os.path.isdir(os.path.join(CODEX, 'Source')):
        return ['## Iblis-Codex reference', '',
                'No Iblis-Codex checkout at %s (setup.py clones it): its byte-verified 1.14d sources are the best '
                'starting point for most functions.' % CODEX, '']
    pairs = {}
    pp = os.path.join(ROOT, 'build', 'codex_pairs.json')
    if os.path.exists(pp):
        pairs = {p['va']: p for p in json.load(open(pp))['pairs']}
    d2r_of = {p['codex']: p['va'] for p in pairs.values()}
    units = json.load(open(os.path.join(CODEX, 'build', 'units.json')))['units']
    cnames = {int(r['address'], 16): r for r in csv.DictReader(open(os.path.join(CODEX, 'names.csv')))}
    where = {int(f['va'], 16): (u['file'], f['length']) for u in units for f in u['functions']}
    out = ['## Iblis-Codex reference (1.14d, byte-verified x86)', '']
    hit = None
    p = pairs.get(va_key(va))
    if p:
        hit = (int(p['codex'], 16), 'paired by %s (%s confidence)' % (p['method'], p['confidence']))
    elif row.get('source') not in (None, '', 'placeholder'):
        want = row['name']
        for addr, r in cnames.items():
            if r['name'].split('@')[0].lstrip('?') == want:
                hit = (addr, 'same name')
                break
    guide = ['Fastest start: `python tools/codex_convert.py %s` converts this body mechanically (asserts, callees, '
             'globals, x64 struct layouts placed from the disassembly), tries it in scratch and leaves '
             '`work/<VA>/codex_draft.cpp`. Copy it to candidate.cpp if it is EQUAL; otherwise finish it by hand.' % va_key(va), '',
             'Adapting it: D2R is the same code recompiled for x64 with more asserts. Replace '
             '`D2_ASSERT(expr, line)` with `#line <line> "<file>"` from the Asserts section above plus '
             '`D2_ASSERT(expr)`; drop `__stdcall`/`__fastcall`; take struct offsets from the disassembly (pointers are '
             '8 bytes); declare callees with their D2R addresses (below, where known). Credit Codex in a comment.', '']
    if hit and hit[0] in where:
        addr, why = hit
        cfile, clen = where[addr]
        text = codex_text(cfile, addr)
        out += ['**%s** at 0x%08X in `%s` (%d bytes in 1.14d), %s.' % (cnames.get(addr, {}).get('name', '?'), addr, cfile, clen, why), '']
        if text:
            out += ['```cpp'] + text.splitlines()[:160] + ['```', '']
            calls = []
            for n in re.findall(r'\b([A-Za-z_]\w*)\s*\(', text.split('{', 1)[-1]):
                for caddr, r in cnames.items():
                    if r['name'].split('@')[0].lstrip('?') == n and '0x%08X' % caddr in d2r_of and n not in [c[0] for c in calls]:
                        calls.append((n, d2r_of['0x%08X' % caddr]))
            if calls:
                out += ['Callees already paired with a D2R address:', ''] + ['- `%s`: %s' % c for c in calls] + ['']
        return out + guide
    # no direct counterpart: list the functions of the Codex file with the same name, to pick from
    f = row.get('file') or ''
    if f:
        mod, base = f.split('/')[1].lower(), os.path.splitext(f.split('/')[-1])[0].lower()
        files = sorted({u['file'] for u in units if len(u['file'].split('/')) > 2 and u['file'].split('/')[1].lower() == mod
                        and re.sub(r'_[0-9a-f]{8}$', '', os.path.splitext(u['file'].split('/')[-1])[0].lower()) == base})
        if files:
            out += ['No direct counterpart found. The 1.14d version is probably one of the functions of %s. Pick it by '
                    'what it calls, its asserts and its shape, then read its source there:' % ', '.join('`%s`' % x for x in files), '']
            import math
            cands = [fn for u in units if u['file'] in files for fn in u['functions']
                     if '0x%08X' % int(fn['va'], 16) not in d2r_of]   # paired ones are someone else's twin
            # x64 code runs about 1.4x the x86 size, plus asserts: nearest sizes first
            cands.sort(key=lambda fn: abs(math.log(max(fn['length'], 1) * 1.4 / max(size, 1))))
            for fn in cands[:40]:
                addr = int(fn['va'], 16)
                out.append('- 0x%08X %4d B  %s' % (addr, fn['length'], cnames.get(addr, {}).get('name', fn.get('name', '?'))))
            if len(cands) > 40:
                out.append('- ... %d more, ordered by how close their size is (x86 size x 1.4 vs this function\'s %d bytes)' % (len(cands) - 40, size))
            return out + [''] + guide
    return out + ['No Codex counterpart is known and the source file has no 1.14d twin (D2R-only code, or the file '
                  'is not identified yet). Work from the disassembly and D2MOO.', '']


def unpaired_candidates(vk, db):
    """Verified 93847 sources no function here is paired with (refs/d2r93847/unpaired/) that call mostly the same
    functions this one calls: one of them may be this function's 93847 version."""
    from workqueue import callgraph
    mine = set(callgraph().get(vk, []))
    if len(mine) < 2:
        return []
    funcs = functions()
    hits = []
    for u in db.get('unpaired', []):
        theirs = {v for v in u.get('uses_here', []) if v in funcs}
        shared = len(mine & theirs)
        if shared >= 3 and shared >= 0.6 * len(theirs) and shared >= 0.4 * len(mine):
            hits.append((shared / len(mine | theirs), shared, len(theirs), u))
    if not hits:
        return []
    hits.sort(key=lambda h: -h[0])
    out = ['## D2R 93847 (patch 3.3)', '',
           'No 93847 function is paired with this one, but these verified 93847 sources call mostly the same functions '
           '(a hint, not a pair: read one against the disassembly before using it):', '']
    for score, shared, n, u in hits[:3]:
        out.append('- `%s`%s%s: calls %d of the %d functions this one calls (of its %d known here)'
                   % (u['source'], ' `%s`' % u['name'] if u.get('name') else '', ' (%s)' % u['file'] if u.get('file') else '',
                      shared, len(mine), n))
    return out + ['']


def d2r93847_section(vk):
    """What D2R build 93847 (patch 3.3) shows of this function, from build/d2r93847.json (tools/d2r93847_pairs.py)."""
    p = os.path.join(ROOT, 'build', 'd2r93847.json')
    if not os.path.exists(p):
        return []
    db = json.load(open(p))
    q = next((r for r in db['pairs'] if r['va'] == vk), None)
    if not q:
        return unpaired_candidates(vk, db)
    trust = {'exact': 'exact: the two builds have the same code here, so a source that matched 93847 should match this '
                      'build once its addresses are this build\'s',
             'high': 'high: the call graph pins it',
             'medium': 'medium: a hint; check it against the disassembly before relying on it'}[q['confidence']]
    out = ['## D2R 93847 (patch 3.3)', '',
           'This function is %s in build 93847 (paired by %s; %s).' % (q['va93847'], q['method'], trust), '']
    if q.get('name'):
        out += ['- name there: `%s` (%s%s)' % (q['name'], q.get('name_source', ''),
                                              ', ' + q['name_evidence'] if q.get('name_evidence') else '')]
    if q.get('file'):
        out += ['- source file there: %s%s' % (q['file'], ' (%s)' % q['module'] if q.get('module') else '')]
    if q.get('codex'):
        c = q['codex']
        out += ['- its Iblis-Codex pair: %s %s in %s (%s)' % (c['va'], c['name'], c['file'], c['method'])]
    if q.get('note'):
        out += ['- what was learned there: ' + q['note'].replace('\n', ' ')]
    if q.get('source93847'):
        out += ['', '**93847 has a verified source for it:** `%s`. `python tools/port93847.py %s` turns it into '
                '`work/%s/port93847_draft.cpp` for this build (addresses moved to this build, asserts made retail); '
                'read the draft, then match it.' % (q['source93847'], vk, short(vk))]
    elif q.get('verified93847'):
        out += ['', '93847 verified this function too; this build already has it.']
    return out + ['']


def r91923_section(vk):
    def table(n):
        p = os.path.join(ROOT, 'build', n)
        return json.load(open(p)) if os.path.exists(p) else {}
    e, old = table('debug91923.json').get('debug', {}).get(vk), table('r95032.json')
    out = []
    if e:
        out += ['## What the Debug build says', '', 'A good hint, right about nine times in ten:', '']
        out += ['- name: `%s`' % e['name']] if e.get('name') else []
        out += ['- at %s in the Debug program: `python tools/debugdis.py %s` prints it, with nothing inlined' % (e['at'], vk)] if e.get('at') else []
        out += ['- source file: %s' % e['file']] if e.get('file') else []
        out += ['- its asserts, with Blizzard\'s own names:'] if e.get('asserts') else []
        out += ['  - line %d: `%s`' % (n, x) for n, x in e.get('asserts', [])] + ['']
    if vk in old.get('changed', {}):
        out += ['Build 95032 has another version of this function (%s there). If that one was solved, `candidate.cpp` starts from it.'
                % old['changed'][vk], '']
    return out


def w3r_section(vk):
    p = os.path.join(ROOT, 'build', 'w3r_names.json')
    f = json.load(open(p))['functions'].get(vk) if os.path.exists(p) else None
    if not f:
        return []
    return ['## The same code in Warcraft III: Reforged', '',
            'Its symbol file names this function (build/w3r_names.json). The spelling is Blizzard\'s; short functions are equal in '
            'many classes, so check that the class fits:', ''] + ['- `%s`' % x['name'] for x in f] + ['']


def call_graph_section(vk):
    """Callees with their state (verified ones with the path to their source) and how many open callers wait on this
    function (build/callgraph.json; the queue hands out callees before callers)."""
    from workqueue import callgraph, call_standing, NOT_TARGETS
    cg = callgraph()
    if not cg:
        return []
    funcs, st = functions(), queue_state()
    unresolved, waiting = call_standing(funcs, st)
    out = ['## Call graph', '']
    rows = []
    for c in cg.get(vk, []):
        s = st.get(c, (None,))[0]
        f = funcs.get(c, {})
        if f.get('state') in NOT_TARGETS:
            rows.append('- %s %s: %s, not a target' % (c, f.get('name') or '', f.get('state')))
        elif s in ('matched', 'submitted'):
            rows.append('- %s %s: %s, source in queue/%s/%s/candidate.cpp' % (c, f.get('name') or '', s, s, short(c)))
        else:
            rows.append('- %s %s: open%s' % (c, f.get('name') or '', ' (claimed)' if s == 'claimed' else ''))
    if rows:
        out += ['Direct callees (calls and tail calls). Copy a verified callee\'s declaration from its source; where '
                'the original has no call but the logic needs one, LTCG inlined it: define it `inline` in your unit '
                'with that verified body.', ''] + rows + ['']
    else:
        out += ['No direct calls to other functions.', '']
    n = waiting.get(vk, 0)
    if n:
        out += ['%d open function(s) call this one directly; more may have it inlined. Matching it unblocks them.' % n, '']
    if unresolved.get(vk, 0):
        out += ['%d callee(s) above are still open: if one was inlined here, its body is still unknown. Say so in your '
                'release reason if that is what stops you.' % unresolved[vk], '']
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('va')
    a = ap.parse_args()
    va = int(va_key(a.va), 16)
    img = Image(settings()['image'])
    names = load_names()
    funcs = functions()
    me = funcs.get(va_key(va))
    if not me:
        die('%s is not a function start in build/functions.json' % va_key(va))
    row = names.get(va, {})
    size = me['size']
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    lines, callees, globals_, asserts, strings, imports, redirected = [], {}, {}, [], {}, {}, []

    def label(t):
        r = names.get(t)
        return r['name'] if r else None

    hp = os.path.join(ROOT, 'build', 'address_hints.json')
    others = json.load(open(hp))['hints'] if os.path.exists(hp) else {}     # what other projects found (tools/address_hints.py)

    def hint(t):
        r = names.get(t)
        if r and r.get('note'):
            return ' (hint: %s)' % r['note'][:70]
        o = others.get(va_key(t))
        return (' (mxl2012-d2r: %s)' % o['hint'][:70]) if o else ''

    patched = {}
    for lo, hi, rec in patches_in(va, va + size):
        for x in range(lo, hi):
            patched[x] = rec
    patch_notes = {'entry_hook': 'D2RLoader: entry overwritten by a jump to D2RCore %s; rebuild these bytes from the Frame codes',
                   'call_redirect': 'D2RLoader: call redirected to D2RCore %s; the original callee is unknown',
                   'inline_patch': 'D2RLoader: instruction replaced by a jump to a code cave%s; write the original instruction',
                   'prefix_nop': 'D2RLoader (suspected): a 16-bit prefix replaced by nop%s; the original was 16-bit here',
                   'widen_movzx': 'D2RLoader (suspected): movzx/movsx r32, r16 replaced by mov + nop%s; the original extended a 16-bit value',
                   'prefix_shift': 'D2RLoader (suspected): a 16-bit op with its 66 prefix dropped, moved up a byte, nop after%s; the original may be 16-bit here',
                   'import_call': 'D2RLoader: call replaced by a call through a D2RCore import slot %s; the original callee is unknown'}
    code_end = table_start(img, va, size)
    for ins in md.disasm(img.read(va - BASE, code_end - va), va):
        note = ''
        tgt = None
        rec = next((patched[x] for x in range(ins.address, ins.address + ins.size) if x in patched), None)
        if rec:
            lines.append('%016X  %-36s ; %s' % (ins.address, (ins.mnemonic + ' ' + ins.op_str),
                         patch_notes.get(rec['kind'], 'D2RLoader: ' + rec['kind'] + '%s') % (rec.get('replaced_by') or '')))
            if rec['kind'] == 'call_redirect':
                redirected.append(rec)
            continue
        if 'rip +' in ins.op_str or 'rip -' in ins.op_str:
            sign = 1 if 'rip +' in ins.op_str else -1
            disp = int(ins.op_str.split('rip %s ' % ('+' if sign > 0 else '-'))[1].split(']')[0], 16) * sign
            tgt = ins.address + ins.size + disp
        elif ins.mnemonic in ('call', 'jmp') and ins.op_str.startswith('0x'):
            tgt = int(ins.op_str, 16)
        if tgt is not None:
            sec = img.section(tgt - BASE)
            imp = img.imports().get(tgt - BASE)
            if imp:
                if imp == '?!?':
                    imp = 'unnamed import slot'
                elif imp.startswith('?!'):
                    imp = imp[2:]
                note = 'import ' + imp
                imports[tgt] = imp
            elif ins.mnemonic in ('call', 'jmp') and sec is None:
                note = 'not an address in the image: data read as code'
            elif ins.mnemonic in ('call', 'jmp') and not (va <= tgt < va + size):
                site = assert_site(img, tgt)
                if site:
                    note = 'D2_ASSERT lambda: %s line %d' % site
                    asserts.append((ins.address, tgt) + site)
                else:
                    nm = label(tgt) or 'sub_%016X' % tgt
                    if names.get(tgt, {}).get('source') in ('runtime', 'library'):
                        note = ('tail call ' if ins.mnemonic == 'jmp' else '') + 'runtime ' + nm + ' (no marker needed)'
                    else:
                        note = ('tail call ' if ins.mnemonic == 'jmp' else '') + nm + hint(tgt)
                        callees[tgt] = nm
            elif sec in ('.rdata', '.data') and ins.mnemonic in ('lea', 'mov', 'movsd', 'movss', 'movups', 'movaps',
                                                                'cmp', 'add', 'sub', 'and', 'or', 'xor', 'inc', 'dec', 'test',
                                                                'movzx', 'movsx', 'movsxd', 'call', 'jmp'):
                s = img.cstr(tgt - BASE, 120)
                if ins.mnemonic == 'lea' and sec == '.rdata' and len(s) >= 2 and all(32 <= ord(ch) < 127 for ch in s):
                    note = 'string "%s"' % s[:80]
                    strings[tgt] = s
                elif sec == '.rdata' and ins.mnemonic.endswith(('ss', 'sd')) and ins.mnemonic not in ('movss', 'movsd') or \
                        sec == '.rdata' and ins.mnemonic in ('movss', 'movsd') and 'xmm' in ins.op_str:
                    # a float or double constant: the compiler's own __real@ literal, no marker needed
                    raw = img.read(tgt - BASE, 8)
                    val = struct.unpack('<f', raw[:4])[0] if ins.mnemonic.endswith('ss') else struct.unpack('<d', raw)[0]
                    note = 'constant %r (write it as a literal)' % val
                else:
                    nm = label(tgt) or 'g_%016X' % tgt
                    note = '%s %s' % (sec, nm)
                    globals_[tgt] = (nm, sec)
        lines.append('%016X  %-36s %s' % (ins.address, (ins.mnemonic + ' ' + ins.op_str), ('; ' + note) if note else ''))

    if code_end < va + size:
        lines.append('%016X  %d bytes of jump tables (data, not code)' % (code_end, va + size - code_end))

    # similar verified functions to learn from
    examples = []
    for state, info in queue_state().values():
        if state == 'matched' and info.get('va'):
            examples.append((abs(funcs.get(info['va'], {}).get('size', 0) - size), info['va'], info.get('target')))
    examples.sort()

    d = os.path.join(WORK, short(va))
    os.makedirs(d, exist_ok=True)
    out = ['# %s  %s' % (va_key(va), row.get('name', '')), '',
           '| | |', '|---|---|',
           '| size | %d bytes |' % size,
           '| file | %s |' % (row.get('file') or 'unknown'),
           '| module | %s |' % (row.get('module') or 'unknown'),
           '| name source | %s |' % row.get('source', 'placeholder')] + \
          (['| hint | %s |' % row['note'].replace('|', '/')] if row.get('note') else []) + \
          (['| other projects | %s (%s%s; a hint, not a name) |' % (
              others[va_key(va)]['hint'].replace('|', '/'), others[va_key(va)]['source'],
              ', ' + others[va_key(va)]['confidence'] if others[va_key(va)]['confidence'] else '')]
           if va_key(va) in others else []) + ['',
           '## Frame', ''] + ['    ' + l for l in unwind_codes(img, va - BASE)] + ['', '## Disassembly', '', '```'] + lines + ['```', '']
    recs = {r[2]['va']: r[2] for r in patches_in(va, va + size)}
    if recs:
        out += ['## Changed by D2RLoader', '',
                'match.py does not compare these bytes: your compiled bytes there become the restored original. '
                'Everything else must still be equal. A redirected call needs a declared callee but no marker '
                '(its original address is unknown): name it after the D2RCore replacement, e.g. sub_<VA>_Unknown.', '']
        out += ['- %s %s, %d bytes%s' % (r['va'], r['kind'], r['length'], (' (D2RCore ' + r['replaced_by'] + ')') if r.get('replaced_by') else '')
                for r in recs.values()] + ['']
    if asserts:
        out += ['## Asserts', '', 'Put `#line <line> "<file>"` on the line before each `D2_ASSERT` (see Source/Include/D2Assert.h).', '']
        out += ['- at %016X: `#line %d "%s"`' % (at, line, f.replace('\\', '\\\\')) for at, lam, f, line in asserts] + ['']
    if callees or globals_ or imports:
        out += ['## References', '']
        out += ['- %016X  %s' % (t, n) for t, n in sorted(callees.items())]
        out += ['- %016X  %s (%s)' % (t, n, s) for t, (n, s) in sorted(globals_.items())]
        out += ['- %016X  %s' % (t, n) for t, n in sorted(imports.items())] + ['']
        if any(n == 'unnamed import slot' for n in imports.values()):
            out += ['An unnamed import slot: no file says which Windows or runtime function it is (build/imports.json). '
                    'Work it out from what the call does (its arguments, what is done with the result, the Iblis-Codex '
                    'body) and call it by name, declared as an import (`__declspec(dllimport)`); when your function '
                    'verifies, that name is recorded for the slot for everyone.', '']
    out += call_graph_section(va_key(va))
    hist_p = os.path.join(ROOT, 'queue', 'attempted', short(va), 'history.json')
    if os.path.exists(hist_p):
        h = read_history(hist_p)
        out += ['## Earlier attempts', '', '%d agent(s) tried this and released it; see ATTEMPTS.md in this folder.' % len(h), '']
    if RETAIL_ASSERT & set(callees):
        out += ['## Asserts', '', 'The calls to FOG_GetReturnAddress, FOG_DisplayHalt and exit are the retail '
                '`D2_ASSERT(expr)` (Source/Include/D2Assert.h): include it and write the assert, not the calls.', '']
    out += d2r93847_section(va_key(va))
    out += r91923_section(va_key(va))
    out += w3r_section(va_key(va))
    out += codex_reference(va, row, size)
    if examples:
        out += ['## Verified functions of similar size', '']
        out += ['- %s %s: queue/matched/%s/candidate.cpp' % (v, t, short(v)) for _, v, t in examples[:3]] + ['']
    open(os.path.join(d, 'BRIEF.md'), 'w').write('\n'.join(out))

    cand = os.path.join(d, 'candidate.cpp')
    adir = os.path.join(ROOT, 'queue', 'attempted', short(va))
    if os.path.isdir(adir):
        # other agents attempted this function and released it: start from the closest source anyone reached, with
        # everything they recorded in ATTEMPTS.md
        hist = read_history(os.path.join(adir, 'history.json'))
        notes = open(os.path.join(adir, 'NOTES.md')).read() if os.path.exists(os.path.join(adir, 'NOTES.md')) else ''
        best = os.path.join(adir, 'best.cpp')
        txt = ['# Earlier attempts at %s' % va_key(va), '',
               '%d agent(s) attempted this function and released it. %s' % (
                   len(hist), 'candidate.cpp starts from the closest source so far (queue/attempted/%s/best.cpp).'
                   % short(va) if os.path.exists(best) else 'None left a source.'), '',
               'Read their reasons before you start: do not repeat what they tried; try what they did not.', '']
        for h in hist:
            txt += ['- **%s** (%s), released %s: %d compile(s), best %s. %s' % (
                h.get('chat'), h.get('contributor'), h.get('released', ''), h.get('compiles', 0),
                'not compiled' if h.get('distance') is None else '%s differing' % h['distance'], h.get('reason', '')),
                    '  last compare: %s' % h['last_problem'] if h.get('last_problem') else '']
        if notes.strip():
            txt += ['', '## Their notes', '', notes.strip()]
        open(os.path.join(d, 'ATTEMPTS.md'), 'w').write('\n'.join(t for t in txt if t is not None) + '\n')
        if not os.path.exists(cand) and os.path.exists(best):
            shutil.copyfile(best, cand)
    matched = os.path.join(ROOT, 'queue', 'matched', short(va), 'candidate.cpp')
    if not os.path.exists(cand) and os.path.exists(matched):
        # a rework (claim.py --rework) starts from the verified source
        shutil.copyfile(matched, cand)
        open(os.path.join(d, 'REWORK.md'), 'w').write(
            '# Reworking %s\n\nThis function is verified; candidate.cpp is its verified source. Change it toward the '
            'original form, match and submit as usual. If the verifier rejects the new source, the verified one stays.\n'
            % va_key(va))
    if not os.path.exists(cand):
        name = row.get('name') or 'sub_%016X' % va
        name = name if name.replace('_', 'a').isalnum() else 'sub_%016X' % va
        src = ['// %s  %s' % (va_key(va), row.get('file') or '(starter written by tools/brief.py)'), '']
        retail_assert = RETAIL_ASSERT & set(callees)
        if asserts or retail_assert:
            src += ['#include "D2Assert.h"', '']
        for t in retail_assert:
            callees.pop(t, None)
        src += ['// Declare every callee and global with a trailing marker; fix the signatures.']
        for t, n in sorted(callees.items()):
            src.append('void %s();   // 0x%016X' % (n if n.replace('_', 'a').isalnum() else 'sub_%016X' % t, t))
        for t, (n, s) in sorted(globals_.items()):
            src.append('extern int %s;   // 0x%016X' % (n if n.replace('_', 'a').isalnum() else 'g_%016X' % t, t))
        src += ['', '// 0x%016X' % va, 'void %s()' % name, '{']
        for at, lam, f, line in asserts:
            src += ['#line %d "%s"' % (line, f.replace('\\', '\\\\')), '    D2_ASSERT(/* condition */ true);']
        src += ['}', '']
        open(cand, 'w').write('\n'.join(src))
    print('wrote %s%s' % (os.path.relpath(os.path.join(d, 'BRIEF.md'), ROOT),
                          '' if os.path.getsize(cand) and os.path.getmtime(cand) < os.path.getmtime(os.path.join(d, 'BRIEF.md')) - 1
                          else ' and ' + os.path.relpath(cand, ROOT)))


if __name__ == '__main__':
    main()
