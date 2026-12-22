#!/usr/bin/env python3
"""Hill-climb near misses: python3 contrib/climb.py <VA list file | VA> <results.jsonl> [families] [rewrites a round]

contrib/automut.py tries single rewrites (or pairs) and keeps a hit; many released sources need three or four facts, and each one alone
only brings the code closer. This applies every rewrite of the chosen families to a function's closest source
(queue/attempted/<VA>/best.cpp), compiles them, keeps the one whose instructions differ least from the image, and starts again from it,
until nothing improves (at most 8 rounds). The distance is the number of instructions that differ, with rip displacements and branch
targets left out, plus 0.5 when the size differs; 0 still has to pass tools/match.py (a jump may go to the wrong twin of a block).

Families (default all, comma separated):
  noalias   __declspec(noalias) on each callee, then on all        statics   extern T g_X as static, one by one, then all
  restrict  __restrict on parameters and pointer locals            finline   inline <-> __forceinline, one by one, then all
  std17     // iblis: std:c++17                                     volat     one read or store through a volatile lvalue
  barrier   _ReadWriteBarrier() after one statement                auto      contrib/automut.py's rewrites (MSET picks its sets)

Each function's result is a line in <results.jsonl>: va, base, best, how (the steps), src. JOBS=<processes> (4).
It claims nothing and reads only: read the release notes, claim the hit (claim.py --va), check that its meaning is unchanged, label a
volatile access, barrier, noalias, __restrict or one-member struct `// non-original: ...`, take the verified tree's names, then match.py
and submit.py as usual. Functions that aren't targets (middleware, protected, missing) are skipped.
"""
import difflib, json, multiprocessing as mp, os, re, shutil, sys, tempfile
if __name__ == '__main__' and len(sys.argv) < 3: sys.exit(__doc__)
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.argv[1:3] = [os.path.abspath(a) if os.path.exists(a) or a.endswith('.jsonl') else a for a in sys.argv[1:3]]
sys.path[:0] = [R + '/tools', R + '/contrib']; os.chdir(R)
from common import *
import pgo, capstone
TMP = os.path.join(tempfile.gettempdir(), 'iblis_climb')
ALL = 'noalias,statics,restrict,finline,std17,volat,barrier,auto'
DECL = re.compile(r'^([ \t]*)(?!//|extern|virtual|static|typedef|return|friend|using|__declspec|inline|__forceinline|#)'
                  r'([\w:<>,\* &]+?[\*& ]+[\w:]+\([^;{}]*\)(?: const)?(?: noexcept)?;[ \t]*//[ \t]*0x[0-9A-Fa-f]{8,16})', re.M)
EXT = re.compile(r'^extern (?!"C")(?!__declspec)([^;{}\n(]*[\w\]]);([ \t]*//[ \t]*0x)', re.M)
READ = re.compile(r'^([ \t]+)((?:const )?(?:unsigned (?:int|char|short|long long)|int|long long|bool|char|short|float|[\w:]+\s*\*))\s*(\w+)'
                  r' = ((?:\w+(?:->|\.))*\w+);', re.M)
STORE = re.compile(r'^([ \t]+)((?:\w+(?:->|\.))+\w+) = ([^;=\n]+);', re.M)
_md = _img = _fn = _am = None


def each(s, ms, put, name, n):
    """One rewrite for each match, then all of them together."""
    def go(sel):
        t = s
        for m in reversed(sel): t = t[:m.start()] + put(m) + t[m.end():]
        return t
    out = [(name(m), go([m])) for m in ms[:n]]
    if len(ms) > 1: out.append((name(None), go(ms)))
    return out


