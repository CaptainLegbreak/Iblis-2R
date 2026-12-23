#!/usr/bin/env python3
"""Give callers the signature their callee is defined with, so the two link.

  signatures.py [--units FILE] [--jobs N] [--limit N] [--commit]      FILE: addresses (default: docs/CONSISTENCY.md's
                                                                      "Different prototypes")

For each declaration in a verified unit whose prototype is not its verified definition's:
  types    a struct of the unit that stands where the definition has another struct takes the definition's name: the
           object passed there is that type
  args     where the types can't be one (void*, a struct used for two things), the argument is converted at the call
  members  a class's member the unit declares as a free function is declared in its class and called on the object
Then match.py judges the unit: a change stays only if the bytes are equal and the unit disagrees with the tree less than
before. When all of a unit's changes together fail, they are tried one at a time. The replaced source stays as
previous<n>.cpp, recorded in result.json "reworks"."""
import argparse, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import consistency

NOT_TYPES = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'bool', 'unsigned', 'signed', 'const', 'volatile',
             'struct', 'class', 'enum', 'size_t', 'wchar_t', '__int64', '__int8', '__int16', '__int32', 'auto', 'std',
             'noexcept', 'operator', 'extern', 'static', 'inline', 'virtual', 'HRESULT', 'HWND', 'DWORD', 'HANDLE'}
PROBLEM = re.compile(r'.*?:(\d+): (function|global) (\S+) is declared (.*) here but (.*) by its (definition|declarations)')


def split_args(s):
    """Top-level comma-separated parts of a parameter or argument list."""
    out, depth, start, quote, i = [], 0, 0, None, 0
    while i < len(s):
        c = s[i]
        if quote:
            if c == '\\':
                i += 1
            elif c == quote:
                quote = None
        elif c in '"\'':
            quote = c
        elif c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        elif c == '<' and re.search(r'(_cast|\w)$', s[:i]) and re.match(r'<[\w:\s\*&,]+>', s[i:]):
            i += re.match(r'<[\w:\s\*&,]+>', s[i:]).end() - 1
        elif c == ',' and not depth:
            out.append(s[start:i].strip())
            start = i + 1
        i += 1
    last = s[start:].strip()
    return out + [last] if last or out else []


def closing(s, i):
    """Index of the parenthesis that closes the one at s[i]."""
    depth, quote = 0, None
    while i < len(s):
        c = s[i]
        if quote:
            if c == '\\':
                i += 1
            elif c == quote:
                quote = None
        elif c in '"\'':
            quote = c
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if not depth:
                return i
        elif c == '/' and s[i:i + 2] == '//':
            i = s.find('\n', i)
            if i < 0:
                return -1
        i += 1
    return -1


def signature(proto):
    """'int(A*,B const&)' -> ('int', ['A*', 'B const&']); None when it is not a function's."""
    # the parameter list is the last top-level (...) group
    if not proto.endswith(')'):
        return None
    depth = 0
    for i in range(len(proto) - 1, -1, -1):
        depth += proto[i] == ')'
        depth -= proto[i] == '('
        if not depth:
            break
    ps = [p for p in split_args(proto[i + 1:-1]) if p != 'void']
    return proto[:i].strip(), ps


def named(t):
    """The struct a pointer or reference type names, or None."""
    m = re.fullmatch(r'(?:const )?((?:\w+::)*\w+)(?: const)?\s*(?:\*|&)(?: const)?', t)
    return m.group(1) if m and m.group(1) not in NOT_TYPES else None


def may_rename(x, y):
    """A placeholder (a name with an address in it) may take any name; a real name only a real D2 one."""
    placeholder = lambda n: bool(re.search(r'[0-9A-Fa-f]{8,16}_?$', n) or re.search(r'_[0-9A-Fa-f]{9,16}(_|$)', n))
    return placeholder(x) or not placeholder(y) and y.startswith('D2') and not x.startswith('D2')


def spell(t):
    """'char const*' as the sources write it: 'const char*'."""
    return re.sub(r'^((?:\w+::)*[\w ]+?) const(?=\s*[\*&])', r'const \1', t)


def pointerish(t):
    return t.endswith('*') or t.endswith('* const')


