#!/usr/bin/env python3
"""One declaration per variable: units that declare a variable differently from the others take the others' declaration.

  onetype.py [--jobs N] [--limit N] [--commit]

For each address the type and name in build/registry.json win (the most used ones; a real name over g_<VA>), so this tool and
match.py's consistency check agree. In a unit that differs:
  names     its name for the variable becomes the tree's
  structs   where the two types differ only in what a struct or typedef is called, the unit's takes that name
  arrays    `extern char g[]` against `extern const void* const g[]`: the declaration changes, the uses convert
  pointers  likewise, where the unit only reads the variable
match.py judges each unit; one that can't take the change keeps its source."""
import argparse, collections, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import consistency
from signatures import NOT_TYPES, declared_types, may_rename

DECL = re.compile(r'^([ \t]*)extern\s+((?:"C"\s+)?)([^;()\n]*?)\b(\w+)\s*(\[[^;\n]*\])?\s*;[ \t]*//\s*(0x[0-9A-Fa-f]{9,16})([^\n]*)', re.M)
NOTE = re.compile(r'[^\S\n]*\n[ \t]*// iblis: differs[^\n]*')
PLAIN = {'const', 'unsigned', 'signed', 'int', 'char', 'void', 'long', 'short', 'float', 'bool', 'double', 'volatile'}


def norm(m):
    t = re.sub(r'\s+', ' ', re.sub(r'\b(?:struct|class)\s+', '', m.group(3))).strip()
    return re.sub(r'\s*\*', '*', t) + ('[]' if m.group(5) else '')


def placeholder(n):
    return bool(re.search(r'[0-9A-Fa-f]{8,16}(_|$)', n))


def user(t):
    """The one struct or typedef a type names."""
    w = [x for x in re.findall(r'[A-Za-z_]\w*', t) if x not in PLAIN]
    return w[0] if len(w) == 1 and '::' not in t else None


def survey():
    types, names, where = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter), collections.defaultdict(list)
    noted = set()
    for v in sorted(os.listdir(os.path.join(Q, 'matched'))):
        p = os.path.join(Q, 'matched', v, 'candidate.cpp')
        if not os.path.exists(p):
            continue
        text = open(p, encoding='utf-8', errors='replace').read()
        for m in DECL.finditer(text):
            va, t = va_key(m.group(6)), norm(m)
            if NOTE.match(text, m.end()):
                noted.add((v, va))
            types[va][t] += 1
            names[va][m.group(4)] += 1
            where[va].append((v, t, m.group(4)))
    jobs = collections.defaultdict(dict)
    known = json.load(open(os.path.join(ROOT, 'build', 'registry.json')))['data']
    for va in types:
        wrong = [n for n in names[va] if re.fullmatch(r'g_[0-9A-Fa-f]{8,16}', n) and int(n[2:], 16) != int(va, 16)]
        if len(types[va]) == 1 and len(names[va]) == 1 and not wrong and not any((v, va) in noted for v, _, _ in where[va]):
            continue
        rank = lambda t: (types[va][t] + (0.5 if user(t) and not placeholder(user(t)) else 0), t)
        t = max(types[va], key=rank)
        n = max(names[va], key=lambda x: (not placeholder(x), names[va][x], x))
        k = known.get(va, {})
        km = DECL.search('%s   // %s' % ((k.get('text') or '').split('=')[0].strip().rstrip(';') + ';', va))
        kt = norm(km) if km else None
        t = kt if kt in types[va] else t
        n = k['name'] if k.get('name') in names[va] else n
        if placeholder(n):
            n = max(names[va], key=lambda x: (not placeholder(x), names[va][x], x))
        if n in ('data', 'value', 'instance', 'allocator', 'empty_string_', 'default_instance_'):      # says nothing on its own
            n = max(names[va], key=lambda x: (names[va][x], x))
        if re.fullmatch(r'g_[0-9A-Fa-f]+', n):
            n = 'g_%016X' % int(va, 16)
        generic = n in ('data', 'value', 'instance', 'allocator', 'empty_string_', 'default_instance_')
        for v, t1, n1 in where[va]:
            if generic and not placeholder(n1):
                n1 = n
            if (t1, n1) != (t, n) or (v, va) in noted:
                jobs[v][va] = (t, n)
    return jobs


