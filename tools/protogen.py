#!/usr/bin/env python3
"""Candidates cut from Blizzard's own generated protobuf sources (Source/Proto/*.pb.cc; Source/Proto/README.md).

  protogen.py <VA>            write work/<VA>/protogen.cpp: the function as protoc wrote it, under its real name, in the
                              variant match.py calls EQUAL (link-time inlining differs from one function to the next)
  protogen.py --all [--jobs N] [--kind New]      every function build/proto_names.json names; prints a summary
  protogen.py --all --commit  replace the verified sources that a generated one matches as well (recorded in
                              result.json "reworks", like tools/modernize.py); open functions are left in work/ to submit

It writes drafts and nothing else: match.py judges each one. A function no variant matches keeps its source."""
import argparse, itertools, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

NAMES = json.load(open(os.path.join(ROOT, 'build', 'proto_names.json')))
PROTO = os.path.join(ROOT, 'Source', 'Proto')
NOINLINE, FORCE = '__declspec(noinline)', '__forceinline'
REP_DTOR, REP_CLEAR = 'IBLIS_REPEATED_DTOR ' + NOINLINE, 'IBLIS_REPEATED_CLEAR ' + NOINLINE
MSG = lambda how: ['IBLIS_MSG_SIZE ' + how, 'IBLIS_MSG_TOARRAY ' + how, 'IBLIS_MSG_READ ' + how]

# What link-time code generation did around a function: the switches of google/protobuf/generated_ltcg.h, whether the
# message helpers retail kept out of line are declared as such (x.ltcg.h), and whether the default instance and the
# empty string are file-local (no other file writes them, which only the whole program shows). The plainest first.
VARIANTS = {
    'New':       [([], 0, 0), ([], 0, 1), (['IBLIS_SHCTOR ' + FORCE], 0, 1), (['IBLIS_CTOR ' + NOINLINE], 0, 0), (['IBLIS_SHCTOR ' + NOINLINE], 0, 0),
                  (['IBLIS_CTOR ' + NOINLINE, 'IBLIS_SHCTOR ' + NOINLINE], 0, 0)],
    '~':         [([], 0, 0), ([], 0, 1), (['IBLIS_SHDTOR ' + FORCE], 0, 1), (['IBLIS_DTOR ' + NOINLINE], 0, 0), (['IBLIS_SHDTOR ' + NOINLINE], 0, 0),
                  ([REP_DTOR], 0, 0), ([REP_DTOR], 0, 1), ([REP_DTOR, 'IBLIS_SHDTOR ' + FORCE], 0, 1), ([REP_DTOR, 'IBLIS_SHDTOR ' + NOINLINE], 0, 0)],
    'Clear':     [([], 0, 0), ([], 0, 1), ([REP_CLEAR], 0, 0), ([REP_CLEAR], 0, 1)],
    'IsInitialized': [([], 0, 0)],
    'MergeFrom': [([], 0, 0)],
    'GetMetadata': [([], 0, 0)],
    'SerializeWithCachedSizes': [([], 0, 0)],
    'ByteSize':  [([], 0, 0), (MSG(FORCE), 1, 0), (MSG(FORCE), 1, 1), ([], 0, 1), (['IBLIS_READ'], 0, 0), (MSG(FORCE), 0, 0)],
    'SerializeWithCachedSizesToArray': [([], 0, 0), (MSG(FORCE), 1, 0), (['IBLIS_PLAIN'], 0, 0), (MSG(FORCE), 1, 1), (MSG(FORCE), 0, 0)],
    'MergePartialFromCodedStream': [(['IBLIS_PLAIN'], 1, 0), ([], 1, 0), (['IBLIS_READ'], 1, 0), (['IBLIS_PLAIN'], 0, 0), (MSG(FORCE), 1, 0), (MSG(FORCE), 1, 1), ([], 1, 1), (['IBLIS_PLAIN'] + MSG(FORCE), 0, 0)],
}

NEW = VARIANTS['New']      # New compiles its class's destructor too (the vtable holds it): work() adds the destructor's variant


def function_text(cc, cls, name):
    """(1-based line, text) of cls::name's definition in a generated file."""
    pat = r'^(?:[^\s/#}][^\n(]*[ *])?%s::%s\(' % (cls, re.escape(name))
    for m in re.finditer(pat, cc, re.M):
        head = cc[m.start():cc.index('{', m.start())]
        if name in ('MergeFrom', 'CopyFrom') and '::google::protobuf::Message&' not in head:
            continue
        if name == cls and 'from' in head:
            continue
        end = cc.index('\n}\n', m.start()) if cc[m.start():].split('\n', 1)[0].count('}') == 0 else cc.index('\n', m.start()) - 1
        return cc.count('\n', 0, m.start()) + 1, cc[m.start():end + 2].rstrip('\n')
    return None, None


