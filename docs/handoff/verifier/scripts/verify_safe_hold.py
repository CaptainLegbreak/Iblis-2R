# verify.py on the oldest submissions below the lowest VA in hold_vas.txt, leaving untouched (unrecorded) every one whose
# match needs a change not accepted yet: tools/tlssched.py's reorder, or a dropped argument that only
# build/ltcg_proved_args.json gives (not in the reviewed build/ltcg_dropped_args.json). Each candidate is compiled once
# here; verify.py gets the same result from the cache instead of compiling again.
import re, os, subprocess, sys, runpy, json, shutil, tempfile, multiprocessing
root = sys.argv[1]
tools = os.path.join(root, 'tools'); sys.path.insert(0, tools); os.chdir(root)
import headers
_main, _orig = headers.CACHE, headers.probe
def probe(src, tag='probe'):
    headers.CACHE = _main + '.p%d' % os.getpid()
    return _orig(src, tag=tag + '_%d' % os.getpid())
headers.probe = probe
from common import *
import match
import pgo
# dac364a4ad (two more effects of the static-guard layout): name the ones that need them, so they can be told apart; held until the coordinator has heard of the
# change (OK_PGO2 exists then)
_norm = pgo.normalise
def normalise(obj, fsym, bare=False, **k):     # regs, rule and thread: 06e878d813
    o2, notes = _norm(obj, fsym, bare=bare, **k) if bare or k else _norm(obj, fsym)
    return o2, (notes + ['padded loop heads that had no padding in the unit build']) if bare and o2 is not None else notes
pgo.normalise = normalise
sub = os.path.join(root, 'queue', 'submitted')
# coordinator, 21:55 UTC Dec 22: match.py doesn't notice when one symbol of the unit without a marker (a function's static) stands at two addresses of
# the original, as it does when a member's offset in it is wrong. Nothing with that fault is recorded.
_made = []
_init, _ref = match.Comparer.__init__, match.Comparer.reference
def _cinit(self, *a, **k):
    _made.append(self); self.seen_at = {}; _init(self, *a, **k)
def _cref(self, sym, S, addend, where):
    if self.obj.defined(sym) and not self.is_section_sym(sym):
        self.seen_at.setdefault((sym['idx'], sym['name']), {}).setdefault(S, where)
    return _ref(self, sym, S, addend, where)
match.Comparer.__init__, match.Comparer.reference = _cinit, _cref
held = [int(x, 16) for x in open('/home/claude/hold_vas.txt').read().split()] if os.path.exists('/home/claude/hold_vas.txt') else []
cut = min(held) if held and os.path.exists('/home/claude/cut_on') else 1 << 64     # else only the held VAs themselves
# whole ranges the coordinator wants neither recorded nor sent back (hold_ranges.json: [[first, end), ...]); they don't take a place in the batch
# judged ahead of the others (first_vas.txt)
FIRST = set(open('/home/claude/first_vas.txt').read().split()) if os.path.exists('/home/claude/first_vas.txt') else set()
RANGES = [(int(a, 16), int(b, 16)) for a, b in json.load(open('/home/claude/hold_ranges.json'))] if os.path.exists('/home/claude/hold_ranges.json') else []
real = [e for e in os.listdir(sub) if e != '.gitkeep' and os.path.isdir(os.path.join(sub, e)) and not any(a <= int(e, 16) < b for a, b in RANGES)]
# a small batch by hand: ONLY="VA VA ..." judges just those
if os.environ.get('ONLY'):
    real = [e for e in real if e in os.environ['ONLY'].split()]