def rewrite_calls(text, name, fn, skip):
    """fn(args) -> new expression for every call of the free function `name` outside the span `skip` (its declaration)."""
    out, pos = [], 0
    for m in re.finditer(r'(?<![\w>.:~])%s\s*\(' % re.escape(name), text):
        if m.start() < pos or skip[0] <= m.start() < skip[1]:
            continue
        line = text[text.rfind('\n', 0, m.start()) + 1:m.start()]
        if '//' in line:
            continue
        end = closing(text, m.end() - 1)
        if end < 0:
            raise ValueError('unbalanced call')
        # another declaration or the definition of the same name: leave the unit alone
        if re.match(r'\s*(?:[\w:]+[\s\*&]+)+$', line) and not re.match(r'\s*(return|else|case|throw|co_return)\b', line):
            raise ValueError('declared twice')
        inner = rewrite_calls(text[m.end():end], name, fn, (-1, -1))
        new = fn(split_args(inner))
        out += [text[pos:m.start()], new]
        pos = end + 1
    out.append(text[pos:])
    return ''.join(out)


def declared_types(text):
    return set(re.findall(r'\b(?:struct|class|union|enum)\s+(\w+)', text)) | \
        set(re.findall(r'\btypedef\b[^;]*\b(\w+)\s*;', text)) | set(re.findall(r'\busing\s+(\w+)\s*=', text))


def forward(text_types, decl, before=None):
    """Forward declarations of the structs decl names that aren't declared above it."""
    if before is not None:
        text, at = before
        above = declared_types(text[:at])
        other = {t for t in text_types if re.search(r'\b(?:class|union|enum)\s+%s\b|\btypedef\b[^;]*\b%s\s*;|\busing\s+%s\s*=' % (t, t, t), text)}
        text_types = above | other
    want = [t for t in dict.fromkeys(re.findall(r'\b([A-Za-z_]\w*)\s*(?:const\s*)?[\*&]', decl)) if t not in NOT_TYPES]
    return ''.join('struct %s;\n' % t for t in want if t not in text_types)


def fix(text, problem, reg):
    out = fix_one(text, problem, reg)
    if out:
        head = re.search(r'^(?!\s*//|\s*$)', out, re.M).start()
        if re.search(r'\bnew \(', out) and '#include <new>' not in out and not re.search(r'operator new\s*\([^)]*void\s*\*', out):
            out = out[:head] + '#include <new>\n\n' + out[head:]
        if re.search(r'\bu?int(8|16|32|64)_t\b', out) and not re.search(r'#include <(cstdint|stdint\.h)>|typedef[^;]*int(8|16|32|64)_t', out):
            out = out[:head] + '#include <cstdint>\n\n' + out[head:]
    return out


