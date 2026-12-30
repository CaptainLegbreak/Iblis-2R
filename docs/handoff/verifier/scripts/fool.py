# fool.py ROOT N VA=FILE ... : must all be refused: (a) N one-byte changes of the original (code, jump tables, unwind record), judged with that changed image everywhere; (b) N one-token changes of the source.
import sys, os, re, random, tempfile, shutil, multiprocessing, struct
root, N = sys.argv[1], int(sys.argv[2]); sys.path.insert(0, root + '/tools'); os.chdir(root)
from common import *
import match, ltcg, homeslot
img = Image(settings()['image']); FN = functions(); OK = ('EQUAL', 'INCONSISTENT')
class Ch:
    def __init__(s, rva, x): s.rva, s.x = rva, x
    def __getattr__(s, n): return getattr(img, n)
    def read(s, rva, n):
        b = bytearray(img.read(rva, n))
        if rva <= s.rva < rva + len(b): b[s.rva - rva] ^= s.x
        return bytes(b)
def judge(va, text, im):
    t = tempfile.mkdtemp(dir='/home/claude/chk'); p = t + '/candidate.cpp'; open(p, 'w').write(text)
    try: ltcg._IMG[:] = [im]; return match.run(va_key(va), p, im, log=False)['status']
    except BaseException as e: return 'ERROR ' + repr(e)[:80]
    finally: shutil.rmtree(t, ignore_errors=True)
def job(a):
    kind, va, text, what = a
    if kind == 'img': return a[:2], what, judge(va, text, Ch(what[0], what[1]))
    return a[:2], what[1], judge(va, what[0], img)
jobs = []
for s in sys.argv[3:]:
    va, f = s.split('='); text = open(f, errors='replace').read(); r = random.Random(int(va, 16)); rva = int(va, 16) - BASE; size = FN[va_key('0x' + va)]['size']
    base = judge('0x' + va, text, img)
    if base not in OK: print(va, 'NOT EQUAL HERE', base); continue
    for o in r.sample(range(size), min(N, size)): jobs.append(('img', '0x' + va, text, (rva + o, 1 << r.randrange(8))))
    m = [x for x in re.finditer(r'//\s*0x0*%s\s*$' % va, text, re.M | re.I)]; start = m[-1].end() if m else 0; body = text[start:]; toks = [x for x in re.finditer(r'(?<![\w.])(?:0x[0-9a-fA-F]+|\d+)(?![\w.])|<=|>=|==|!=|&&|\|\||(?<=[\s\w)])[<>](?=[\s\w(])|\bnullptr\b|\btrue\b|\bfalse\b|(?<=\s)[+-](?=\s)', re.sub(r'//.*', lambda q: ' ' * len(q.group(0)), body))]
    for x in r.sample(toks, min(N, len(toks))):
        t = x.group(0); n = {'<=': '<', '>=': '>', '==': '!=', '!=': '==', '&&': '||', '||': '&&', '<': '<=', '>': '>=', 'nullptr': '(decltype(nullptr))0', 'true': 'false', 'false': 'true', '+': '-', '-': '+'}.get(t) or str(int(t, 0) + 1)
        if t == 'nullptr': continue
        jobs.append(('src', '0x' + va, '', (text[:start] + body[:x.start()] + n + body[x.end():], (t, n, text[:start].count('\n') + body[:x.start()].count('\n') + 1))))
with multiprocessing.get_context('fork').Pool(4) as p: R = p.map(job, jobs, chunksize=2)
import collections; c = collections.Counter((k[0], 'accepted' if s in OK else 'refused' if not s.startswith('ERROR') else 'error') for k, _, s in R); print(dict(c))
for k, w, s in R:
    if s in OK or s.startswith('ERROR'): print('  ', k, w, s)
