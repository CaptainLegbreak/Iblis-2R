from atom import w,W
import itertools
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/l4.cpp').read()
a=s.index(f"        Node{X}** const ppFirst = ppBuckets;"); b=s.index("    }\n};\n",a)
C=f"Iterator{X}(Node{X}* node, Node{X}** bucket, const void* third) : pNode(node), ppBucket(bucket), pThird(third) {{}}"; assert C in s
CT=[C,f"Iterator{X}(Node{X}* node, Node{X}** bucket, const void* third)\n    {{\n        pNode = node;\n        pThird = third;\n        ppBucket = bucket;\n    }}",f"Iterator{X}(Node{X}* node, Node{X}** bucket, const void* third)\n    {{\n        pThird = third;\n        ppBucket = bucket;\n        pNode = node;\n    }}"]
TH=["ppBuckets + nBucketCount","this","ppBuckets"]
WR=[("Node%s* pFound = *ppSlot;"%X,"pFound"),("struct Found { Node%s* v; } tFound;\n        tFound.v = *ppSlot;"%X,"tFound.v")]
KY=["        unsigned long long nKey = key;\n        unsigned long long nHash = nKey;\n","        const unsigned long long& nKey = key;\n        unsigned long long nHash = nKey;\n"]
n=0
for c,t,(wd,wv),k in itertools.product(range(3),range(3),WR,KY):
    f=f'''        if (!ppBuckets)
            return Iterator{X}(nullptr, ppBuckets + nBucketCount, {TH[t]});
{k}        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        const unsigned long long nIndex = nHash & (nBucketCount - 1);
        Node{X}** ppSlot = &ppBuckets[nIndex];
        for (Node{X}* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        {wd}
        return Iterator{X}({wv}, ppBuckets + (!{wv} ? nBucketCount : nIndex), {TH[t]});
'''
    w(v,f'o{n:02d}',(s[:a]+f+s[b:]).replace("Find(const unsigned long long& nKey)","Find(const unsigned long long& key)").replace(C,CT[c])); n+=1
