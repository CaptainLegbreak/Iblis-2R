from atom import w
from r1 import src,FAM
v='14010CF60'; k,z=FAM[v]
def fix(s,null=1):
    s=s.replace("inline void* Allocate(unsigned long long nSize) { return GetAllocator()->Alloc(nSize, 0x10); }\n","inline void* operator new(unsigned long long nSize, int nAlignment) noexcept { return GetAllocator()->Alloc(nSize, nAlignment); }\n")
    return s.replace(f"new (Allocate(sizeof(Buffer_{v}))) Buffer_{v}()",f"new (16) Buffer_{v}()").replace("#include <new>\n","")
n=0
for i in(0,1):
  for f in(0,1):
    s=fix(src(v,k,z,i,0,f,0)); w(v,f'b{i}{f}0',s)
    t=s.replace("const void* pSource)\n{\n    const unsigned long long nKey","const void* pSource)\n{\n    unsigned long long nKey")
    w(v,f'b{i}{f}1',s.replace("void* pUnused, const void*","const int& nUnused, const void*"))
    w(v,f'b{i}{f}2',s.replace("void* pUnused, const void*","Owned_1400F9010 tUnused, const void*"))
    w(v,f'b{i}{f}3',s.replace("void* pUnused, const void*","unsigned long long nKind, const void*").replace("const unsigned long long nKey = 0x","(void)&nKind;\n    const unsigned long long nKey = 0x"))