def body(s, va):
    mk = [x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n', s, re.M) if int(x.group(1), 16) == va]
    return (mk[-1].end(), s.find('{', mk[-1].end())) if mk else (None, None)


def noalias(s, va):
    return each(s, list(DECL.finditer(s)), lambda m: m.group(1) + '__declspec(noalias) ' + m.group(2),
                lambda m: 'noalias ' + (re.sub(r'\(.*', '', m.group(2))[-50:] if m else 'all'), 14)


def statics(s, va):
    ms = [m for m in EXT.finditer(s) if '[]' not in m.group(1)]
    return each(s, ms, lambda m: 'static ' + m.group(0)[7:], lambda m: 'static ' + (m.group(1)[-40:] if m else 'all'), 10)


def restrict(s, va):
    a, b = body(s, va)
    if a is None: return []
    out = [('restrict parameter %d' % i, s[:a + m.start()] + '* __restrict ' + s[a + m.end():])
           for i, m in enumerate(re.finditer(r'\*\s*(?=\w+\s*[,)])', s[a:b]))]
    for m in list(re.finditer(r'^([ \t]+[\w:]+(?: const)?\s*\*)\s*(\w+)(?=\s*=)', s[b:], re.M))[:10]:
        out.append(('restrict local ' + m.group(2), s[:b + m.start()] + m.group(1) + ' __restrict ' + m.group(2) + s[b + m.end():]))
    return out


def finline(s, va):
    ms = list(re.finditer(r'\b(__forceinline|inline)\b', s))[:12]
    out = [('%s %d' % (m.group(1), i), s[:m.start()] + ('inline' if m.group(1) != 'inline' else '__forceinline') + s[m.end():]) for i, m in enumerate(ms)]
    if len(ms) > 1:
        out += [('forceinline all', re.sub(r'\binline\b', '__forceinline', s)), ('inline all', re.sub(r'\b__forceinline\b', 'inline', s))]
    return out


def std17(s, va):
    if 'lang:c' in s or re.search(r'^// iblis: std:c\+\+17', s, re.M): return []
    return [('c++17', '// iblis: std:c++17\n' + re.sub(r'^// iblis: std:.*\n', '', s, flags=re.M))]


def volat(s, va):
    out = []
    for m in list(READ.finditer(s))[:12]:
        t, e = m.group(2).strip(), m.group(4)
        if not re.match(r'\d|true$|false$|nullptr$|this$', e):
            out.append(('volatile read ' + m.group(3), s[:m.start()] + '%s%s %s = *(%s volatile*)&%s;' % (m.group(1), t, m.group(3), t, e) + s[m.end():]))
    for m in list(STORE.finditer(s))[:14]:
        out.append(('volatile store ' + m.group(2), s[:m.start()] + '%s*(decltype(%s) volatile*)&%s = %s;' % (m.group(1), m.group(2), m.group(2), m.group(3)) + s[m.end():]))
    return out


def barrier(s, va):
    a, b = body(s, va)
    if a is None or '<atomic>' in s: return []
    h = re.match(r'(?:[ \t]*//[^\n]*\n)*', s).end()
    pre = '' if '_ReadWriteBarrier' in s else 'extern "C" void _ReadWriteBarrier();\n#pragma intrinsic(_ReadWriteBarrier)\n'
    out = []
    for m in list(re.finditer(r';[ \t]*\n(?=([ \t]+)[^\s}])', s[b:]))[:25]:
        i = b + m.end(); t = s[:i] + m.group(1) + '_ReadWriteBarrier();\n' + s[i:]
        out.append(('barrier after line %d' % s.count('\n', 0, i), t[:h] + pre + t[h:]))
    return out


def auto(s, va):
    global _am
    if _am is None:
        a = sys.argv; sys.argv = ['automut.py', 'x', 'y']
        import automut
        sys.argv = a; _am = automut
    try: return _am.muts(s, va)
    except Exception: return []


def norm(code):
    r = []
    for i in _md.disasm(code, 0):
        t = i.mnemonic + ' ' + re.sub(r'rip( [+-] 0x[0-9a-f]+)?', 'rip', i.op_str)
        if i.mnemonic == 'call' and re.match(r'-?0x|\d', i.op_str): t = 'call X'
        elif (i.mnemonic[0] == 'j' and re.match(r'-?(0x|\d)', i.op_str)) or i.mnemonic == 'nop': t = i.mnemonic
        r.append(t)
    return r


def score(srcs, va):
    """Distance of each source: compiled together, 9999 when it doesn't compile."""
    global _md, _img, _fn
    if _img is None:
        _md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64); _img = Image(settings()['image']); _fn = functions()
    d = os.path.join(TMP, '%X' % va); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    size = _fn['0x%016X' % va]['size']; want = norm(_img.read(va - BASE, size)); fs = []
    for n, t in enumerate(srcs):
        fs.append(os.path.join(d, '%d.cpp' % n)); open(fs[-1], 'w').write(t)
    out = {f: 9999 for f in fs}
    try:
        for f, ob in compile_units(fs).items():
            if not ob: continue
            try:
                O = Obj(ob); defs, _ = markers(f); t = [k for k, v in defs.items() if va_key(v) == va_key('0x%X' % va)][0]
                s = ([x for x in O.functions() if undecorate_base(x['name']) == t] or
                     [x for x in O.functions() if undecorate_base(x['name']).split('::')[-1] == t.split('::')[-1]])[0]
                if pgo.interesting(O, s):
                    O2, _ = pgo.normalise(O, s)
                    if O2 is not None: O = O2; s = O.symbols[s['idx']]
                sec, x, y = O.extent(s); have = norm(sec['data'][x:y])
                out[f] = sum(max(b - a, e - c) for k, a, b, c, e in difflib.SequenceMatcher(None, have, want, autojunk=False).get_opcodes()
                             if k != 'equal') + (0 if y - x == size else 0.5)
            except Exception: pass
    except BaseException: pass          # common.error() exits on a source it won't take
    shutil.rmtree(d, ignore_errors=True)
    return [out[f] for f in fs]


def climb(a):
    v, fams, cap = a; va = int(v, 16)
    s = open('queue/attempted/%X/best.cpp' % va, encoding='utf-8', errors='replace').read()
    base = best = score([s], va)[0]; how = []
    for _ in range(8):
        c = [x for f in fams for x in globals()[f](s, va)][:cap]
        if best == 0 or not c: break
        r = score([t for _, t in c], va); i = min(range(len(r)), key=r.__getitem__)
        if r[i] >= best: break
        best = r[i]; how.append(c[i][0]); s = c[i][1]
    return {'va': '%X' % va, 'base': base, 'best': best, 'how': '; '.join(how), 'src': s if how else None}


if __name__ == '__main__':
    A = sys.argv; F = functions()
    todo = open(A[1]).read().split() if os.path.exists(A[1]) else [A[1]]
    fams = (A[3] if len(A) > 3 else ALL).split(','); cap = int(A[4]) if len(A) > 4 else 250
    todo = [v for v in todo if os.path.exists('queue/attempted/%X/best.cpp' % int(v, 16))
            and F['0x%016X' % int(v, 16)]['state'] not in ('middleware', 'protected', 'missing')]
    with mp.Pool(int(os.environ.get('JOBS', 4))) as p, open(A[2], 'a') as o:
        for r in p.imap_unordered(climb, [(v, fams, cap) for v in todo]):
            o.write(json.dumps(r) + '\n'); o.flush(); print(r['va'], r['base'], '->', r['best'], r['how'][:160], flush=True)
