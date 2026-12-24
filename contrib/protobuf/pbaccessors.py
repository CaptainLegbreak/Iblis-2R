"""Accessors retail keeps out of line, found through the parsers that call them, marked in Source/Proto/*.pb.h.

mutable_x() starts by setting x's has-bit in its message, so the bit names the field: a function a message's own
MergePartialFromCodedStream calls that sets bit n of the message is the accessor of field n. Each body gets a switch of its own:
  known since pbinstall.py     out of line, unless a unit says IBLIS_INLINED_<Class>_<field>
  found here                   inline as protoc has it, unless a unit says IBLIS_KEPT_<Class>_<field>
Run it alone after pbinstall.py; it changes the .pb.h files in place."""
import collections, json, os, re, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(R, 'tools'))
import protogen as P
from common import *


def main():
    P.IMG = Image(settings()['image'])
    found = collections.defaultdict(dict)       # file -> {(class, field): address}
    for va, e in P.NAMES['functions'].items():
        if not e.get('name', '').endswith('::MergePartialFromCodedStream') or va_key(va) not in functions():
            continue
        c = e['name'].rsplit('::', 1)[0]
        if c not in P.BY_CLASS or not os.path.exists(P.header(c)):
            continue
        bits = P.has_bits(c)
        for t in dict.fromkeys(P.calls(va)):
            k = P.role(t)
            if k and k[0] == 'mutable' and k[1] in bits:
                found[P.header(c)][c.split('::')[-1], bits[k[1]]] = t
    n = 0
    for p, fs in found.items():
        s = open(p, encoding='utf-8').read()
        for (c, f), t in fs.items():
            m = re.search(r'(#ifdef IBLIS_OUT_OF_LINE   // retail keeps this accessor at \S+\n)?(inline [^\n]*\* %s::mutable_%s\(\) \{\n(?:  .*\n)*\}\n)(?:#endif\n)?' % (c, f), s)
            if not m:
                continue
            if m.group(1):
                if '0x%016X' % t not in m.group(1):
                    print('address differs', c, f, hex(t), m.group(1).strip())
                    continue
                g = m.group(1).replace('#ifdef IBLIS_OUT_OF_LINE  ', '#if defined(IBLIS_OUT_OF_LINE) || defined(IBLIS_INLINED_%s_%s)  ' % (c, f))
                s = s[:m.start()] + g + s[m.end(1):]
            elif s[:m.start()].endswith('\n') and 'IBLIS_KEPT_%s_%s ' % (c, f) not in s:
                s = s[:m.start()] + '#ifndef IBLIS_KEPT_%s_%s   // retail also has this accessor at 0x%016X\n' % (c, f, t) + m.group(2) + '#endif\n' + s[m.end():]
                a = s.index('class %s : public ' % c)
                b = s.index('\n};', a)
                body = re.sub(r'(\n  inline [^\n]*\* mutable_%s\(\)(?: PROTOBUF_DEPRECATED)?;)(?![^\n]*0x)' % f, r'\1   // 0x%016X' % t, s[a:b])
                s = s[:a] + body + s[b:]
            n += 1
        # `inline` is on the body below as well: without it here, a unit can hold the kept body itself
        s = re.sub(r'(?m)^  inline (::[^\n]*\* mutable_\w+\(\)[^\n]*;\s*// 0x[0-9A-F]{16})$', r'  \1', s)
        open(p, 'w', encoding='utf-8').write(s)
    print(n, 'accessors in', len(found), 'files')


if __name__ == '__main__':
    main()
