#!/usr/bin/env python3
"""Defines the game's variables: Source/Data/Globals.cpp, from the declarations the verified units agree on.

  datadefs.py [--symbols FILE] [--commit]     FILE: linkstat.py --json output, to compare each definition's decorated name

A variable is defined there when every unit that declares it gives it one type and one name, and it starts at zero. The file
says nothing about a variable's real module: definitions move to Blizzard's files as those are put together.
What is not known is said in the file:
  arrays   an array's length is the room up to the next known variable, so it is an upper bound
  structs  a struct no shared header has yet is a block of the room it can take, under the name the units use
A start value comes from the image (tools/start_values.py): numbers and flags.
Not defined: pointers and structs that don't start at zero (their value needs the address or the members), read-only data, and
protoc's own variables, which Source/Proto defines. docs/DATA.md counts them all."""
import argparse, bisect, collections, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import onetype
import start_values
from onetype import DECL, NOTE, PLAIN, norm, user

OUT = os.path.join(ROOT, 'Source', 'Data', 'Globals.cpp')
DOC = os.path.join(ROOT, 'docs', 'DATA.md')
PROTOC = re.compile(r'(?:_descriptor_|_reflection_|default_instance_|_default_\w+_)$')
SIZES = dict(char=1, bool=1, short=2, int=4, long=4, float=4, double=8, wchar_t=2, __int64=8, __m128=16, __m128i=16, CRITICAL_SECTION=40, SRWLOCK=8, HANDLE=8, FILE=0, int8_t=1, uint8_t=1, int16_t=2,
             uint16_t=2, int32_t=4, uint32_t=4, int64_t=8, uint64_t=8, size_t=8, intptr_t=8, uintptr_t=8, ptrdiff_t=8)


def collect():
    """va -> {'types', 'names', 'c' (extern "C"), 'kinds' (struct/class/typedef text of the type's name), 'dims'}"""
    D = collections.defaultdict(lambda: dict(types=collections.Counter(), names=collections.Counter(), kinds=collections.Counter(), c=0, dims=0))
    for v in sorted(os.listdir(os.path.join(ROOT, 'queue', 'matched'))):
        p = os.path.join(ROOT, 'queue', 'matched', v, 'candidate.cpp')
        if not os.path.exists(p):
            continue
        text = open(p, encoding='utf-8', errors='replace').read()
        for m in DECL.finditer(text):
            e, t = D[va_key(m.group(6))], norm(m)
            e['types'][t] += 1
            e['names'][m.group(4)] += 1
            e['c'] += bool(m.group(2))
            d = re.fullmatch(r'\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]', m.group(5) or '')
            e['dims'] = max(e['dims'], int(d.group(1), 0) if d else 0)
            u = user(t)
            if u and u not in SIZES:
                k = re.search(r'\b(struct|class|union|enum)\s+(?:alignas\([^)]*\)\s*|__declspec\([^)]*\)+\s*)?%s\b' % u, text)
                k = k.group(1) if k else None
                td = re.search(r'^[ \t]*(?:typedef\s[^;{}\n]*\b%s\b[^;{}\n]*|using\s+%s\s*=[^;{}\n]*);' % (u, u), text, re.M)
                e['kinds'][td.group(0).strip() if td else k] += 1
    return D


def zero_from():
    for n, va, vs, rp, rs in Image(settings()['image']).secs:
        if n == '.data':
            return BASE + va, BASE + va + rs, BASE + va + max(vs, rs)


def size_of(t):
    b = re.sub(r' ?\b(?:const|volatile)\b ?', ' ', t).strip().replace(' *', '*')
    if b.endswith('*'):
        return 8
    if re.fullmatch(r'(unsigned |signed )?long long', b):
        return 8
    b = re.sub(r'^(unsigned|signed)( |$)', '', b) or 'int'
    return SIZES.get(b)