def fix_one(text, problem, reg):
    """The unit with one declaration given its definition's signature, or None when this tool can't."""
    m = PROBLEM.match(problem)
    if not m or m.group(2) != 'function':
        return None
    lines = text.split('\n')
    ln = int(m.group(1)) - 1
    line = lines[ln]
    mk = re.search(r'//\s*(0x[0-9A-Fa-f]{9,16})', line)
    if not mk or '(' not in line.split('//')[0]:
        return None
    va = va_key(mk.group(1))
    e = reg['functions'].get(va)
    old, new = signature(m.group(4)), signature(m.group(5))
    if not e or not e.get('text') or not old or not new:
        return None
    if from_scope(lines, ln):
        return None                                       # declared inside a class or namespace of the unit's
    head = line.split('//')[0]
    n = re.search(r'([A-Za-z_]\w*)\s*\(', head)
    if not n or '::' in head.split('(')[0] or 'operator' in head:
        return None
    name = n.group(1)
    member = '::' in e['name']
    if member and len(old[1]) == len(new[1]):
        return None                                       # the unit's idea of it is no member's either way
    oldp, newp = old[1], new[1]
    cls = None
    if member:
        if len(oldp) != len(newp) + 1:
            return None
        parts = e['name'].split('::')
        cls, fname = parts[:-1], parts[-1]
        if not re.fullmatch(r'~?[A-Za-z_]\w*', fname) or re.search(r'\bstatic\b', e['text']):
            return None
        newp = [cls[-1] + '*'] + newp
        if not pointerish(oldp[0]):
            return None
        if fname.lstrip('~') == cls[-1]:                  # a constructor or destructor has no result of its own
            if not (old[0] == 'void' or fname == cls[-1] and pointerish(old[0])):
                return None
            new = (old[0], new[1])
    if len(oldp) != len(newp) or any('...' in p for p in oldp + newp):
        return None
    # the unit's structs that stand where the definition has another
    if not member or len(cls) == 1:
        for a, b in list(zip(oldp, newp)) + [(old[0], new[0])]:
            x, y = named(a), named(b)
            if x and y and x != y and may_rename(x, y) and '::' not in x + y and not re.search(r'\b%s\b' % re.escape(y), text) \
                    and x in declared_types(text) and not re.search(r'\bclass\s+%s\b' % re.escape(x), text):
                pat = r'\b%s\b' % re.escape(x)
                text = re.sub(pat, y, text)
                oldp = [re.sub(pat, y, p) for p in oldp]
                old = (re.sub(pat, y, old[0]), oldp)
    lines = text.split('\n')
    cast = {}
    for i, (a, b) in enumerate(zip(oldp, newp)):
        if a.replace(' ', '') == b.replace(' ', ''):
            continue
        if pointerish(b) and (pointerish(a) or '(' in a or re.search(r'int|long', a)) or '(*)' in b:
            cast[i] = b
        elif b.endswith('&'):
            if a.endswith('&'):
                cast[i] = b
            elif pointerish(a):
                cast[i] = '*' + b                         # a pointer here, a reference there
            else:
                return None
        elif pointerish(a) and not pointerish(b):
            if not re.search(r'long long|__int64', b):
                return None
            cast[i] = b
    wide = lambda t: pointerish(t) or bool(re.search(r'long long|__int64', t))
    ret = old[0].replace(' ', '') != new[0].replace(' ', '') and (pointerish(old[0]) or pointerish(new[0])) and old[0] != 'void'
    # a pointer here, a reference to the same object there
    ref = ret and new[0].endswith('&') and pointerish(old[0]) and (named(old[0]) == named(new[0]) or re.sub(r'\W', '', old[0]) == 'void')
    if ret and not ref and not (wide(new[0]) and wide(old[0])):
        return None
    if new[0] == 'void' and old[0] != 'void':
        return None                                       # the unit uses a result the definition doesn't give

    def arg(i, a):
        t = cast.get(i)
        t = t and ('*' + spell(t[1:]) if t.startswith('*') else spell(t))
        if t is None or a in ('0', 'nullptr', 'NULL') and not t.startswith('*'):
            return a
        if t.startswith('*'):
            return '*(%s*)(%s)' % (t[1:-1].strip(), a) if not re.fullmatch(r'[\w.>\-\[\]]+', a) else '*(%s*)%s' % (t[1:-1].strip(), a)
        if '(*)' in t:
            return 'reinterpret_cast<%s>(%s)' % (t, a)
        return '(%s)%s' % (t, a if re.fullmatch(r'[\w.\[\]]+|&?[\w.\->\[\]]+', a) else '(%s)' % a)

    def call(args):
        if len(args) != len(oldp):
            raise ValueError('argument count')
        a = [arg(i, x) for i, x in enumerate(args)]
        if member:
            obj = args[0]
            q = '::'.join(cls)
            this = obj if named(oldp[0]) == cls[-1] else '((%s*)%s)' % (q, obj if re.fullmatch(r'\w+', obj) else '(%s)' % obj)
            if not re.fullmatch(r'\w+|\(\(.*\)', this):
                this = '(%s)' % this
            if fname == cls[-1]:
                r = 'new (%s) %s(%s)' % (obj, q, ', '.join(a[1:]))
                return '((%s)%s)' % (spell(old[0]), r) if pointerish(old[0]) else r
            r = '%s->%s(%s)' % (this, fname, ', '.join(a[1:]))
        else:
            r = '%s(%s)' % (name, ', '.join(a))
        return '(&%s)' % r if ref else '((%s)%s)' % (spell(old[0]), r) if ret else r

    start = sum(len(l) + 1 for l in lines[:ln])
    span = (start, start + len(lines[ln]))
    decl_old = lines[ln]
    # a pointer to the function itself (no call) would need another conversion
    body = text[:span[0]] + text[span[1]:]
    if re.search(r'(?<![\w>.:~])%s\b(?!\s*\()' % re.escape(name), re.sub(r'//[^\n]*', '', body)):
        return None
    new_text = rewrite_calls(text, name, call, span)
    if ref:                                               # nobody takes the address of a result nobody reads
        new_text = re.sub(r'(?m)^([ \t]*)\(&(\S.*)\);', lambda x: x.group(1) + x.group(2) + ';' if closing(x.group(0), x.group(0).index('(&')) ==
                          len(x.group(0)) - 2 else x.group(0), new_text)
    have = declared_types(new_text)
    if member:
        if cls[-1] in have and re.search(r'\b(?:struct|class)\s+%s\b[^;{]*\{' % re.escape(cls[-1]), new_text):
            d = re.search(r'\b(?:struct|class)\s+%s\b[^;{]*\{[ \t]*\n?' % re.escape(cls[-1]), new_text)
            if d.start() > new_text.index(decl_old) and len(cls) > 1:
                return None
            proto = signature_text(e, cls, fname)
            if not proto:
                return None
            fw = forward(have, proto)
            new_text = new_text.replace(decl_old + '\n', '', 1)
            d = re.search(r'^[ \t]*(?:struct|class)\s+%s\b[^;{]*\{[ \t]*\n?' % re.escape(cls[-1]), new_text, re.M)
            if not d:
                return None
            return new_text[:d.start()] + fw + d.group(0).rstrip('\n') + '\n    %s   // %s\n' % (proto, va) + new_text[d.end():]
        proto = signature_text(e, cls, fname)
        if not proto:
            return None
        ns = cls[:-1]
        block = forward(have | {cls[-1]}, proto) + ''.join('namespace %s { ' % x for x in ns) + ('\n' if ns else '') + \
            'struct %s\n{\n    %s   // %s\n};' % (cls[-1], proto, va) + ('\n' + '}' * len(ns) if ns else '')
        return new_text.replace(decl_old, block, 1)
    decl = e['text'].strip()
    if not decl.endswith(';'):
        decl += ';'
    decl = re.sub(r'\b%s\s*\(' % re.escape(e['name']), name + '(', decl, count=1)
    if '"C"' in head and '"C"' not in decl:
        decl = 'extern "C" ' + decl
    return new_text.replace(decl_old, forward(have, decl, (new_text, new_text.index(decl_old))) + borrowed(e, decl, new_text) + decl + '   // ' + va, 1)