def declare(t, name, m):
    arr = t.endswith('[]')
    b = re.sub(r'\*(?=\w)', '* ', t[:-2] if arr else t)
    return '%sextern %s%s%s%s%s;   // %s%s' % (m.group(1), m.group(2), b, ' ', name, '[]' if arr else '',
                                               va_key(m.group(6)), m.group(7))


def change(text, va, t, name):
    """The unit with the tree's declaration of va, and no `// iblis: differs` note left under it; None where it can't be."""
    text = retype(text, va, t, name)
    m = text and next((m for m in DECL.finditer(text) if va_key(m.group(6)) == va), None)
    k = m and NOTE.match(text, m.end())
    return text[:k.start()] + text[k.end():] if k else text


def retype(text, va, t, name):
    m = next((m for m in DECL.finditer(text) if va_key(m.group(6)) == va), None)
    if not m:
        return None
    old, n = norm(m), m.group(4)
    if n != name:
        if re.search(r'\b%s\b' % re.escape(name), text):
            return None
        text = re.sub(r'\b%s\b' % re.escape(n), name, text)
        m = next(m for m in DECL.finditer(text) if va_key(m.group(6)) == va)
        n = name
    if old == t:
        return text
    a, b = user(old), user(t)
    if a and b and a != b and re.sub(r'\b%s\b' % a, b, old) == t:
        if not re.search(r'\b%s\b' % b, text) and (may_rename(a, b) or placeholder(a) or a.endswith('Strc') is False):
            return re.sub(r'\b%s\b' % a, b, text)          # the same object under the tree's name
    pb = re.fullmatch(r'const ::google::protobuf::(internal::)?(\w+)\*', t)
    if '::' in old or '::' in t and not pb:
        return None
    new_types = '' if pb and re.search(r'#include <google/protobuf|class %s;' % pb.group(2), text) else \
        'namespace google { namespace protobuf { %sclass %s;%s } }\n' % ('namespace internal { ' if pb.group(1) else '', pb.group(2),
                                                                         ' }' if pb.group(1) else '') if pb else '' if not b or b in declared_types(text) else ('%sstruct %s;\n' % (m.group(1), b) if re.search(r'\b%s\s*\*' % b, t) or not t.endswith('[]') else None)
    if new_types is None:
        return None
    if b and b not in declared_types(text) and re.search(r'^(Free|Alloc|Index|Hook|Fn|Pfn)', b):
        return None                                        # a typedef of the other units, not a struct
    if old.endswith('*') and t.endswith('*'):              # a whole statement that sets it converts the value
        def assign(x):
            v = re.sub(r'^\(void\*\)(?=\w)', '', x.group(2))
            v = v if re.fullmatch(r'[\w:.>-]+(\([^()]*\))?', v) else '(%s)' % v
            return '%s%s\x01 = (%s)%s;' % (x.group(1), n, t, v)
        text = re.sub(r'(?m)^([ \t]*)%s = ([^;\n=][^;\n]*);' % n, assign, text)
    code = '\n'.join(re.sub(r'//[^\n]*', '', l) for l in text.replace(m.group(0), '').split('\n'))
    if re.search(r'(?<![=!<>])\b%s\s*(?:\[[^\]]*\]\s*)?(?:[-+|&*/]?=(?!=)|\+\+|--)|(?:\+\+|--|sizeof\s*\(?\s*)%s\b' % (n, n), code):
        return None                                        # written here: a conversion would not do
    if old.endswith('[]') and t.endswith('[]'):
        use = '((%s*)%s)' % (old[:-2], n)
        address = '((%s*)%s)' % (old[:-2], n)
    elif old.endswith('[]'):
        use = address = '((%s*)&%s)' % (old[:-2], n)
    elif t.endswith('[]'):
        use, address = '(*(%s*)%s)' % (old, n), '((%s*)%s)' % (old, n)
    elif old.endswith('*') and t.endswith('*'):
        use, address = '((%s)%s)' % (old, n), '((%s*)&%s)' % (old, n)
    else:
        use, address = '(*(%s*)&%s)' % (old, n), '((%s*)&%s)' % (old, n)
    if old.replace('const ', '') == t and '*' not in t:
        use, address = n, n if t.endswith('[]') else '&' + n                                  # char* converts to const char* by itself
    mark = '\0D\0'
    out = []
    for l in text.replace(m.group(0), mark, 1).split('\n'):
        c, sep, note = l.partition('//') if '"' not in l.split('//')[0] else (l, '', '')
        c = re.sub(r'(?<![&\w)\]])\s?&\s*%s\b(?!\s*[\[.]|->)' % n, lambda x: (' ' if x.group(0)[0] == ' ' else '') + address, c)
        c = re.sub(r'(?<![\w.>])(?<!&)(?<!&\))%s\b(?!\x01)' % n, lambda _: use, c) if address not in c else c
        # a whole argument needs no parentheses around its conversion
        c = re.sub(r'(?<=[(,=])(\s*)\((\([^()]*\)&?%s)\)(?=\s*[,);])' % n, r'\1\2', c)
        out.append(c + sep + note)
    return '\n'.join(out).replace(mark, new_types + declare(t, n, m), 1).replace('\x01', '')