def finish(e, el, name, arr, need, block, n, room):
    if arr:
        if block:
            return None, 'an array of a struct whose size is not settled'
        count = max(1, room // n) if room else max(1, e['dims'])
        return (need, None, '%s%s %s[0x%X];' % ('extern "C" ' if e['c'] else '', el, name, count)), None
    if block:
        return (need, (block, room), '%s%s %s;' % ('extern "C" ' if e['c'] else '', el, name)), None
    if not n:
        return None, 'the type has no known size'
    if n > room:
        return None, 'its type is larger than the room it has'
    return (need, None, '%s%s %s;' % ('extern "C" ' if e['c'] else '', el, name)), None



def define(va, e, room):
    """The definition's lines, or (None, why)."""
    if len(e['types']) > 1 or len(e['names']) > 1:
        return None, 'the units give it several types or names'
    t, name = next(iter(e['types'])), next(iter(e['names']))
    if PROTOC.search(name):
        return None, "protoc's own (Source/Proto)"
    if '::' in t or '<' in t or '__declspec' in t:
        return None, 'a type only its own files can define'
    arr, el = t.endswith('[]'), t[:-2] if t.endswith('[]') else t
    if el.startswith('const ') and '*' not in el:
        return None, 'declared const, but it is in writable memory'
    u, need, block = user(el), [], None
    n = size_of(el)
    if u in ('RTL_SRWLOCK', 'SLIST_ENTRY', 'SLIST_HEADER'):
        return None, "a Windows type's name on a struct of its own"
    if u in ('_RTL_SRWLOCK', '_RTL_CRITICAL_SECTION', '_RTL_CONDITION_VARIABLE'):
        n = 0x28 if 'CRITICAL' in u else 8                 # <windows.h> has them
    elif u and u not in SIZES:
        kinds = [k for k, _ in e['kinds'].most_common() if k]
        if not kinds:
            return None, 'the type has no declaration of its own'
        k = kinds[0]
        if k.startswith(('typedef', 'using')):
            plain = re.fullmatch(r'(?:typedef (.*?)\s*\b%s|using %s ?= ?(.*?));' % (u, u), k)
            plain = plain and re.sub(r'\s*\*', '*', plain.group(1) or plain.group(2))
            if plain and size_of(plain) and not user(plain):
                need.append((u, k))
                n = size_of(plain)
                return finish(e, el, name, arr, need, None, n, room)
            others = [w for w in re.findall(r'[A-Za-z_]\w*', k) if w not in PLAIN | set(SIZES) | {'typedef', 'using', u, '__cdecl', '__stdcall'} and
                      not re.fullmatch(r'[a-z]{1,3}[A-Z]\w*|args?|p|n', w)]
            if '(*' not in k and '( *' not in k or others:
                return None, 'its typedef needs other types'
            need.append((u, k))
            n = 8
        elif '*' in el:
            if k == 'enum':
                return None, 'its type is an enum'
            need.append((u, '%s %s;' % (k, u)))
        elif k == 'enum':
            return None, 'its type is an enum'
        else:
            block = (k, u)
    return finish(e, el, name, arr, need, block, n, room)


def doc(done, started, types, why, unknown, D, fn, lo):
    ro = sum(1 for v in D if v not in fn and int(v, 16) < lo)
    L = ['# The game\'s variables', '',
         'Generated by `tools/datadefs.py`. A variable counts once some verified function declares it.', '', '| Variables | |', '|---:|---|',
         '| %s | defined in `Source/Data/Globals.cpp` (with %d types), %d of them that start at another value than zero |' % (format(done, ','), types, started),
         '| %s | not defined yet: a pointer, array or struct that starts at another value than zero |' % format(unknown, ','), '| %s | read-only data (vtables, tables, strings) |' % format(ro, ',')]
    L += ['| %s | not defined yet: %s |' % (format(n, ','), k) for k, n in why.most_common()]
    L += ['', 'The image\'s `.data` section is zero-filled where the original has start values, so the values of those variables have to come',
          'from the code that uses them. Variables above that part start at zero in the original too, and those are the ones defined.', '',
          'What a definition does not claim to know: an array\'s length is the room up to the next known variable, and a struct written as',
          '`aBytes` has only its room measured. Its members are in the units that use it, until a shared header has them.', '']
    open(DOC, 'w').write('\n'.join(L))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--symbols')
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    D, fn = collect(), functions()
    lo, zero, end = zero_from()
    vas = sorted(int(v, 16) for v in D if v not in fn and lo <= int(v, 16) < end)
    all_ = sorted({int(v, 16) for v in D if lo <= int(v, 16) < end})
    img = Image(settings()['image'])
    needs, blocks, lines, why, count = {}, {}, [], collections.Counter(), collections.Counter()
    clash = collections.defaultdict(set)
    done, used = [], set()
    for x in vas:
        va = va_key(x)
        k = bisect.bisect_right(all_, x)
        start, room = None, (all_[k] if k < len(all_) else end) - x
        if x < zero:
            t = D[va]['types'].most_common(1)[0][0].replace('const ', '')
            n = struct.calcsize(start_values.FORMAT[t]) if t in start_values.FORMAT else size_of(t) or room
            raw = img.read(x - BASE, min(n, zero - x))
            if raw.count(0) != len(raw):
                if t not in start_values.FORMAT:
                    count['start value not in the image'] += 1
                    continue
                start = dict(value=start_values.text(t, raw + bytes(8)))
        r, no = define(va, D[va], (all_[k] if k < len(all_) else end) - x)
        if not r:
            why[no] += 1
            continue
        need, block, line = r
        name = next(iter(D[va]['names']))
        if name in used:
            why['its name belongs to another variable too'] += 1
            continue
        bad = False
        for u, text in need:
            if needs.setdefault(u, text) != text and not (text.startswith(('struct', 'class')) or needs[u] == text):
                bad = True
        if bad:
            why['two units give its typedef two meanings'] += 1
            continue
        if block:
            (kind, u), room = block
            blocks[u] = (kind, min(room, blocks[u][1]) if u in blocks else room)
        used.add(name)
        if start and x < zero:
            line = line[:-1] + ' = %s;' % start['value']
            count['from 93847'] += 1
        done.append((x, line, block and block[0][1]))
    for u in list(needs):
        if u in blocks:
            del needs[u]
    text = ['// The game\'s variables. Those without a start value start at zero. Generated by tools/datadefs.py from the declarations every verified unit agrees on;',
            '// edit the units, not this file.',
            '// An array\'s length is the room up to the next known variable. A struct defined here as aBytes is one whose members are only',
            '// known in the units that use it: its size is the least room any variable of the type has.',
            '#include <cstddef>', '#include <cstdint>', '#include <cstdio>', '#include <emmintrin.h>', '#include <windows.h>', '']
    text += [needs[u] for u in sorted(needs)] + ['']
    for u, (kind, room) in sorted(blocks.items()):
        text.append('%s %s { %schar aBytes[0x%X]; };' % (kind, u, 'public: ' if kind == 'class' else '', room))
    text.append('')
    w = min(100, max(len(l) for _, l, _ in done))
    text += ['%-*s   // %s' % (min(w, 72), l, va_key(x)) for x, l, _ in done]
    text = '\n'.join(text) + '\n'
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    open(OUT, 'w').write(text)
    d = os.path.join(WORK, '_datadefs')
    os.makedirs(d, exist_ok=True)
    src = os.path.join(d, 'Globals.cpp')
    open(src, 'w').write(text)
    obj = compile_units([src])[src]
    print('%d variables defined, %d types; %s' % (len(done), len(needs) + len(blocks), 'compiles' if obj else 'DOES NOT COMPILE'))
    if not obj:
        print(run_cl([src], d, [])[1][:3000])
        sys.exit(1)
    have = {s['name'] for s in Obj(obj).symbols.values() if s['sec'] > 0}
    result = dict(defined=len(done), why=dict(why), start_unknown=count['start value not in the image'])
    if a.symbols:
        sym = json.load(open(a.symbols))['symbols']
        ok = [x for x, _, _ in done if va_key(x) in sym and set(sym[va_key(x)]) <= have]
        off = [(va_key(x), l, list(sym[va_key(x)])[:3]) for x, l, _ in done if va_key(x) in sym and not set(sym[va_key(x)]) <= have]
        print('%d definitions carry the name the units ask for, %d do not' % (len(ok), len(off)))
        for o in off[:12]:
            print('  ', o)
    doc(len(done), count['from 93847'], len(needs) + len(blocks), why, count['start value not in the image'], D, fn, lo)
    if a.commit:
        commit_files([os.path.relpath(OUT, ROOT), os.path.relpath(DOC, ROOT)], 'datadefs: %d of the game\'s variables defined' % len(done))
    for k, n in why.most_common():
        print('%6d  %s' % (n, k))
    print('%6d  start value not in the image' % count['start value not in the image'])


if __name__ == '__main__':
    main()
