from atom import w,W
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/i1.cpp').read()
SIG=f"void sub_0000000{v}(IdObjectMap_1400F9010& tMap, Unread{X} tUnread, const void* pSource)\n{{\n    Unread{X} tCopy = tUnread;\n"; assert SIG in s
V=[SIG.replace("pSource)","pSource, void* pUnused4)"),
SIG.replace("pSource)","pSource, void* pUnused4, void* pUnused5)"),
SIG.replace("IdObjectMap_1400F9010& tMap","IdObjectMap_1400F9010* pMap").replace("{\n    Unread","{\n    IdObjectMap_1400F9010& tMap = *pMap;\n    Unread"),
SIG.replace(f"Unread{X} tUnread, const void* pSource",f"Unread{X} tUnread, const unsigned long long* pSource"),
]
for k,x in enumerate(V): w(v,f'j{k}',s.replace(SIG,x))
# copy after the key
K="    const unsigned long long nKey = 0xAE27289007417BE3;\n"
w(v,'j4',s.replace(f"    Unread{X} tCopy = tUnread;\n"+K,K+f"    Unread{X} tCopy = tUnread;\n"))
# struct key
w(v,'j5',s.replace(K,"    struct Id { unsigned long long n; } tKey = { 0xAE27289007417BE3 };\n    const unsigned long long& nKey = tKey.n;\n"))
# the owner as a named local
E=f"        tMap.Emplace(nKey, Owned_1400F9010(new (16) Buffer{X}()));\n"; assert E in s
w(v,'j6',s.replace(E,f"        {{\n            Owned_1400F9010 tOwned(new (16) Buffer{X}());\n            tMap.Emplace(nKey, static_cast<Owned_1400F9010&&>(tOwned));\n        }}\n"))
w(v,'j7',s.replace(E,f"        Buffer{X}* pNew = new (16) Buffer{X}();\n        tMap.Emplace(nKey, Owned_1400F9010(pNew));\n"))
# whole as an inline Get-or-add
b=s.index("    Iterator%s it = tMap.Find(nKey);"%X); e=s.index("    pBuffer->Set(")
G=s[b:e]
H=f"// Finds the bytes of a component, adding them when they are missing.\ninline Buffer{X}* GetOrAdd(IdObjectMap_1400F9010& tMap, %s nKey)\n{{\n"+G.replace(f"    Buffer{X}* pBuffer = ","    return ")+"}\n"
m=s.index("// Sets the bytes of one component")
for k,t in (('8',"const unsigned long long&"),('9',"unsigned long long")):
    w(v,'j'+k,s[:m]+H%t+s[m:b]+f"    Buffer{X}* pBuffer = GetOrAdd(tMap, nKey);\n"+s[e:])
