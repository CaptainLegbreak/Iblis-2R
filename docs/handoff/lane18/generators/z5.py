from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='14055C7A0'; s=open(f'{W}{v}/a0.cpp').read()
a=s.index("struct alignas(16) Vector4_"); b=s.index("struct Element_1405BB780\n"); c=s.index("};\n",b)+3
F="3.402823466e+38f"
P=f"struct Pair_{v}\n{{\n    Vector4_{v} a;\n    Vector4_{v} b;\n}};\n"
V1=f"struct alignas(16) Vector4_{v}\n{{\n    float a[4];\n}};\n"
V0=s[a:s.index(f"struct Pair_{v}")]
V2=f"#include <xmmintrin.h>\ntypedef __m128 Vector4_{v};\n"
EM=f"struct Element_1405BB780\n{{\n    Pair_{v} tFirst;                        // 0x00\n    Pair_{v} tSecond;                       // 0x20\n    Vector4_{v} tMin = {{ {F}, {F}, {F}, 1.0f }};   // 0x40\n    Vector4_{v} tMax = {{ -{F}, -{F}, -{F}, 1.0f }};   // 0x50\n}};\n"
BX=f"struct Box_{v}\n{{\n    Vector4_{v} tMin;\n    Vector4_{v} tMax;\n\n    Box_{v}() : tMin{{ {F}, {F}, {F}, 1.0f }}, tMax{{ -{F}, -{F}, -{F}, 1.0f }} {{}}\n}};\n"
EB=f"struct Element_1405BB780\n{{\n    Pair_{v} tFirst;                        // 0x00\n    Pair_{v} tSecond;                       // 0x20\n    Box_{v} tBox;                           // 0x40\n}};\n"
OB=s[s.index("// A box that holds"):b]
OPT=[V0+P+EM,V1+P+EM.replace("float","float"),V2+P+EM,V0+P+BX+EB,V1+P+OB+EB,V2+P+OB+EB,V2+P+BX+EB,
 V0+f"struct Pair_{v}\n{{\n    float a[4];\n    float b[4];\n}};\n".replace("struct Pair","struct alignas(16) Pair")+OB+EB]
for n,o in enumerate(OPT): w(v,f'b{n}',s[:a]+o+s[c:])