def signature_text(e, cls, fname):
    """A member's declaration inside its class, from its verified definition's head."""
    t = e['text'].strip().rstrip(';')
    q = '::'.join(cls) + '::' + fname
    if q not in t.replace(' ', '') and q not in t:
        return None
    t = t.replace(q, fname, 1)
    t = re.sub(r'\b%s::(?=%s\b)' % (re.escape('::'.join(cls[:-1])), re.escape(cls[-1])), '', t) if len(cls) > 1 else t
    return t + ';'


_SC = {}


def borrowed(e, decl, text):
    """The typedefs (callbacks, mostly) and enums decl names by value, copied from the unit that defines the callee."""
    m = re.search(r'0x([0-9A-Fa-f]{9,16})', e.get('source', ''))
    if not m:
        return ''
    p = os.path.join(Q, 'matched', short(va_key('0x' + m.group(1))), 'candidate.cpp')
    if not os.path.exists(p):
        return ''
    src, out, have = open(p, encoding='utf-8', errors='replace').read(), '', declared_types(text)
    params = decl[decl.index('('):] if '(' in decl else ''
    for t in dict.fromkeys(re.findall(r'\b([A-Za-z_]\w*)\b(?!\s*[\*&(:])', decl.split('(')[0] + params)):
        if t in NOT_TYPES or t in have or re.search(r'\b%s\b' % re.escape(t), text):
            continue
        d = re.search(r'^typedef\b[^;{}]*\b%s\b[^;{}]*;' % re.escape(t), src, re.M) or \
            re.search(r'^using\s+%s\s*=[^;{}]*;' % re.escape(t), src, re.M) or \
            re.search(r'^enum\s+(?:class\s+)?%s\b[^;{}]*\{[^{}]*\}\s*;' % re.escape(t), src, re.M)
        if d:
            out += forward(have, d.group(0), (text, 0)) + d.group(0) + '\n'
    return out


def from_scope(lines, ln):
    import common
    return bool(common._scopes(lines)[ln])


def problems(path, va):
    return consistency.check(path, va)


def score(ps):
    return sorted(re.sub(r'^.*?:\d+: ', '', p) for p in ps)


IMG = None


