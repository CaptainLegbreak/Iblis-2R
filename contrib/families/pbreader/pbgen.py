# pbgen.py VA  decls  members  cases   -> writes work/<VA>/candidate.cpp from the 0x1411AC9B0 template
import sys, re, os
import os as _os
HERE = _os.path.dirname(_os.path.abspath(__file__))
ROOT = _os.path.abspath(_os.path.join(HERE, '..', '..', '..'))
FORCE = os.environ.get('PBFORCE', '').split()
va, decls, members, cases = sys.argv[1], open(sys.argv[2]).read(), open(sys.argv[3]).read(), open(sys.argv[4]).read()
import glob; t = open(glob.glob(ROOT + '/queue/*/1411AC9B0/candidate.cpp')[0]).read()
a = t.index("struct ProtoString_1413B9650\n")
b = t.index("#define DO_(EXPRESSION)")
head = t[:a]
mid = decls + "\n// A generated protobuf message (2.x).\nstruct Message_%s\n{\n    const void* pVtbl;                      // 0x00\n    void* pUnknownFields;                   // 0x08\n    uint32 aHasBits[1];                     // 0x10\n    int nCachedSize;                        // 0x14\n%s\n    bool MergePartialFromCodedStream(CodedInputStream* input);\n};\n\n" % (va, members)
body = t[b:].replace('1411AC9B0', va)
s = body.index("        switch (GetTagFieldNumber(tag))\n        {\n") + len("        switch (GetTagFieldNumber(tag))\n        {\n")
e = body.index("        default:\n")
body = body[:s] + cases + body[e:]
out = head + mid + body
if os.environ.get('PBMODE') == 'merge':
    w = out.index('// WireFormatLite::ReadMessageNoVirtual for that message.')
    out = out[:w]
    out = out.replace('inline bool Message_%s::MergePartialFromCodedStream' % va, '// 0x0000000%s\nbool Message_%s::MergePartialFromCodedStream' % (va, va))
elif 'ReadMessage_' in decls:
    out = out.replace('inline bool Message_%s::MergePartialFromCodedStream' % va, '__forceinline bool Message_%s::MergePartialFromCodedStream' % va)
    for fn in FORCE:
        out = out.replace('static inline void %s(' % fn, 'static __forceinline void %s(' % fn).replace('static inline bool %s(' % fn, 'static __forceinline bool %s(' % fn)
out = out.replace('sub_0000000140A6AFF0(', 'ReadVarint32FromArray(')
open(ROOT + '/work/%s/candidate.cpp' % va, 'w').write(out)
