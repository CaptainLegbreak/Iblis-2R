#!/usr/bin/env python3
"""The helpers of the generated protobuf code that retail keeps out of line, as protobuf's own source.

  protohelpers.py [--kind mutable|add|read|write|size] [--jobs N] [--commit] [VA ...]

  mutable   X::mutable_y()                              the text of its .pb.h
  add       RepeatedPtrField<T>::Add()                  google/protobuf/repeated_field.h
  read      WireFormatLite::ReadMessageNoVirtual<T>     google/protobuf/wire_format_lite_inl.h, as are the next two
  write     WireFormatLite::WriteMessageNoVirtualToArray<T>
  size      WireFormatLite::MessageSizeNoVirtual<T>
A helper that makes a message is drafted from the element's verified New (protogen.py), which has the constructor as it was inlined.
The linker folded equal helpers of several classes into one: the first name that matches is taken. match.py judges every draft."""
import argparse, collections, json, os, re, shutil, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from multiprocessing import Pool
from common import *
import protogen as P

F, N = P.FORCE, P.NOINLINE
TEXT = {
    'read': '''template <> bool WireFormatLite::ReadMessageNoVirtual< ::%(T)s>(
    io::CodedInputStream* input, ::%(T)s* value) {
  uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->
      ::%(T)s::MergePartialFromCodedStream(input))
    return false;
  // Make sure that parsing stopped when the limit was hit, not at an endgroup
  // tag.
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}''',
    'write': '''template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::%(T)s>(
    int field_number, const ::%(T)s& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::%(T)s::GetCachedSize(), target);
  return value.::%(T)s
      ::SerializeWithCachedSizesToArray(target);
}''',
    'size': '''template <> int WireFormatLite::MessageSizeNoVirtual< ::%(T)s>(
    const ::%(T)s& value) {
  return LengthDelimitedSize(
      value.::%(T)s::ByteSize());
}'''}
MEMBER = {'read': 'MergePartialFromCodedStream', 'write': 'SerializeWithCachedSizesToArray', 'size': 'ByteSize'}


def helpers():
    """(kind, address) -> names: a class, or (class, field) for an accessor"""
    out = collections.defaultdict(list)
    for c in P.BY_CLASS:
        if os.path.exists(P.header(c)):
            s = open(P.header(c), encoding='utf-8').read()
            a = s.find('\nclass %s : public ' % c.split('::')[-1])
            for f, va in re.findall(r'\n  (?:inline )?::[^\n]*\* mutable_(\w+)\(\)[^\n]*// (0x[0-9A-F]{16})', s[a:s.find('\n};', a)]) if a >= 0 else ():
                out['mutable', int(va, 16)].append((c, f))
    for kind, fn in (('read', 'ReadMessageNoVirtual'), ('write', 'WriteMessageNoVirtualToArray'), ('size', 'MessageSizeNoVirtual')):
        for c, (a, _) in P.kept_helpers(fn).items():
            out[kind, a].append(c)
    for c, a in P.known_adds().items():
        if c in P.BY_CLASS:
            out['add', a].append(c)
    return out


def include(c):
    return '#include "%s.pb.h"' % P.BY_CLASS[c]['file'][:-6]


def new_source(t):
    """A message's verified New, up to New itself: its switches, includes, constructor and destructor."""
    for va, e in P.NAMES['functions'].items():
        if e.get('name') == t + '::New':
            p = os.path.join(Q, 'matched', short(va_key(va)), 'candidate.cpp')
            s = open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''
            if 'as protoc wrote it in' in s[:400]:
                i = s.index('// %s\n' % va_key(va))
                return s[s.index('\n#') + 1 if '\n#' in s[:i] else 0:i]
    return None