def qualify(text, ns, cls, name):
    """The definition written outside its namespaces: ns::cls::name, and the class's own type in what it returns."""
    first, rest = text.split('(', 1)
    ret = first[:first.rindex(cls + '::' + name)]
    ret = re.sub(r'(?<![\w:])%s\b' % cls, ns + '::' + cls, ret)
    return '%s%s::%s::%s(%s' % (ret, ns, cls, name, rest)


def local_default(text, cls):
    return re.sub(r'(?<![\w>.:])default_instance_\b', cls + '_default_instance_', text)


def original_path(file):
    """The path Blizzard compiled a generated file under (its GOOGLE_CHECKs hold it)."""
    return PATHS.get(file)


PATHS = {}


BY_CLASS = {m['cls']: m for m in NAMES['messages'].values()}


def callees(va):
    """The sub-messages whose Clear a message's Clear calls, in order."""
    m = NAMES['messages'][NAMES['functions'][va_key(va)]['message']]
    cc = open(os.path.join(PROTO, m['file'][:-6] + '.pb.cc'), encoding='utf-8').read()
    text = function_text(cc, m['cls'].split('::')[-1], 'Clear')[1] or ''
    return list(dict.fromkeys(re.findall(r'->::([\w:]+)::Clear\(\)', text)))


def draft(va, variant, inline=()):
    va = va_key(va)
    e = NAMES['functions'][va]
    msg = NAMES['messages'][e['message']]
    q = msg['cls']
    ns, cls = q.rsplit('::', 1)
    base = msg['file'][:-6]
    dtor = e.get('kind') == 'deleting destructor'
    name = '~' if dtor else e['name'].split('::')[-1]
    defs, spec, local = variant
    cc = open(os.path.join(PROTO, base + '.pb.cc'), encoding='utf-8').read()
    hd = open(os.path.join(PROTO, base + '.pb.h'), encoding='utf-8').read()
    out = ['// %s, as protoc wrote it in %s.pb.cc' % (q + '::' + (name if not dtor else '~' + cls), base.split('/')[-1]),
           '// (Source/Proto/README.md; drafted by tools/protogen.py).']
    if defs or local:
        out.append('// The switches below are what link-time code generation did here, not part of the source.')
    out += ['#define ' + d for d in defs] + (['#define IBLIS_LOCAL'] if local else [])
    out += ['#include "%s.pb.h"' % base]
    if name in ('MergeFrom', 'GetMetadata'):
        out += ['#include "google/protobuf/generated_message_reflection.h"', '#include "google/protobuf/reflection_ops.h"']
    out += ['#include "google/protobuf/generated_ltcg.h"']
    if spec:
        out.append('#include "%s.ltcg.h"' % base)
    out.append('')
    parts = []
    if local and name in ('New', '~'):
        out += ['namespace %s {' % n for n in ns.split('::')]
        out += ['// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew',
                'static %s* %s_default_instance_;   // %s' % (cls, cls, va_key(msg['default_instance']))] + ['}  // namespace ' + n for n in reversed(ns.split('::'))] + ['']
    if name == 'GetMetadata':
        sym = symbols(base)
        out += ['namespace %s {' % n for n in ns.split('::')]
        for v, t in (('descriptor_', 'const ::google::protobuf::Descriptor*'),
                     ('reflection_', 'const ::google::protobuf::internal::GeneratedMessageReflection*')):
            out.append('extern %s %s_%s;   // %s' % (t, cls, v, sym[cls + '_' + v]))
        out += ['void protobuf_AssignDescriptorsOnce();   // ' + sym['protobuf_AssignDescriptorsOnce']] + ['}  // namespace ' + n for n in reversed(ns.split('::'))] + ['']

    def add(n, macro=None, mark=None):
        line, text = function_text(cc, cls, n)
        if text is None:
            raise KeyError(q + '::' + n)
        text = re.sub(r'^IBLIS_\w+ ', '', text)
        if local and name in ('New', '~'):
            text = local_default(text, cls)
        text = qualify(text, ns, cls, n)
        if mark:
            out.append('// ' + va)
        if n == 'MergeFrom':
            out.append('#line %d "%s"' % (line, original_path(base).replace('\\', '\\\\')))
        out.append((macro + ' ' if macro else '') + text)
        out.append('')

    if name in ('New', '~'):
        if name == 'New':
            add('SharedCtor', 'IBLIS_SHCTOR')
            add(cls, 'IBLIS_CTOR')
            # the constructor's vtable has the deleting destructor, which the judge compares as well
            if not any(d.startswith('IBLIS_DTOR') for d in defs):       # out of line: pb.h declares it, with its address
                add('SharedDtor', 'IBLIS_SHDTOR')
                add('~' + cls, 'IBLIS_DTOR')
            add('New', mark=True)
        else:
            if not any(d.startswith('IBLIS_DTOR') for d in defs):
                add('SharedDtor', 'IBLIS_SHDTOR')
                add('~' + cls, 'IBLIS_DTOR')
            out += ['// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)',
                    '%s::%s::%s() {}' % (ns, cls, cls), '', '// %s thunk vdtor:%s' % (va, q), '']
    else:
        for c in inline:        # a sub-message's own Clear, which link-time code generation inlined here
            f = BY_CLASS[c]['file'][:-6]
            sns, scls = c.rsplit('::', 1)
            text = function_text(open(os.path.join(PROTO, f + '.pb.cc'), encoding='utf-8').read(), scls, name)[1]
            out += ['// %s.pb.cc, inlined here by link-time code generation' % f.split('/')[-1],
                    '__forceinline ' + qualify(text, sns, scls, name), '']
        add(name, mark=True)
    return '\n'.join(out).rstrip('\n') + '\n'


