from atom import w,W
v='140C39440'
def rep(s,a,b):
    assert a in s,a
    return s.replace(a,b)
n=0
for b in('e0','c20'):
    s=open(f'{W}{v}/{b}.cpp').read()
    P=f"pMaps(new (16) Maps_{v}) {{}}"
    O=f"struct MapsOwner_{v}\n{{\n    Maps_{v}* p;\n\n    MapsOwner_{v}() : p(new (16) Maps_{v}) {{}}\n}};\n"
    O2=f"struct MapsOwner_{v}\n{{\n    Maps_{v}* p;\n\n    explicit MapsOwner_{v}(Maps_{v}* pMaps) : p(pMaps) {{}}\n}};\n"
    D=f"    Maps_{v}* pMaps; "
    A=f"struct Object_{v} :"
    if A not in s: A=f"struct Object_{v} "
    i=s.index("struct Payload_")
    L=[rep(rep(s[:i]+O+s[i:],P,"{}").replace("(pOwner), {}","(pOwner) {}"),D,f"    MapsOwner_{v} tMaps; "),
       rep(rep(s[:i]+O2+s[i:],P,f"tMaps(new (16) Maps_{v}) {{}}"),D,f"    MapsOwner_{v} tMaps; "),
       rep(s,P,"{}").replace("(pOwner), {}","(pOwner) {}").replace(D,f"    Maps_{v}* pMaps = new (16) Maps_{v}; "),
       rep(s,"{ return GetAllocator()->Alloc(nSize, nAlignment); }","{ IAllocator* pAllocator = GetAllocator(); return pAllocator->Alloc(nSize, nAlignment); }"),
       rep(s,"{ nCount = 0; nBucketCount = 8;",": nCount(0) { nBucketCount = 8;"),
       "// iblis: eh:sc\n"+s,"// iblis: eh:a\n"+s,"// iblis: std:c++17\n"+s,
       rep(s,"__forceinline Session_141125650(","Session_141125650(").replace(f"__forceinline Object_{v}(",f"Object_{v}("),
       rep(s,"void Subscribe();   // 0x0000000141125650","__declspec(noalias) void Subscribe();   // 0x0000000141125650")]
    for t in L: w(v,f'f{n:02d}',t); n+=1
