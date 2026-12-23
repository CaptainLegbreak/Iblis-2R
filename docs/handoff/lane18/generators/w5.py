from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='14057AAC0'; s=open(f'{W}{v}/a1.cpp').read()
E0=s[s.index("typedef Ref_%s Element_%s;"%(v,v)):s.index("struct SharedPtr_140548190;")]
R=f"Ref_{v}"; EE=f"Element_{v}"
V=[f"struct {EE}\n{{\n    {R} t;\n\n    {EE}({EE}&& tOther) : t(static_cast<{R}&&>(tOther.t)) {{}}\n}};\ninline void Swap({EE}& tLeft, {EE}& tRight)\n{{\n    Swap(tLeft.t.pObject, tRight.t.pObject);\n    Swap(tLeft.t.pRep, tRight.t.pRep);\n}}\n",
E0.replace("inline void Swap(Ref","inline void SwapRef(Ref")+f"inline void Swap({R}& tLeft, {R}& tRight) {{ SwapRef(tLeft, tRight); }}\n",
E0.replace("    Swap(tLeft.pObject, tRight.pObject);\n    Swap(tLeft.pRep, tRight.pRep);","    void* pObject = tLeft.pObject;\n    tLeft.pObject = tRight.pObject;\n    tRight.pObject = pObject;\n    void* pRep = tLeft.pRep;\n    tLeft.pRep = tRight.pRep;\n    tRight.pRep = pRep;"),
E0.replace("tLeft.pObject, tRight.pObject","tRight.pObject, tLeft.pObject").replace("tLeft.pRep, tRight.pRep","tRight.pRep, tLeft.pRep"),
f"typedef {R} {EE};\ninline void Swap({R}& tLeft, {R}& tRight) {{ tLeft.Swap(tRight); }}\n"]
for n,x in enumerate(V):
    t=rep(s,E0,x)
    if n==4: 
        t=t.replace("        tOther.pRep = nullptr;\n    }\n","        tOther.pRep = nullptr;\n    }\n    void Swap(Ref_%s& tOther)\n    {\n        ::Swap(pObject, tOther.pObject);\n        ::Swap(pRep, tOther.pRep);\n    }\n"%v,1).replace("// A counted reference","template <typename T>\ninline void Swap(T& tLeft, T& tRight);\n// A counted reference").replace("template <typename T>\ninline void Swap(T& tLeft, T& tRight);\ntypedef","typedef")
    w(v,f'b{n}',t)
# types differ: pRep another pointer type
t=s.replace("    void* pRep;  ","    struct RefCount* pRep;  "); w(v,'b5',t)
v='1414E5BE0'; s=open(f'{W}{v}/a1.cpp').read()
L=f"    {'Element_'+v}(Element_{v}&& tOther) : t00(static_cast<Ref_{v}&&>(tOther.t00)), p10(tOther.p10), p18(tOther.p18) {{ tOther.p18 = nullptr; }}\n"; assert L in s
M="    void* p10;                              // 0x10\n    void* p18;                              // 0x18\n"; assert M in s
WK=f'''struct Weak_{v}
{{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Weak_{v}(Weak_{v}&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) {{ tOther.pRep = nullptr; }}
}};
'''
A=f"struct Element_{v}\n"
V=[]
V.append(rep(rep(s,M,f"    Weak_{v} t10;                          // 0x10\n"),L,f"    Element_{v}(Element_{v}&& tOther) : t00(static_cast<Ref_{v}&&>(tOther.t00)), t10(static_cast<Weak_{v}&&>(tOther.t10)) {{}}\n").replace(A,WK+A).replace("Left.p1","Left.t10.p1").replace("Right.p1","Right.t10.p1").replace("t10.p10","t10.pObject").replace("t10.p18","t10.pRep"))
V.append(rep(V[0],"tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }","tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }"))
V.append(rep(s,L,f"    Element_{v}(Element_{v}&& tOther) : t00(static_cast<Ref_{v}&&>(tOther.t00)), p10(tOther.p10)\n    {{\n        p18 = tOther.p18;\n        tOther.p18 = nullptr;\n    }}\n"))
V.append(rep(s,L,f"    Element_{v}(Element_{v}&& tOther) : t00(static_cast<Ref_{v}&&>(tOther.t00)), p10(tOther.p10), p18(Take(tOther.p18)) {{}}\n").replace(A,"inline void* Take(void*& p)\n{\n    void* pOld = p;\n    p = nullptr;\n    return pOld;\n}\n"+A))
X=": pObject(tOther.pObject), pRep(tOther.pRep)\n    {\n        tOther.pObject = nullptr;\n        tOther.pRep = nullptr;\n    }"; assert X in s
for x in list(V[:1])+[s]:
    V.append(rep(x,X,": pObject(tOther.pObject), pRep(tOther.pRep)\n    {\n        tOther.pRep = nullptr;\n        tOther.pObject = nullptr;\n    }"))
    V.append(rep(x,X,"\n    {\n        pObject = nullptr;\n        pRep = nullptr;\n        Swap(pObject, tOther.pObject);\n        Swap(pRep, tOther.pRep);\n    }").replace("// A counted reference","template <typename T>\ninline void Swap(T& tLeft, T& tRight);\n// A counted reference"))
for n,x in enumerate(V): w(v,f'b{n}',x)