# at most half of what waits, so the two verifiers don't judge the same ones
LIMIT = min(200, max(20, len(real) // 2, len(real) - 150))     # the other one takes the 150 highest
import hashlib
def sha(e):
    return hashlib.sha256(open(os.path.join(sub, e, 'candidate.cpp'), 'rb').read()).hexdigest()
HP = '/home/claude/held_all.json'
known = json.load(open(HP)) if os.path.exists(HP) else {}
# entries count only when they are both in the repo's table and in my own list of accepted ones (approved_args.json), so an
# entry pushed without a check holds its matches instead of recording them
APPROVED = '/home/claude/approved_args.json'
TH = hashlib.sha256(open('build/ltcg_dropped_args.json', 'rb').read() + open(APPROVED, 'rb').read()).hexdigest()
if known.pop('_table', [TH])[0] != TH:
    known = {}          # the reviewed table changed: look at every held one again
known = {e: v for e, v in known.items() if e in real and v[0] == sha(e)}     # still submitted with the same source
# link-time fallback (a38292f6ba) matches are sent back, not held (coordinator's decision 07:13 UTC Dec 22)
known = {e: v for e, v in known.items() if 'ltcg-build' not in v[1]}
# home-slot locals: the user's own yes, 07:36 UTC Dec 22 (cmsg_017QJYijD6GxpPLChZtKYwzDH6caRaDx1HUKKjmPiZTTPG,
# "Yes, those and later", answering cmsg_017QJYijD6GxpPLChZtKYwzDJSwzt9xBkMPAwvyHQR11P8): the 5 held and later ones
# whose only difference is the one-for-one home-slot renaming, labelled. No longer a reason to hold.
known = {e: v for e, v in known.items() if 'homeslot-locals' not in v[1]}
SENDBACK = ('matched only through the unaccepted link-time fallback (a38292f6ba); rework until the plain unit build '
            'compares equal, and use a reviewed dropped-args entry if an argument is really unused')
below = sorted((e for e in real if int(e, 16) < cut and int(e, 16) not in held and e not in known), key=lambda e: (e not in FIRST, int(e, 16)))[:LIMIT]     # from the lowest address up: another verifier of the user's runs verify.py --newest, from the highest down
_ok = {int(k, 16): set(v) for k, v in json.load(open(APPROVED)).items()}
reviewed = {int(k, 16): [p for p in v['dropped'] if p in _ok.get(int(k, 16), ())] for k, v in json.load(open('build/ltcg_dropped_args.json'))['callees'].items()}
img = Image(settings()['image'])
os.makedirs('/home/claude/chk', exist_ok=True)

def check(e):
    t = tempfile.mkdtemp(dir='/home/claude/chk'); p = os.path.join(t, 'candidate.cpp')
    shutil.copy(os.path.join(sub, e, 'candidate.cpp'), p)
    try:
        _made.clear()
        r = match.run(va_key(e), p, img, log=False)
        if r and r['status'] == 'EQUAL' and _made:
            r['twoplaces'] = ['%s: %s' % (n[:70], ', '.join('%#x at %s' % x for x in sorted(at.items()))) for (_, n), at in _made[-1].seen_at.items() if len(at) > 1]
    except Exception as x:
        r = None
    # source that cannot be the original's: uninitialised reads, locals or code nothing uses (a variant search can leave them)
    if r and r['status'] == 'EQUAL':
        try:
            _, out = compile_unit(p, os.path.join(t, 'lint.obj'), ['/W4'])
            w = sorted(set(re.findall(r'candidate\.cpp\((\d+)\).*?warning ((?:C4700|C4701|C4703|C4189|C4101|C4702|C4715|C4716|C4172): .*)', out)))
            if w:
                r['lintback'] = ['line %s: warning %s' % (l, c.strip()[:150]) for l, c in w]
        except Exception as x:
            r['lint'] = ['lint did not run: %s' % x]
    shutil.rmtree(t, ignore_errors=True)
    return e, r

SHA = {e: sha(e) for e in below}     # what was compiled; see guarded() below
with multiprocessing.get_context('fork').Pool(4) as pool:
    pre = dict(pool.imap_unordered(check, below))
STEER = re.compile(r'_ReadWriteBarrier\(\);|_ReadBarrier\(\);|_WriteBarrier\(\);|\*\s*\(\s*(?:const\s+)?[\w: ]*volatile\b[^)]*\*\s*\)|\*\s*(?:reinterpret_cast|const_cast)<[^>]*volatile[^>]*>|const_cast<volatile|\bvolatile \w+ \w+;')
SELFSTORE = re.compile(r'(?<![\w.>:])(\*?\(?[A-Za-z_][\w.\[\]]*(?:->[\w.\[\]]+)*\)?)\s*=\s*\1\s*[;,)]')     # coordinator, 00:05 UTC Dec 23: no self-store in the target or its own inline helper
def other_volatile(src):
    """Lines with a volatile that no _Interlocked* of the unit works on (0x1405AD0C0's `void* volatile pD8;`, 0x1410F1760's `*(const void* volatile*)&pVtbl = `)."""
    c = re.sub(r'//.*', '', src); c = re.sub(r'/\*.*?\*/', '', c, flags=re.S)
    c = re.sub(r'\b_Interlocked\w+\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\s*(?=;)', lambda m: re.sub(r'\bvolatile\b', '', m.group(0)), c)       # prototypes and plain calls
    c = re.sub(r'\b_Interlocked\w+\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)', lambda m: re.sub(r'\bvolatile\b', '', m.group(0)), c)
    out = []
    for l in c.split('\n'):
        if not re.search(r'\bvolatile\b', l): continue
        m = re.match(r'\s*(?:extern\s+|mutable\s+|static\s+)*(?:volatile\s+[\w: ]+?|[\w: ]+?\s+volatile)\s+(\w+)\s*(?:\[\w*\])?;', l)
        if m and re.search(r'\b_Interlocked\w+\s*\([^;]*\b%s\b' % m.group(1), c): continue
        if m and re.fullmatch(r'n?(Strong|Weak)?(Refs?|Uses|Weaks|RefCount)', m.group(1)): continue     # a reference count: the game counts them with lock xadd
        out.append(l.strip())
    return out
STEEROK = json.load(open('/home/claude/steer_ok.json')) if os.path.exists('/home/claude/steer_ok.json') else {}
HSOK = json.load(open('/home/claude/hs_ok.json')) if os.path.exists('/home/claude/hs_ok.json') else {}
HOLDVAS = json.load(open('/home/claude/hold_vas.json')) if os.path.exists('/home/claude/hold_vas.json') else {}
why = {}
STATE = {int(x[0], 16): x[2] for x in json.load(open('build/functions.json'))['functions']}
for e, r in pre.items():
    if r is None:
        why[e] = 'tool error'; continue
    if r['status'] != 'EQUAL':
        continue
    # tools/tlssched.py: owner-approved 02:31 UTC Dec 22 (blob ffc328df47); no longer a reason to hold
    # the user's own yes, 06:02 UTC Dec 22 (cmsg_017QJYijD6GxpPLChZtKYwzDHeGmUvt1CV978wpNJ6rA7P): record exactly these 9
    RELEASED = {'140189130', '1407C0570', '1407E82E0', '1407F3B20', '1407F3BE0', '1407F3CA0', '1407F3D50', '140804700', '140A15C00'}
    # (home-slot locals released by the user's yes above; the earlier RELEASED set is covered by it)
    if STATE.get(int(e, 16)) in ('middleware', 'protected', 'missing'):
        why[e] = why.get(e, '') + ' not a target: ' + STATE[int(e, 16)]     # library, protected or missing code ('stub' is a located game function with a placeholder name: a target, as in workqueue.NOT_TARGETS)
    # 0x14061D580: coordinator, 05:17 UTC Dec 23, this one function only: it repeats the recorded declaration of 0x14076F9C0 and is equal without it
    # coordinator, 09:23 UTC Dec 23: also with a full call-site proof that I checked myself (then its sha256 is in steer_ok.json)
    if STEEROK.get(e) != SHA[e] and '__restrict' in re.sub(r'//.*', '', open(os.path.join(sub, e, 'candidate.cpp'), errors='replace').read()):     # in the code, not in a comment
        why[e] = why.get(e, '') + ' __restrict'     # no evidence the original had it: the coordinator decides
    if r.get('lint'):
        why[e] = why.get(e, '') + ' source-lint:' + ','.join(r['lint'])
    if r.get('build') == 'ltcg':
        why[e] = why.get(e, '') + ' ltcg-build(a38292f6ba)'
    # (the whole-slot hold ended with c388ef4b6e, 18:21 UTC Dec 22: homeslot.py itself compares whole slots now)
    # coordinator, 22:19 UTC Dec 22: held until the stack-room fix (0d57fdc3a2) is accepted; OK_ROOM exists then
    if not os.path.exists('/home/claude/OK_ROOM') and 'keeps the room of the arguments left out' in json.dumps(r.get('ltcg', [])):
        why[e] = why.get(e, '') + ' waits for: the stack-room fix 0d57fdc3a2'
    # a barrier or volatile access written into the source: allowed only in a copied-in callee, or with evidence in the image (coordinator's rulings). I look at
    # each; steer_ok.json {VA: sha256} holds the sources that passed
    _src = open(os.path.join(sub, e, 'candidate.cpp'), errors='replace').read()
    # a volatile global that the source only ever hands to _Interlocked*: the target's own locked instructions prove it (my look at 0x140F3C030, 04:0x UTC Dec 23)
    _steer = re.sub(r'//.*', '', _src)
    for _n in set(re.findall(r'\bextern volatile long (\w+);', _steer)):
        if not re.search(r'(?<!volatile long )\b%s\b' % _n, re.sub(r'_Interlocked\w+\(&%s\b' % _n, '', _steer)):
            _steer = re.sub(r'\bextern volatile long %s;' % _n, '', _steer)
    # a steering loop with nothing volatile isn't covered by the ruling (coordinator, 23:2x UTC Dec 22): held only where the source has a volatile anywhere
    if other_volatile(_src) and STEEROK.get(e) != SHA[e]:
        why[e] = why.get(e, '') + ' waits for: my look at its volatile (%s)' % other_volatile(_src)[0][:80]
    if (STEER.search(_steer) or 'VanishingLoop(' in _src and re.search(r'\bvolatile\b', re.sub(r'//.*', '', _src))) and STEEROK.get(e) != SHA[e]:
        why[e] = why.get(e, '') + ' waits for: my look at its barrier or volatile access'
    # coordinator, 00:12 UTC Dec 23: an atomic load only where a locked write to the same field is proven. Proven: +0x50819C (xchg at 0x140C38AA5, 0x140C37D25,
    # 0x140C387FF, read by me 00:15 UTC), when the source names the evidence
    _code = re.sub(r'//.*', '', _src)
    if re.search('140C38AA5', _src, re.I):
        _code = re.sub(r'\(\(\s*(?:const )?std::atomic<int>\s*\*\)\s*\(\w+ \+ 0x50819[Cc]\)\)->load\(\)', 'X', _code)
        for _n in re.findall(r'std::atomic<int> (\w+);\s*// 0x50819C', _src):
            _code = re.sub(r'(?:->|\.)%s\.load\(\)' % _n, 'X', _code)
    if re.search(r'\.load\(|->load\(|\batomic_load', _code) and STEEROK.get(e) != SHA[e]:
        why[e] = why.get(e, '') + ' waits for: my look at its atomic load'
    if SELFSTORE.search(re.sub(r'//.*', '', _src)) and STEEROK.get(e) != SHA[e]:
        why[e] = why.get(e, '') + ' waits for: my look at its self-store'
    if r.pop('twoplaces', None):
        why[e] = why.get(e, '') + ' waits for: one static stands at two addresses'
    # Source/Include/D2R/SkillLevel.h has one volatile read. The user allowed it as the header stands (08:59:10 UTC Dec 23, cmsg_017QJYijD6GxpPLChZtKYwzDCAa5P75MH3MciD83Z6Ei2e,
    # "Yeah go for it", answering cmsg_017QJYijD6GxpPLChZtKYwzDH1cjpjUu5aNiU3UbQRXpN3). If the header changes, its users wait again.
    if ('SkillLevel.h' in _src or 'SKILLS_CapSkillLevel' in _src) and subprocess.run(['git', 'rev-parse', 'HEAD:Source/Include/D2R/SkillLevel.h'],
            capture_output=True, text=True, cwd=root).stdout.strip() != 'b56f487752365496964005c7aa2de9079c03e1ac':
        why[e] = why.get(e, '') + ' waits for: SkillLevel.h changed since the user allowed its volatile read'
    if e in HOLDVAS:
        why[e] = why.get(e, '') + ' waits for: ' + HOLDVAS[e]
    if not os.path.exists('/home/claude/OK_PGO2') and re.search('had no padding in the unit build|shares the unwind entry', json.dumps(r.get('pgo', []))):
        why[e] = why.get(e, '') + ' pgo2(dac364a4ad)'
    if "run-once test at" in json.dumps(r.get('pgo', [])):
        why[e] = why.get(e, '') + ' pgoflag(c7ffad1c59)'
    unrev = [x for x in r.get('ltcg', []) if (x.get('argument') or 0) - 1 not in reviewed.get(int(x['callee'], 16), [])]
    if unrev:
        why[e] = why.get(e, '') + ' proved-only:' + ','.join('%s/%s' % (x['callee'], x['argument']) for x in unrev)
# {VA: VA it leans on}: held until that one is in queue/matched
for e, d in (json.load(open('/home/claude/after_vas.json')) if os.path.exists('/home/claude/after_vas.json') else {}).items():
    if e in pre and pre[e] and pre[e]['status'] == 'EQUAL' and not os.path.isdir(os.path.join(root, 'queue', 'matched', d)):
        why[e] = why.get(e, '') + ' waits for ' + d
# entries refused for good (refused_args.json, {"VA:index": reason}): a match that strips one goes back with that reason
REFUSED = json.load(open('/home/claude/refused_args.json')) if os.path.exists('/home/claude/refused_args.json') else {}
backwhy = {}
for e, r in pre.items():
    if r and r['status'] == 'EQUAL':
        for x in r.get('ltcg', []):
            k = '%X:%d' % (int(x['callee'], 16), (x.get('argument') or 0) - 1)
            if k in REFUSED:
                backwhy[e] = REFUSED[k]
for e, r in pre.items():
    if r and r.get('lintback'):
        backwhy[e] = 'the bytes match, but the source has something the original cannot have had: ' + '; '.join(r['lintback'][:2])
# named by the coordinator: {VA: [sha256 of the candidate it is about, note]}; a new source for the same address is judged afresh
for e, (h, note) in (json.load(open('/home/claude/back_vas.json')) if os.path.exists('/home/claude/back_vas.json') else {}).items():
    if e in pre and sha(e) == h:
        backwhy[e] = note
# coordinator, 00:33 UTC Dec 23: a volatile write that never runs isn't allowed anywhere, a copied-in callee included: always back
for e in pre:
    if e not in backwhy and pre[e] and pre[e].get('status') == 'EQUAL' and re.search(r'volatile \w+\s*\*\s*>?\s*\)?\s*\(?\s*3\)\s*=', re.sub(r'//.*', '', open(os.path.join(sub, e, 'candidate.cpp'), errors='replace').read())):
        backwhy[e] = "the bytes match, so keep this source. It goes back only because it has a volatile write behind a check that never passes. Such a write isn't allowed anywhere, a copied-in callee included, since it only steers the compiler. Resubmit once it is equal without that write."
back = sorted({e for e, w in why.items() if 'ltcg-build' in w} | set(backwhy))
for e in back:
    why.pop(e, None)
json.dump(why, open('/home/claude/held_now.json', 'w'), indent=1)
known.update({e: [sha(e), w] for e, w in why.items() if w != 'tool error' and 'waits for' not in w})
known['_table'] = [TH, '']
json.dump(known, open(HP, 'w'), indent=1)
keep = [e for e in below if e not in why]
print('wrapper: sending back %d unaccepted match(es): %s' % (len(back), ' '.join(back)), flush=True)
print('wrapper: %d held from earlier batches;' % len(known), end=' ')
print('%d submitted, %d in this batch, %d left unrecorded (%d tlssched, %d proved-only dropped args)' % (
    len(real), len(below), len(why), sum('tlssched' in w for w in why.values()), sum('proved-only' in w for w in why.values())), flush=True)
if os.environ.get('DRY'):
    for e in sorted(pre): print('dry:', e, pre[e] and pre[e]['status'], pre[e] and pre[e].get('build'), why.get(e, ''), [k for k in ('ltcg', 'pgo', 'homeslot') if pre[e] and pre[e].get(k)], flush=True)
    sys.exit(0)     # a test of the hold rules only: nothing recorded
if not keep:
    print('nothing to verify'); sys.exit(0)
_listdir = os.listdir
def listdir(path='.'):
    out = _listdir(path)
    if os.path.abspath(path) == os.path.abspath(sub):
        return [x for x in out if x in keep or x == '.gitkeep']
    return out
os.listdir = listdir
_run = match.run
cache = {va_key(e): r for e, r in pre.items() if r is not None and e in keep}
for e in back:
    cache[va_key(e)] = dict(pre[e] or {}, status='NOT_ACCEPTED', problems=[backwhy.get(e, SENDBACK)])
def run(va, src, img, log=True):
    r = cache.get(va)
    return r if r is not None else _run(va, src, img, log=log)
match.run = run
# verify.py pulls again just before it records. If a chat replaced a submission's source in between, that source was never
# compiled here: leave it for the next batch.
import common
_cap = common.commit_and_push
def commit_and_push(paths, message, apply, tries=12):
    def guarded():
        res = apply.__globals__['results']; gone = []
        for e in keep:
            c = os.path.join(sub, e, 'candidate.cpp')
            if va_key(e) in res and os.path.exists(c) and sha(e) != SHA[e]:
                del res[va_key(e)]; gone.append(e)
        print('wrapper: sources unchanged since they were compiled' if not gone else 'wrapper: left for the next batch, source replaced meanwhile: ' + ' '.join(gone), flush=True)
        return apply()
    return _cap(paths, message, guarded, tries)
common.commit_and_push = commit_and_push
# a verification's commit loses the push race to a dozen busy chats (its files take the server 3 s, a push lands every 2 to 3 s): scripts/splitpush.py
# starts a push at every new tip and, if the whole doesn't land, pushes the matches first and the generated files after them
sys.path.append('/home/claude/scripts')
import splitpush
_replayed = common._push_replayed
def _push_replayed(tries=40):
    ahead = common.git('rev-list', '--no-merges', 'origin/main..HEAD').stdout.split()
    n = splitpush.push(root, ahead[0]) if len(ahead) == 1 else None
    if not n:
        return _replayed(tries)
    common.git('fetch', '-q', 'origin', 'main', check=False)
    common.git('reset', '-q', '--hard', 'origin/main')      # this clone is the loop's own; everything apply() wrote is on main now or rebuilt by the next batch
    if os.path.exists('/home/claude/REBUILD'):      # the registry clashed with another verifier's: make it anew from what main has now (40 s)
        os.remove('/home/claude/REBUILD')
        subprocess.call([sys.executable, '-I', '/home/claude/scripts/rebuild_registry.py', root])
    return True
common._push_replayed = _push_replayed
if 'workqueue' in sys.modules:
    sys.modules['workqueue'].commit_and_push = commit_and_push
sys.argv = [os.path.join(tools, 'verify.py')] + [str(LIMIT) if sys.argv[k - 1] == '--limit' else x for k, x in enumerate(sys.argv) if k > 1]
runpy.run_path(sys.argv[0], run_name='__main__')
