from atom import w,W
import re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open('/home/claude/iblis-2r/queue/matched/140B45EC0/candidate.cpp').read()
s=rep(s,'extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n','')
i=s.index("            // Non-original, no code"); j=s.index("\n",s.index("{ void* pNone",i))+1; s=s[:i]+s[j:]
s=rep(s,"// non-original: __restrict, gives the original's order of loads and stores\n","")
s=rep(s,"* __restrict pResult","* pResult")
i=s.index("static inline unsigned long long Hash_"); j=s.index("}\n",i)+2
s=s[:i]+'''static inline unsigned int Hash_140B46640(unsigned int k)
{
    k ^= k >> 16;
    k *= 0x85EBCA6B;
    k ^= k >> 13;
    k *= 0xC2B2AE35;
    k ^= k >> 16;
    return k;
}
'''+s[j:]
s=rep(s,"(unsigned int)Hash_","Hash_").replace("const unsigned long long& rKey","const unsigned int& rKey")
E='''struct Entry_140B46640
{
    unsigned long long nKey;                // 0x00
};
'''
V='''struct Value_VV
{
    void* p00;                              // 0x00
    unsigned int n08;                       // 0x08
    bool b0C;                               // 0x0C
CTOR};
struct Entry_VV
{
    unsigned int nKey;                      // 0x00
    Value_VV tValue;                        // 0x08
};
'''
for v,ct,ini in (('140B46140',"\n    Value_VV() : p00(nullptr), n08(0), b0C(false) {}\n","pEntry->tValue = Value_VV();"),('140B489D0',"","pEntry->tValue = Value_VV();")):
  for n,(c,x) in enumerate(((ct,ini),(ct,"new (&pEntry->tValue) Value_VV();"),("","pEntry->tValue = {};"),("","memset(&pEntry->tValue, 0, sizeof(Value_VV));"),("","pEntry->tValue = Value_VV();\n    pEntry->tValue.n08 = 0;\n    pEntry->tValue.b0C = false;"))):
    t=rep(s,E,V.replace("CTOR",c)).replace("Entry_140B46640","Entry_VV")
    t=rep(t,"    pEntry->nKey = rKey;\n","    pEntry->nKey = rKey;\n    "+x+"\n")
    t=t.replace("140B45EC0",v).replace("HashMap_140B46640","HashMap_140B464B0").replace("sub_0000000140B46640","sub_0000000140B46750").replace("0x0000000140B46640","0x0000000140B46750").replace("_140B46640","_"+v).replace("VV",v)
    t='#include <new>\nextern "C" void* memset(void*, int, unsigned long long);\n'+t
    w(v,f'a{n}',t)