def drafts(kind, va, who):
    """Candidate sources for one name of a helper."""
    mark = '// %s\n' % va_key(va)
    note = '// The switches below are what link-time code generation did here, not part of the source.\n'
    if kind in ('mutable', 'add'):
        if kind == 'mutable':
            c, f = who
            cls = c.split('::')[-1]
            s = open(P.header(c), encoding='utf-8').read()
            m = re.search(r'^inline (::([\w:]+)\*) %s::(mutable_%s\(\) \{\n.*?^\}\n)' % (cls, f), s, re.M | re.S)
            if not m:
                return
            t = m.group(2)
            body = mark + '%s %s::%s' % (m.group(1), c, m.group(3))
            guard = '#define IBLIS_KEPT_%s_%s\n' % (cls, f)
            title = '// %s::mutable_%s, as protoc wrote it in %s.pb.h\n' % (c, f, P.BY_CLASS[c]['file'][:-6].split('/')[-1])
            inc = include(c) + '\n'
        else:
            t, title, guard, inc = who, '// RepeatedPtrField<%s>::Add, from google/protobuf/repeated_field.h\n' % who, '', ''
            guard = '\n'.join(P.declare_adds(['template <> ::%s* RepeatedPtrField< ::%s>::Add();   // %s' % (t, t, va_key(va))])).replace(
                '// kept out of line by link-time code generation\n', '') + '\n'
            body = 'namespace google {\nnamespace protobuf {\n\n%stemplate <> ::%s* RepeatedPtrField< ::%s>::Add() {\n' % (mark, t, t) + \
                   '  return RepeatedPtrFieldBase::Add<TypeHandler>();\n}\n\n}  // namespace protobuf\n}  // namespace google\n'
        base = new_source(t) if t in P.BY_CLASS else None
        ctor = next((int(a, 16) for a, e in P.NAMES['functions'].items() if e.get('name') == t + '::' + t.split('::')[-1]), 0)
        if base:
            k = base.index('#include "%s.pb.h"' % P.BY_CLASS[t]['file'][:-6])
            empty = '#define IBLIS_KEPT_EMPTY_STRING\n'
            has = 0x1406A3620 in P.calls(va)
            b = base.replace(empty, '')
            k = b.index('#include "%s.pb.h"' % P.BY_CLASS[t]['file'][:-6])
            yield title + note + (empty if has else '') + b[:k] + guard + inc + b[k:] + body
        else:
            yield title + guard + inc + ('' if kind == 'mutable' else include(t) + '\n') + '#include "google/protobuf/generated_ltcg.h"\n\n' + body
        if base:            # the constructor called
            yield title + guard + inc + include(t) + '\n#include "google/protobuf/generated_ltcg.h"\n\n' + body
        return
    t = who
    fn = MEMBER[kind]
    own = next((int(a, 16) for a, e in P.NAMES['functions'].items() if e.get('name') == t + '::' + fn), 0)
    called = P.calls(va)
    body = 'namespace google {\nnamespace protobuf {\nnamespace internal {\n\n' + mark + TEXT[kind] % dict(T=t) + \
           '\n\n}  // namespace internal\n}  // namespace protobuf\n}  // namespace google\n'
    title = '// WireFormatLite::%s<%s>, from google/protobuf/wire_format_lite_inl.h\n' % (P.HELPER[fn], t)
    inner = [('', '')]
    if own not in called:           # the message's own function was inlined: take it as protogen.py drafts it
        a = own and os.path.join(Q, 'matched', short(va_key(own)), 'candidate.cpp')
        s = open(a, encoding='utf-8', errors='replace').read() if a and os.path.exists(a) else ''
        if 'as protoc wrote it in' in s[:400]:
            i = s.index('// %s\n' % va_key(own))
            j = s.index('#include')
            defs = re.sub(r'\A(?://[^\n]*\n)+', '', s[:j])
            inner = [(defs, s[j:i] + '__forceinline ' + s[i:].split('\n', 1)[1] + '\n')]
        else:
            cls = t.split('::')[-1]
            text = P.function_text(open(P.header(t)[:-1] + 'cc', encoding='utf-8').read(), cls, fn)[1]
            if text:
                inner = [('', include(t) + '\n#include "google/protobuf/generated_ltcg.h"\n\n__forceinline ' + P.qualify(re.sub(r'^IBLIS_\w+ ', '', text), t.rsplit('::', 1)[0], cls, fn) + '\n\n')]
    if kind == 'read':
        sets = [['IBLIS_READ', 'IBLIS_POP_LIMIT ' + F], ['IBLIS_READ'], ['IBLIS_PLAIN'], []]
    elif kind == 'write':
        kept = ['IBLIS_KEPT_' + P.WRITERS[x] for x in dict.fromkeys(called) if x in P.WRITERS]
        sets = [[], ['IBLIS_WRITER ' + F] + kept, ['IBLIS_PLAIN']]
    else:
        sets = [[], ['IBLIS_READ'], ['IBLIS_PLAIN']]
    for defs, text in inner:
        for x in sets:
            d = ''.join('#define %s\n' % y for y in x if '#define ' + y.split()[0] + ' ' not in defs + ' ' and '#define ' + y.split()[0] + '\n' not in defs)
            yield title + (note if d or defs else '') + d + defs + (text or include(t) + '\n#include "google/protobuf/generated_ltcg.h"\n\n') + body