IMG = None


def work(job):
    global IMG
    import match
    v, want = job
    if IMG is None:
        IMG = Image(settings()['image'])
    src = os.path.join(Q, 'matched', v, 'candidate.cpp')
    d = os.path.join(WORK, '_onetype', v)
    os.makedirs(d, exist_ok=True)
    path, old = os.path.join(d, 'candidate.cpp'), os.path.join(d, 'before.cpp')
    text0 = open(src, encoding='utf-8', errors='replace').read()
    shutil.copy(src, old)
    before = len(consistency.check(old, va_key(v)))
    why = ''

    def good(text):
        nonlocal why
        open(path, 'w', encoding='utf-8').write(text)
        try:
            r = match.run(va_key(v), path, IMG, log=False)
        except Exception as e:
            why = str(e)[:200]
            return False
        if r['status'] == 'EQUAL' or r['status'] == 'INCONSISTENT' and len(consistency.check(path, va_key(v))) <= before:
            return True
        why = r['status'] + ' ' + ' '.join((r.get('problems') or [''])[:2])[:330]
        return False
    text, n, kept = text0, 0, text0
    for va, (t, name) in want.items():
        x = change(text, va, t, name)
        if x and x != text:
            text, n = x, n + 1
    if not n:
        return v, 0, 'cannot'
    if good(text):
        return v, n, ''
    n = 0
    if len(want) > 1:
        for va, (t, name) in want.items():
            x = change(kept, va, t, name)
            if x and x != kept and good(x):
                kept, n = x, n + 1
    if n:
        open(path, 'w', encoding='utf-8').write(kept)
    return v, n, why


def apply(vs):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    for v in vs:
        dst = os.path.join(Q, 'matched', v)
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_onetype', v, 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='onetype', chat=None, verified=now, verifier=settings().get('name'),
                                                  what=['one declaration per variable'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--batch', type=int, default=300)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    jobs = sorted(survey().items())
    print('%d units declare a variable differently from the rest' % len(jobs), flush=True)
    if a.limit:
        jobs = jobs[::max(1, len(jobs) // a.limit)][:a.limit]
    stats, batch, t0 = collections.Counter(), [], time.time()

    def flush():
        if batch and a.commit:
            b = list(batch)
            commit_and_push(['queue/matched'], 'onetype: %d verified sources declare their variables as the tree does' % len(b), lambda: apply(b), tries=40)
        batch.clear()
    with Pool(a.jobs) as pool:
        for i, (v, n, why) in enumerate(pool.imap_unordered(work, jobs, chunksize=4)):
            stats['changed' if n else 'cannot' if why == 'cannot' else 'fails'] += 1
            if n:
                batch.append(v)
                if len(batch) >= a.batch:
                    flush()
            elif why != 'cannot':
                print('  %s stays: %s' % (v, why), flush=True)
            if i % 200 == 199:
                print('%d/%d %.0fs %s' % (i + 1, len(jobs), time.time() - t0, dict(stats)), flush=True)
    flush()
    print('done: %s' % dict(stats))


if __name__ == '__main__':
    main()
