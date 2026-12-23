#!/usr/bin/env python3
"""Give a definition the parameter types its callers agree on, where the definition is the one that differs.

  defsig.py [--min N] [--commit]

For a free function that more units declare one other way than declare as it is defined, and whose own type is a placeholder: each pointer parameter whose type
differs takes the callers' type and name, and the body starts by converting it to the type it used. match.py judges the result;
it is kept only when EQUAL. signatures.py is the other direction, and comes first."""
import argparse, collections, json, os, re, shutil, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import consistency
from signatures import closing, declared_types, named, pointerish, signature, split_args


def callers():
    """callee -> {prototype its units declare: [(unit, declaration text)]}, definitions left out"""
    out = collections.defaultdict(lambda: collections.defaultdict(list))
    for v in sorted(os.listdir(os.path.join(Q, 'matched'))):
        p = os.path.join(Q, 'matched', v, 'candidate.cpp')
        if os.path.exists(p):
            for x in consistency.declarations(p):
                if x['kind'] not in ('def', 'data') and not x['member'] and x['va'] != va_key(v):
                    out[x['va']][x['proto']].append((v, x['text']))
    return out


def rewrite(text, va, e, proto, decl):
    """The definition with the callers' prototype, or None."""
    old, new = signature(e['proto']), signature(proto)
    if not old or not new or len(old[1]) != len(new[1]) or '...' in e['proto'] + proto:
        return None
    m = re.search(r'^//\s*0x0*%s\b[^\n]*\n(?:[ \t]*//[^\n]*\n)*' % short(va), text, re.M)
    if not m:
        return None
    a = text.find('(', m.end())
    b = closing(text, a) if a > 0 else -1
    if b < 0 or not re.match(r'\s*(?://[^\n]*\n\s*)*\{', text[b + 1:]):
        return None
    head = text[m.end():a]
    if old[0].replace(' ', '') != new[0].replace(' ', ''):
        return None
    mine, theirs = split_args(text[a + 1:b]), split_args(decl[decl.index('(') + 1:closing(decl, decl.index('('))])
    if len(mine) != len(old[1]) or len(theirs) != len(mine):
        return None
    have, lines, need = declared_types(text), [], []
    for i, (x, y) in enumerate(zip(old[1], new[1])):
        if x.replace(' ', '') == y.replace(' ', ''):
            continue
        if not pointerish(x) or not pointerish(y) or '(' in mine[i] + theirs[i] or '&' in mine[i] + theirs[i] or '::' in theirs[i]:
            return None
        if named(x) and not re.search(r'[0-9A-Fa-f]{6,}', named(x)):
            return None                                   # a real type: the callers should take it
        n1 = re.fullmatch(r'(.*?[\s*])(\w+)', mine[i].strip())
        n2 = re.fullmatch(r'(.*\*)\s*(?:const\s+)?(\w*)', theirs[i].strip())
        if not n1 or not n2:
            return None
        name = n2.group(2) or 'pArg%d' % (i + 1)
        if re.search(r'\b%s\b' % name, text[a:]):
            name = n1.group(2) + 'Arg'
        t = n1.group(1).strip()
        lines.append('    %s %s = (%s)%s;\n' % (t, n1.group(2), re.sub(r'\bconst$', '', t).strip(), name))
        mine[i] = '%s %s' % (n2.group(1).strip(), name)
        u = named(y)
        if u and u not in have:
            need.append('struct %s;\n' % u)
    if not lines:
        return None
    k = text.index('{', b)
    nl = text[k + 1:k + 2] == '\n'
    text = text[:a + 1] + ', '.join(mine) + text[b:k + 1] + '\n' + ''.join(lines) + text[k + 2 if nl else k + 1:]
    return text[:m.start()] + ''.join(sorted(set(need))) + ('\n' if need else '') + text[m.start():]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--min', type=int, default=2)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    import match
    img, reg, uses = Image(settings()['image']), consistency.registry()['functions'], callers()
    good, stats = {}, collections.Counter()
    for va, ps in uses.items():
        e = reg.get(va)
        src = os.path.join(Q, 'matched', short(va), 'candidate.cpp')
        if not e or not e['source'].startswith('definition') or '::' in e['name'] or not os.path.exists(src):
            continue
        proto, us = max(ps.items(), key=lambda x: len(x[1]))
        if proto == e['proto'] or len(us) < a.min or len(us) <= len(ps.get(e['proto'], [])):
            continue
        text = open(src, encoding='utf-8', errors='replace').read()
        try:
            new = rewrite(text, va, e, proto, us[0][1])
        except (ValueError, IndexError):
            new = None
        if not new:
            stats['cannot'] += 1
            continue
        d = os.path.join(WORK, '_defsig', short(va))
        os.makedirs(d, exist_ok=True)
        p = os.path.join(d, 'candidate.cpp')
        open(p, 'w', encoding='utf-8').write(new)
        r = match.run(va, p, img, log=False)
        # the registry still has the old prototype, which is the unit's own definition: not a disagreement
        stats['fixed' if r['status'] == 'EQUAL' else 'fails'] += 1
        if r['status'] == 'EQUAL':
            good[short(va)] = new
            stats['declarations settled'] += len(us)
        else:
            print(short(va), len(us), r['status'], (r.get('problems') or [''])[0][:160])

    def apply():
        now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
        for v, new in good.items():
            d = os.path.join(Q, 'matched', v)
            c = os.path.join(d, 'candidate.cpp')
            if open(c, encoding='utf-8', errors='replace').read() == new:
                continue
            res = json.load(open(os.path.join(d, 'result.json')))
            old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
            shutil.copy(c, os.path.join(d, old))
            open(c, 'w', encoding='utf-8').write(new)
            res.setdefault('reworks', []).append(dict(contributor='defsig', chat=None, verified=now, verifier=settings().get('name'),
                                                      what=['the prototype its callers use'], replaced=old))
            json.dump(res, open(os.path.join(d, 'result.json'), 'w'), indent=1)
    if good and a.commit:
        commit_and_push(['queue/matched'], 'defsig: %d definitions take the prototype their callers use' % len(good), apply, tries=40)
    print(dict(stats))


if __name__ == '__main__':
    main()
