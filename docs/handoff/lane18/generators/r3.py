from atom import w
from r1 import src,FAM
from r2 import fix
import itertools
v='14010CF60'; k,z=FAM[v]; X='_'+v
N="    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n    __declspec(noalias) "
GA='''    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
'''
def mk(i,g,f,na,c,par=0):
    s=fix(src(v,k,z,i,0,1,0))
    if g:
        a=s.index("    IAllocator* pAllocator = g_pAllocator;"); b=s.index("}\n",s.index("return pAllocator;"))+2
        s=s[:a]+GA+s[b:]
    e=", ppEnd" if i else ""
    pre=f"        Node{X}** const ppFirst = ppBuckets;\n        const unsigned long long nBuckets = nBucketCount;\n"
    if i: pre+=f"        Node{X}** const ppEnd = ppFirst + nBuckets;\n"
    F=[f'''        if (!ppFirst)
            return Iterator{X}(nullptr, ppFirst + nBuckets{e});
        const unsigned long long nIndex = Hash(nKey) & (nBuckets - 1);
        Node{X}* pNode = *FindLink(ppFirst + nIndex, nKey);
        return Iterator{X}(pNode, ppFirst + (pNode ? nIndex : nBuckets){e});
''',f'''        Node{X}* pNode = nullptr;
        unsigned long long nBucket = nBuckets;
        if (ppFirst)
        {{
            const unsigned long long nIndex = Hash(nKey) & (nBuckets - 1);
            pNode = *FindLink(ppFirst + nIndex, nKey);
            if (pNode)
                nBucket = nIndex;
        }}
        return Iterator{X}(pNode, ppFirst + nBucket{e});
'''][f]
    a=s.index("        if (!ppBuckets)\n"); b=s.index("    }\n};\n",a)
    s=s[:a]+pre+F+s[b:]
    if na: s=s.replace("    InsertResult_1400F9010 Emplace(",N+"InsertResult_1400F9010 Emplace(")
    if c: s=s.replace("Iterator_%s Find(const unsigned long long& nKey)"%v,"Iterator_%s Find(unsigned long long nKey)"%v)
    return s
if __name__=='__main__':
    for q in itertools.product((0,1),repeat=5): w(v,'c'+''.join(map(str,q)),mk(*q))
