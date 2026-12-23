from atom import w,W
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/g5.cpp').read()
a=s.index(f"        Node{X}** const ppFirst = ppBuckets;"); b=s.index("    }\n};\n",a)
IDX="const unsigned long long nIndex = Hash(nKey) & (nBucketCount - 1);"
F=[f'''        if (!ppBuckets)
            return Iterator{X}(nullptr, ppBuckets + nBucketCount, this);
        {IDX}
        Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
        return Iterator{X}(pNode, ppBuckets + (pNode ? nIndex : nBucketCount), this);
''',f'''        const unsigned long long nBuckets = nBucketCount;
        if (!ppBuckets)
            return Iterator{X}(nullptr, ppBuckets + nBuckets, this);
        const unsigned long long nIndex = Hash(nKey) & (nBuckets - 1);
        Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
        return Iterator{X}(pNode, ppBuckets + (pNode ? nIndex : nBuckets), this);
''',f'''        Node{X}** const ppFirst = ppBuckets;
        if (!ppFirst)
            return Iterator{X}(nullptr, ppFirst + nBucketCount, this);
        {IDX}
        Node{X}* pNode = *FindLink(ppFirst + nIndex, nKey);
        return Iterator{X}(pNode, ppFirst + (pNode ? nIndex : nBucketCount), this);
''',f'''        Node{X}* pNode = nullptr;
        unsigned long long nIndex = 0;
        if (ppBuckets)
        {{
            nIndex = Hash(nKey) & (nBucketCount - 1);
            pNode = *FindLink(&ppBuckets[nIndex], nKey);
        }}
        return Iterator{X}(pNode, ppBuckets + (pNode ? nIndex : nBucketCount), this);
''',f'''        if (ppBuckets)
        {{
            {IDX}
            Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
            return Iterator{X}(pNode, ppBuckets + (pNode ? nIndex : nBucketCount), this);
        }}
        return Iterator{X}(nullptr, ppBuckets + nBucketCount, this);
''',f'''        if (ppBuckets == nullptr)
            return Iterator{X}(nullptr, ppBuckets + nBucketCount, this);
        const unsigned long long nHash = Hash(nKey);
        const unsigned long long nIndex = nHash & (nBucketCount - 1);
        Node{X}** ppLink = &ppBuckets[nIndex];
        ppLink = FindLink(ppLink, nKey);
        return Iterator{X}(*ppLink, ppBuckets + (*ppLink ? nIndex : nBucketCount), this);
''']
for k,f in enumerate(F): w(v,f'i{k}',s[:a]+f+s[b:])
# map as const, the key not const
w(v,'i6',s.replace("    const unsigned long long nKey = 0x","    unsigned long long nKey = 0x"))
w(v,'i7',s.replace("Iterator_14010CF60 it = tMap.Find(nKey);\n    if (!it.pNode)","if (!tMap.Find(nKey).pNode)").replace("        it = tMap.Find(nKey);\n    }\n","    }\n    Iterator_14010CF60 it = tMap.Find(nKey);\n"))
