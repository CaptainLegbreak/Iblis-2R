from atom import w,W
import itertools
from s6 import s,a,b,C,CT,X,v,KY
n=0
TH=["ppBuckets + nBuckets","this","ppBuckets","ppFirst + nBuckets"]
SL=[("Node%s* pFound = *ppSlot;"%X,"pFound"),("struct Found { Node%s* v; } tFound;\n        tFound.v = *ppSlot;"%X,"tFound.v")]
PR=["        const unsigned long long nBuckets = nBucketCount;\n","        const unsigned long long nBuckets = nBucketCount;\n        Node%s** const ppFirst = ppBuckets;\n"%X,"        Node%s** const ppFirst = ppBuckets;\n        const unsigned long long nBuckets = nBucketCount;\n"%X]
SE=["pFound ? nIndex : nBuckets","!pFound ? nBuckets : nIndex"]
for p,t,(wd,wv),c,e in itertools.product(range(3),range(4),SL,(0,1),SE):
    if t==3 and p==0: continue
    pp="ppFirst" if p else "ppBuckets"
    f=f'''{PR[p]}        if (!{pp})
            return Iterator{X}(nullptr, {pp} + nBuckets, {TH[t]});
{KY[0]}        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        const unsigned long long nIndex = nHash & (nBuckets - 1);
        Node{X}** ppSlot = &{pp}[nIndex];
        for (Node{X}* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        {wd}
        return Iterator{X}({wv}, {pp} + ({e.replace("pFound",wv)}), {TH[t]});
'''
    w(v,f'p{n:02d}',(s[:a]+f+s[b:]).replace("Find(const unsigned long long& nKey)","Find(const unsigned long long& key)").replace(C,CT[c])); n+=1