SYMBOLS = {}


def symbols(base):
    """The addresses of a generated file's own (unnamed-namespace) variables: build/proto_names.json "file_symbols"."""
    return NAMES['file_symbols'][base]


def load_paths():
    for b, p in NAMES.get('paths', {}).items():
        PATHS[b] = p


load_paths()
IMG = None
DTORS = {}      # message -> its destructor's matching variant, for New (main runs the destructors first)
TRIES = 0       # variants to try per function (--tries); 0: all
HINTS = {}      # va -> the variants to try first (--hints)


def work(va):
    """(va, kind, status, variant index or first problem)"""
    global IMG
    import match
    if IMG is None:
        IMG = Image(settings()['image'])
    va = va_key(va)
    e = NAMES['functions'][va]
    kind = '~' if e.get('kind') == 'deleting destructor' else e['name'].split('::')[-1]
    d = os.path.join(WORK, '_protogen', short(va))
    os.makedirs(d, exist_ok=True)
    path = os.path.join(d, 'candidate.cpp')
    first = None
    variants = VARIANTS[kind]
    if kind == 'New':
        known = DTORS.get(e['message'])
        variants = [(a[0] + b[0], 0, max(a[2], b[2])) for b in ([VARIANTS['~'][known]] if known is not None else VARIANTS['~'])
                    for a in NEW if not (b[2] == 0 and a[2] and known is not None and b != ([], 0, 0) and 'IBLIS_DTOR ' + NOINLINE not in b[0])]
        if known is None:
            return va, kind, 'WAITS', 'its class\'s deleting destructor has no matching variant yet, and the vtable holds it'
    jobs = [(v, ()) for v in variants]
    if kind == 'Clear':
        subs = [c for c in callees(va) if c in BY_CLASS][:4]
        jobs += [(v, pick) for v in variants for n in range(1, len(subs) + 1) for pick in itertools.combinations(subs, n)]
    order = sorted(range(len(jobs)), key=lambda i: i not in HINTS.get(va, ()))
    for i in order[:TRIES or None]:
        v, inline = jobs[i]
        try:
            text = draft(va, v, inline)
        except (KeyError, ValueError, AttributeError) as x:
            return va, kind, 'NO_DRAFT', '%s: %s' % (type(x).__name__, x)
        open(path, 'w', encoding='utf-8').write(text)
        try:
            r = match.run(va, path, IMG, log=False)
        except Exception as x:
            r = dict(status='ERROR', problems=['%s: %s' % (type(x).__name__, x)])
        if r['status'] == 'EQUAL':
            return va, kind, 'EQUAL', i
        p = (r['status'], ' | '.join(r['problems'][:3])[:400])
        if os.environ.get('VERBOSE'):
            print('   ', v, *p, flush=True)
        if first is None or p[0] == 'INCONSISTENT':
            first = p
    return (va, kind) + first


