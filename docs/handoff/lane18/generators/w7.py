from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1414E5BE0'; s=open(f'{W}{v}/b0.cpp').read(); T='Element_'+v
B=f"    {T}* end() {{ return pData + nSize; }}\n"; assert B in s
BV=[B,f"    {T}* end() {{ return begin() + nSize; }}\n",f"    {T}* end() {{ return &pData[nSize]; }}\n",f"    {T}* end() {{ {T}* p = pData; return p + nSize; }}\n",f"    {T}* end() {{ const unsigned long long n = nSize; return pData + n; }}\n",f"    {T}* end() {{ {T}* p = pData; p += nSize; return p; }}\n"]
I=[": t00(static_cast<Ref_%s&&>(tOther.t00)), t10(static_cast<Weak_%s&&>(tOther.t10)) {}"%(v,v)]
assert I[0] in s
WX="Weak_%s(Weak_%s&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }"%(v,v); assert WX in s
WV=[WX,WX.replace("{ tOther.pRep = nullptr; }","{ tOther.Clear(); }\n    void Clear() { pRep = nullptr; }"),"Weak_%s(Weak_%s&& tOther) { pObject = tOther.pObject; pRep = tOther.pRep; tOther.pRep = nullptr; }"%(v,v),"Weak_%s(Weak_%s&& tOther) : pRep(tOther.pRep) { pObject = tOther.pObject; tOther.pRep = nullptr; }"%(v,v)]
RX=": pObject(tOther.pObject), pRep(tOther.pRep)\n    {\n        tOther.pObject = nullptr;\n        tOther.pRep = nullptr;\n    }"
RV=[RX,"\n    {\n        pObject = tOther.pObject;\n        pRep = tOther.pRep;\n        tOther.pObject = nullptr;\n        tOther.pRep = nullptr;\n    }"]
n=0
for b,x,r in itertools.product(BV,WV,RV): w(v,f'd{n:02d}',rep(rep(rep(s,B,b),WX,x),RX,r)); n+=1
