from atom import w
from r3 import mk
v='14010CF60'
P=[("struct Tag{};\n","Tag tUnused"),("struct Kind { unsigned long long n; };\n","Kind tUnused"),("struct Kind { unsigned int n; Kind(const Kind& o) : n(o.n) {} };\n","Kind tUnused"),("struct Kind { unsigned char n; };\n","Kind tUnused"),("","unsigned long long& nUnused"),("","const char* szUnused"),("struct Kind { unsigned int a, b; };\n","Kind tUnused"),("struct Kind { unsigned long long n; ~Kind() {} };\n","Kind tUnused")]
for q in('01010','11010'):
    s=mk(*map(int,q))
    m="// Sets the bytes of one component,"
    for k,(d,p) in enumerate(P):
        w(v,f'd{q[0]}{k}',s.replace(m,d+m).replace("void* pUnused",p))
    # reads it into a local that is only handed on
    w(v,f'd{q[0]}8',s.replace("struct IdObjectMap_1400F9010& ","").replace("sub_000000014010CF60(IdObjectMap_1400F9010& tMap, void* pUnused, const void* pSource)\n{","sub_000000014010CF60(IdObjectMap_1400F9010* pMap, void* pUnused, const void* pSource)\n{\n    IdObjectMap_1400F9010& tMap = *pMap;"))
    # setter as an inline member taking a const reference to an unused argument
    b=s.index("void sub_000000014010CF60("); body=s[b:]
    t=s[:s.index(m)]+"inline "+body.replace("sub_000000014010CF60(","SetComponent(").replace("void* pUnused","void* const& pUnused")+"\n"+s[s.index(m):b]+"void sub_000000014010CF60(IdObjectMap_1400F9010& tMap, void* pUnused, const void* pSource)\n{\n    SetComponent(tMap, pUnused, pSource);\n}\n"
    w(v,f'd{q[0]}9',t)
