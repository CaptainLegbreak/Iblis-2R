from atom import w,W
import itertools
v='140C39250'
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(f'{W}{v}/c300.cpp').read()
S="__forceinline Settings_%s() "%v
C=S+": p08(nullptr), n14(0), n18(0) {}"
D=S+": p08(nullptr) "
CV=[D+"{ memset(&n14, 0, 8); }",D+"{ n18 = 0; n14 = 0; }",D+"{ n14 = n18 = 0; }",D+"{ n18 = n14 = 0; }",D+"{ *(unsigned long long*)&n14 = 0; }"]
T14="    unsigned int n14;                       // 0x14\n"; T18="    unsigned int n18;                       // 0x18\n"
X=[rep(s,C,c) for c in CV]
A=rep(rep(s,T18,""),T14,"    struct Pair { unsigned int a, b; } t14;   // 0x14\n")
X+=[rep(A,C,D[:-1]+", t14() {}"),rep(A,C,D+"{ t14 = Pair(); }"),rep(A,C,D+"{ t14.b = 0; t14.a = 0; }")]
A=rep(rep(s,T18,""),T14,"    unsigned int a14[2];                    // 0x14\n")
X+=[rep(A,C,D[:-1]+", a14() {}"),rep(A,C,D+"{ a14[0] = 0; a14[1] = 0; }"),rep(A,C,D+"{ for (unsigned int& n : a14) n = 0; }")]
Y=[]
for x in X:
    Y.append(x)
    Y.append(rep(x,"HasBits() { memset(a, 0, sizeof(a)); }","HasBits() : a() {}"))
    # base settings: the has bits cleared in the body before
for n,t in enumerate(Y): w(v,f'd{n:02d}',t)
