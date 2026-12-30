# review.py ROOT OUT [VA ...] : compile every submission once (4 at a time), add the source checks of verifier.md section 5, write OUT (json). Records nothing.
import sys, os, re, json, hashlib, shutil, tempfile, multiprocessing, time
root, OUT = sys.argv[1], sys.argv[2]; tools = os.path.join(root, 'tools'); sys.path.insert(0, tools); os.chdir(root)
from common import *
import match, ltcg
sub = os.path.join(root, 'queue', 'submitted'); img = Image(settings()['image'])
_made = []; _i, _r = match.Comparer.__init__, match.Comparer.reference
def _ci(self, *a, **k): _made.append(self); self.seen_at = {}; _i(self, *a, **k)
def _cr(self, sym, S, addend, where):
    if self.obj.defined(sym) and not self.is_section_sym(sym): self.seen_at.setdefault((sym['idx'], sym['name']), {}).setdefault(S, where)
    return _r(self, sym, S, addend, where)
match.Comparer.__init__, match.Comparer.reference = _ci, _cr
STATE = {int(x[0], 16): x[2] for x in json.load(open('build/functions.json'))['functions']}
WARN = re.compile(r'candidate\.cpp\((\d+)\).*?warning ((?:C4700|C4701|C4703|C4189|C4101|C4702|C4715|C4716|C4172): .*)')
def text(e): return open(os.path.join(sub, e, 'candidate.cpp'), errors='replace').read()
def nocomment(s): return re.sub(r'/\*.*?\*/', '', re.sub(r'//.*', '', s), flags=re.S)
SELF = re.compile(r'(?<![\w.>:])(\*?\(?[A-Za-z_][\w.\[\]]*(?:->[\w.\[\]]+)*\)?)\s*=\s*\1\s*[;,)]')
def source_flags(s):
    c, out = nocomment(s), []
    for name, rx in (('barrier', r'_(?:ReadWrite|Read|Write)Barrier|atomic_signal_fence|atomic_thread_fence|_mm_[ml]?s?fence|__faststorefence|MemoryBarrier'), ('volatile', r'\bvolatile\b|__iso_volatile'),
                     ('atomic', r'std::atomic|\batomic<'), ('restrict', r'\b__restrict\b|declspec\(\s*restrict'), ('noalias', r'\bnoalias\b'), ('assume', r'\b__assume\b'),
                     ('pragma', r'#\s*pragma\s+(?!once|pack|warning)'), ('emptyloop', r'for\s*\([^;]*;[^;]*;[^)]*\)\s*(?:\{\s*\}|;)|VanishingLoop|while\s*\([^)]*\)\s*(?:\{\s*\}|;)(?!\s*while)')):
        n = [i + 1 for i, l in enumerate(re.sub(r'//.*', '', s).split('\n')) if re.search(rx, l)]
        if n: out.append([name, n[:12]])
    if SELF.search(c): out.append(['selfstore', SELF.search(c).group(0)])
    return out
def check(e):
    t = tempfile.mkdtemp(dir='/home/claude/chk'); p = os.path.join(t, 'candidate.cpp'); d = open(os.path.join(sub, e, 'candidate.cpp'), 'rb').read(); open(p, 'wb').write(d)
    o = dict(sha=hashlib.sha256(d).hexdigest(), state=STATE.get(int(e, 16)))
    try:
        _made.clear(); r = match.run_verifier(va_key(e), p, img); o['r'] = {k: v for k, v in r.items()}
        if r['status'] == 'EQUAL' and _made:
            two = ['%s: %s' % (n[:70], ', '.join('%#x at %s' % x for x in sorted(a.items()))) for (_, n), a in _made[-1].seen_at.items() if len(a) > 1]
            if two: o['two'] = two
        if r['status'] == 'EQUAL':
            _, w = compile_unit(p, os.path.join(t, 'lint.obj'), ['/W4']); w = sorted(set(WARN.findall(w)))
            if w: o['warn'] = ['line %s: %s' % (l, x.strip()[:160]) for l, x in w]
        un = ltcg.unreviewed(r.get('ltcg') or [])
        if un: o['unrev'] = ['%s:%s' % x for x in un]
    except Exception as x: o['error'] = repr(x)[:400]
    o['flags'] = source_flags(d.decode('utf8', 'replace')); shutil.rmtree(t, ignore_errors=True); return e, o
if __name__ == '__main__':
    todo = sys.argv[3:] or sorted((e for e in os.listdir(sub) if os.path.isdir(os.path.join(sub, e))), key=lambda e: int(e, 16))
    done = json.load(open(OUT)) if os.path.exists(OUT) else {}
    todo = [e for e in todo if done.get(e, {}).get('sha') != hashlib.sha256(open(os.path.join(sub, e, 'candidate.cpp'), 'rb').read()).hexdigest()]; t0 = time.time()
    with multiprocessing.get_context('fork').Pool(int(os.environ.get('J', '4'))) as pool:
        for n, (e, o) in enumerate(pool.imap_unordered(check, todo)):
            done[e] = o
            if n % 25 == 24: json.dump(done, open(OUT + '.tmp', 'w')); os.replace(OUT + '.tmp', OUT); print(n + 1, '%.0fs' % (time.time() - t0), flush=True)
    json.dump(done, open(OUT + '.tmp', 'w')); os.replace(OUT + '.tmp', OUT); print('done', len(todo), '%.0fs' % (time.time() - t0))