def work(v):
    global IMG
    import match
    if IMG is None:
        IMG = Image(settings()['image'])
    src = os.path.join(Q, 'matched', v, 'candidate.cpp')
    if not os.path.exists(src):
        return v, 'GONE', ''
    d = os.path.join(WORK, '_signatures', v)
    os.makedirs(d, exist_ok=True)
    path, cur = os.path.join(d, 'candidate.cpp'), os.path.join(d, 'try.cpp')
    text0 = open(src, encoding='utf-8', errors='replace').read()
    reg = consistency.registry()
    va = va_key(v)
    tries = 0

    def judge(t):
        open(path, 'w', encoding='utf-8').write(t)
        try:
            r = match.run(va, path, IMG, log=False)
        except Exception as e:
            return 'ERROR', str(e)[:200]
        return r['status'], (r.get('problems') or [''])[0][:220]

    def todo(t):
        open(cur, 'w', encoding='utf-8').write(t)
        return problems(cur, va)

    first = todo(text0)
    keys = {}
    for p in first:
        m = PROBLEM.match(p)
        if m:
            mk = re.search(r'//\s*(0x[0-9A-Fa-f]{9,16})', text0.split('\n')[int(m.group(1)) - 1])
            if mk:
                keys[va_key(mk.group(1))] = p
    if not keys:
        return v, 'NOTHING', ''

    def step(t, k):
        """t with callee k's declaration fixed, or None."""
        for p in todo(t):
            m = PROBLEM.match(p)
            if m and re.search(r'//\s*0x0*%s\b' % short(k), t.split('\n')[int(m.group(1)) - 1]):
                try:
                    return fix(t, p, reg)
                except (ValueError, IndexError, KeyError, re.error):
                    return None
        return t                      # another fix settled it already

    def good(t):
        st, why = judge(t)
        if st == 'EQUAL':
            return True, ''
        if st == 'INCONSISTENT':
            left = score(todo(t))
            before = score(first)
            if len(left) < len(before):
                return True, ''
            return False, 'INCONSISTENT'
        return False, st + ' ' + why

    text, did, cannot, why = text0, [], 0, ''
    for k in keys:
        t = step(text, k)
        if t is None:
            cannot += 1
        elif t != text:
            text, did = t, did + [k]
    if not did:
        return v, 'CANNOT', '%d' % cannot
    ok, why = good(text)
    if not ok and len(did) > 1:
        text, kept = text0, []
        for k in did[:12]:
            t = step(text, k)
            if t and t != text and good(t)[0]:
                text, kept = t, kept + [k]
        did, ok = kept, bool(kept)
    if not ok:
        return v, 'FAILS', why
    open(path, 'w', encoding='utf-8').write(text)
    return v, 'FIXED', '%d of %d' % (len(did), len(keys))


def apply(vs):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    for v in vs:
        dst = os.path.join(Q, 'matched', v)
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_signatures', v, 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='signatures', chat=None, verified=now, verifier=settings().get('name'),
                                                  what=['callees\' signatures'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--units')
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--batch', type=int, default=300)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    src = open(a.units or os.path.join(ROOT, 'docs', 'CONSISTENCY.md')).read()
    if not a.units:
        src = src.split('## Different prototypes', 1)[1].split('\n## ', 1)[0]
        src = '\n'.join(l.split()[1] for l in src.splitlines() if l.startswith('- 0x'))
    todo = sorted({short(va_key(x)) for x in src.split()})
    if a.limit:
        todo = todo[::max(1, len(todo) // a.limit)][:a.limit]
    log = open(os.path.join(WORK, '_signatures.log'), 'w')
    stats, batch, t0 = {}, [], time.time()

    def flush():
        if batch and a.commit:
            b = list(batch)
            commit_and_push(['queue/matched'], 'signatures: %d verified sources declare their callees as they are defined' % len(b),
                            lambda: apply(b), tries=40)
        batch.clear()
    with Pool(a.jobs) as pool:
        for i, (v, st, info) in enumerate(pool.imap_unordered(work, todo, chunksize=4)):
            stats[st] = stats.get(st, 0) + 1
            print(v, st, info, file=log, flush=True)
            if st == 'FIXED':
                batch.append(v)
                if len(batch) >= a.batch:
                    flush()
            if i % 200 == 199:
                print('%d/%d %.0fs %s' % (i + 1, len(todo), time.time() - t0, stats), flush=True)
    flush()
    print('done: %s' % stats)


if __name__ == '__main__':
    main()
