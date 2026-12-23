from atom import w,W
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/f40.cpp').read()
C=f"Iterator{X}(Node{X}* node, Node{X}** bucket, Node{X}** end) : pNode(node), ppBucket(bucket), ppEnd(end) {{}}"; assert C in s
R=f"        return Iterator{X}(pNode, ppFirst + (pNode ? nIndex : nBuckets), ppFirst + nBuckets);\n"; assert R in s
R0=f"            return Iterator{X}(nullptr, ppFirst + nBuckets, ppFirst + nBuckets);\n"; assert R0 in s
V={}
# 0: third field not set
V['0']=s.replace(C,f"Iterator{X}(Node{X}* node, Node{X}** bucket) : pNode(node), ppBucket(bucket) {{}}").replace(R,f"        return Iterator{X}(pNode, ppFirst + (pNode ? nIndex : nBuckets));\n").replace(R0,f"            return Iterator{X}(nullptr, ppFirst + nBuckets);\n")
# 1: constructed from table, index
V['1']=s.replace(C,f"Iterator{X}(Node{X}* node, Node{X}** first, unsigned long long bucket, unsigned long long count) : pNode(node), ppBucket(first + bucket), ppEnd(first + count) {{}}").replace(R,f"        return Iterator{X}(pNode, ppFirst, pNode ? nIndex : nBuckets, nBuckets);\n").replace(R0,f"            return Iterator{X}(nullptr, ppFirst, nBuckets, nBuckets);\n")
V['2']=s.replace(R,f"        const unsigned long long nFound = pNode ? nIndex : nBuckets;\n        return Iterator{X}(pNode, ppFirst + nFound, ppFirst + nBucketCount);\n")
V['3']=s.replace("const unsigned long long nBuckets = nBucketCount;","unsigned long long nBuckets = nBucketCount;").replace(R,f"        if (pNode)\n            nBuckets = nIndex;\n        return Iterator{X}(pNode, ppFirst + nBuckets, nullptr);\n")
V['4']=s.replace(R,f"        return Iterator{X}(pNode, ppFirst + (pNode ? nIndex : nBuckets), nullptr);\n").replace(R0,f"            return Iterator{X}(nullptr, ppFirst + nBuckets, nullptr);\n")
V['5']=s.replace("Node%s** ppEnd;                   // 0x10"%X,"const void* pMap;                       // 0x10").replace(C,f"Iterator{X}(Node{X}* node, Node{X}** bucket, const void* map) : pNode(node), ppBucket(bucket), pMap(map) {{}}").replace(R,f"        return Iterator{X}(pNode, ppFirst + (pNode ? nIndex : nBuckets), this);\n").replace(R0,f"            return Iterator{X}(nullptr, ppFirst + nBuckets, this);\n")
for k,t in V.items(): assert t!=s; w(v,'g'+k,t)
