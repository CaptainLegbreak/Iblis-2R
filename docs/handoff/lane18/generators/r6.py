from atom import w
from r3 import mk
import r5
v='14010CF60'; X='_'+v
def base(q):
    s=mk(*q); s=s.replace(r5.m,r5.KD+r5.m).replace("void* pUnused","Unread_14010CF60 tUnread")
    return s.replace(r5.a,"{\n    Unread_14010CF60 tCopy = tUnread;\n    const unsigned long long nKey =")
s=base((1,1,0,1,0))
a=s.index(f"        Node{X}** const ppFirst = ppBuckets;"); b=s.index("    }\n};\n",a)
I=lambda n,k,e="ppBuckets + nBucketCount":f"Iterator{X}({n}, {k}, {e})"
F=[f'''        if (!ppBuckets)
            return {I("nullptr","ppBuckets + nBucketCount")};
        const unsigned long long nIndex = Hash(nKey) & (nBucketCount - 1);
        Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
        return {I("pNode","ppBuckets + (pNode ? nIndex : nBucketCount)")};
''',f'''        unsigned long long nBucket = nBucketCount;
        Node{X}* pNode = nullptr;
        if (ppBuckets)
        {{
            const unsigned long long nIndex = Hash(nKey) & (nBucketCount - 1);
            pNode = *FindLink(&ppBuckets[nIndex], nKey);
            if (pNode)
                nBucket = nIndex;
        }}
        return {I("pNode","ppBuckets + nBucket")};
''',f'''        if (!ppBuckets)
            return End();
        const unsigned long long nIndex = Hash(nKey) & (nBucketCount - 1);
        Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
        if (!pNode)
            return End();
        return {I("pNode","ppBuckets + nIndex")};
    }}
    Iterator{X} End()
    {{
        return {I("nullptr","ppBuckets + nBucketCount")};
''',f'''        const unsigned long long nBuckets = nBucketCount;
        if (!ppBuckets)
            return {I("nullptr","ppBuckets + nBuckets","ppBuckets + nBuckets")};
        const unsigned long long nIndex = Hash(nKey) & (nBuckets - 1);
        Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
        return {I("pNode","&ppBuckets[pNode ? nIndex : nBuckets]","ppBuckets + nBuckets")};
''',f'''        Node{X}** const ppFirst = ppBuckets;
        const unsigned long long nBuckets = nBucketCount;
        if (!ppFirst)
            return {I("nullptr","ppFirst + nBuckets","ppFirst + nBuckets")};
        const unsigned long long nIndex = Hash(nKey) & (nBuckets - 1);
        Node{X}* pNode = *FindLink(ppFirst + nIndex, nKey);
        return {I("pNode","ppFirst + (pNode ? nIndex : nBuckets)","ppFirst + nBuckets")};
''',f'''        Node{X}** const ppFirst = ppBuckets;
        unsigned long long nBucket = nBucketCount;
        Node{X}* pNode = nullptr;
        if (ppFirst)
        {{
            const unsigned long long nIndex = Hash(nKey) & (nBucket - 1);
            pNode = *FindLink(ppFirst + nIndex, nKey);
            if (pNode)
                nBucket = nIndex;
        }}
        return {I("pNode","ppFirst + nBucket","ppFirst + nBucketCount")};
''']
n=0
for k,f in enumerate(F):
    t=s[:a]+f+s[b:]; w(v,f'f{k}0',t)
    # two-field iterator, the third left out
    t2=t.replace(f"    Node{X}** ppEnd;                   // 0x10\n\n    Iterator","    Iterator").replace(f"Node{X}** bucket, Node{X}** end) : pNode(node), ppBucket(bucket), ppEnd(end) {{}}",f"Node{X}** bucket, Node{X}** end) : pNode(node), ppBucket(bucket) {{}}")
    w(v,f'f{k}1',t2)