def work(job):
    import match
    kind, va, names = job
    if P.IMG is None:
        P.IMG = Image(settings()['image'])
    d = os.path.join(WORK, '_protohelpers', short(va_key(va)))
    os.makedirs(d, exist_ok=True)
    p, first = os.path.join(d, 'candidate.cpp'), ('NO_DRAFT', '')
    for who in names[:4]:
        try:
            for text in drafts(kind, va, who):
                open(p, 'w', encoding='utf-8').write(text)
                r = match.run(va_key(va), p, P.IMG, log=False)
                if r['status'] == 'EQUAL':
                    return kind, va, 'EQUAL', str(who)
                if first[0] in ('NO_DRAFT', 'COMPILE_ERROR') or r['status'] == 'INCONSISTENT':
                    first = r['status'], ' | '.join(r['problems'][:2])[:420]
        except Exception as x:
            first = 'ERROR', '%s: %s' % (type(x).__name__, x)
    return (kind, va) + first


def apply(vas):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    for va in vas:
        dst = os.path.join(Q, 'matched', short(va_key(va)))
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_protohelpers', short(va_key(va)), 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='protohelpers', chat=None, verified=now, verifier=settings().get('name'),
                                                  what=["protobuf's own source"], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('va', nargs='*')
    ap.add_argument('--kind')
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    P.load_paths()
    P.IMG = Image(settings()['image'])
    st = functions()
    jobs = [(k, va, n) for (k, va), n in sorted(helpers().items()) if (not a.kind or k == a.kind) and (not a.va or va_key(va) in map(va_key, a.va)) and
            st.get(va_key(va), {}).get('state') not in (None, 'middleware', 'missing', 'protected', 'stub')]
    if a.limit:
        jobs = jobs[::max(1, len(jobs) // a.limit)][:a.limit]
    stats, good = collections.Counter(), []
    with Pool(a.jobs) as pool:
        for k, va, s, why in pool.imap_unordered(work, jobs):
            stats[k, s] += 1
            if s == 'EQUAL':
                good.append(va)
            else:
                print(k, short(va_key(va)), s, why, flush=True)
    for k, n in sorted(stats.items()):
        print(n, *k)
    json.dump(good, open(os.path.join(WORK, '_protohelpers', 'equal.json'), 'w'))
    have = [v for v in good if os.path.exists(os.path.join(Q, 'matched', short(va_key(v)), 'candidate.cpp'))]
    print('%d equal, %d of them verified already' % (len(good), len(have)))
    if a.commit and have:
        commit_and_push(['queue/matched'], "protohelpers: %d helpers are now protobuf's own source" % len(have), lambda: apply(have), tries=40)


if __name__ == '__main__':
    main()
