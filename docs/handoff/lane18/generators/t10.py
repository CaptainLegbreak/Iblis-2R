from atom import w,W
import itertools
v='140C39250'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(f'{W}{v}/b003.cpp').read()
C="__forceinline Settings_%s() : p08(nullptr), a14() { memset(&n10, 0, sizeof(n10)); }"%v
F="    unsigned int n10;\n    unsigned int a14[2];\n"
G="    unsigned int n10;                       // 0x10\n    unsigned int n14;                       // 0x14\n    unsigned int n18;                       // 0x18\n"
H="    struct HasBits { unsigned int a[1]; HasBits() { memset(a, 0, sizeof(a)); } } tHas;   // 0x10\n    unsigned int n14;                       // 0x14\n    unsigned int n18;                       // 0x18\n"
S="__forceinline Settings_%s() "%v
CV=[(G,S+": p08(nullptr), n14(0), n18(0) { memset(&n10, 0, sizeof(n10)); }"),(G,S+": p08(nullptr) { n14 = 0; n18 = 0; memset(&n10, 0, sizeof(n10)); }"),(G,S+": p08(nullptr) { memset(&n10, 0, sizeof(n10)); n14 = 0; n18 = 0; }"),(H,S+": p08(nullptr), n14(0), n18(0) {}"),(H,S+": p08(nullptr), n14(0) { n18 = 0; }"),(G,S+": p08(nullptr), n14(0) { memset(&n10, 0, sizeof(n10)); n18 = 0; }"),(G,S+": p08(nullptr), n10(0), n14(0), n18(0) {}")]
V0="Vector_1410F4210 tLast;                 // 0x440"
VV=[V0,"struct Tail { void* p00; void* p08; void* p10; } tLast = {};   // 0x440"]
B=[" b70(false) {}","{ b70 = false; }"]
for (i,(f,c)),(j,x),(k,b) in itertools.product(enumerate(CV),enumerate(VV),enumerate(B)):
    t=rep(rep(rep(s,C,c),F,f),V0,x)
    if k: t=rep(t,", b70(false) {}"," { b70 = false; }")
    w(v,f'c{i}{j}{k}',t)