def apply(vas):
    """Replace verified sources with their generated ones, as tools/modernize.py does (the old one stays beside it)."""
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    who = settings().get('name')
    for va in vas:
        dst = os.path.join(Q, 'matched', short(va))
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_protogen', short(va), 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='protogen', chat=None, verified=now, verifier=who,
                                                  what=['Blizzard\'s own generated source (Source/Proto)'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def candidates(kind=None):
    for va, e in NAMES['functions'].items():
        k = '~' if e.get('kind') == 'deleting destructor' else (e.get('name') or '').split('::')[-1]
        m = NAMES['messages'].get(e.get('message'))
        if k in VARIANTS and (not kind or k == kind) and m and os.path.exists(os.path.join(PROTO, m['file'][:-6] + '.pb.cc')):
            yield va


def main():
    global TRIES
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('va', nargs='*')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--kind')
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--out', help='write the results as JSON here')
    ap.add_argument('--hints', help='a JSON file of the variants to try first, by address; only its functions are drafted')
    ap.add_argument('--again', action='store_true', help='forget what earlier runs found')
    ap.add_argument('--tries', type=int, default=0, help='variants to try per function (default: all)')
    ap.add_argument('--retry', action='store_true', help='try again what did not match in earlier runs')
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    TRIES = a.tries
    todo = a.va or list(candidates(a.kind))
    if a.hints:
        HINTS.update({va_key(k): v for k, v in json.load(open(a.hints)).items()})
        todo = [v for v in todo if va_key(v) in HINTS]
    if a.limit:
        todo = todo[::max(1, len(todo) // a.limit)][:a.limit]
    log = os.path.join(WORK, '_protogen', 'results.jsonl')      # what earlier runs found; --again ignores it
    old = {}
    if os.path.exists(log) and not a.again and not a.va:
        old = {r[0]: r for r in map(json.loads, open(log))}
        old = {k: r for k, r in old.items() if r[2] == 'EQUAL' or r[2] != 'WAITS' and not a.retry}
    os.makedirs(os.path.dirname(log), exist_ok=True)
    msg = lambda va: NAMES['functions'][va_key(va)]['message']
    is_dtor = lambda va: NAMES['functions'][va_key(va)].get('kind') == 'deleting destructor'
    if a.va:            # New needs its class's destructor
        need = {msg(v) for v in todo if NAMES['functions'][va_key(v)].get('name', '').endswith('::New')}
        todo = [v for v, e in NAMES['functions'].items() if e.get('message') in need and is_dtor(v) and v not in map(va_key, todo)] + todo
    stats, res = {}, []
    t0 = time.time()
    for part in ([v for v in todo if is_dtor(v)], [v for v in todo if not is_dtor(v)]):
        fresh = [v for v in part if va_key(v) not in old]
        for r in [old[va_key(v)] for v in part if va_key(v) in old]:
            res.append(tuple(r))
        for r in res:
            if r[1] == '~' and r[2] == 'EQUAL':
                DTORS[msg(r[0])] = r[3]
        if not fresh:
            continue
        with Pool(min(a.jobs, len(fresh))) as pool, open(log, 'a') as f:
            for i, r in enumerate(pool.imap_unordered(work, fresh)):
                res.append(r)
                if r[1] == '~' and r[2] == 'EQUAL':
                    DTORS[msg(r[0])] = r[3]
                f.write(json.dumps(r) + '\n')
                f.flush()
                if a.va:
                    print(*r, flush=True)
                if i % 250 == 249:
                    print('%d/%d %.0fs %d equal' % (i + 1, len(fresh), time.time() - t0, sum(x[2] == 'EQUAL' for x in res)), flush=True)
    for r in res:
        stats.setdefault(r[1], {}).setdefault(r[2], 0)
        stats[r[1]][r[2]] += 1
    if a.out:
        json.dump(res, open(a.out, 'w'))
    for k, v in sorted(stats.items()):
        print(k, v)
    good = [r[0] for r in res if r[2] == 'EQUAL']
    have = [v for v in good if os.path.exists(os.path.join(Q, 'matched', short(v), 'candidate.cpp'))]
    print('%d equal: %d verified already, %d open' % (len(good), len(have), len(good) - len(have)))
    if a.commit:
        for i in range(0, len(have), 200):
            b = have[i:i + 200]
            commit_and_push(['queue/matched'], 'protogen: %d verified sources are now Blizzard\'s own generated code' % len(b),
                            lambda b=b: apply(b), tries=40)


if __name__ == '__main__':
    main()
