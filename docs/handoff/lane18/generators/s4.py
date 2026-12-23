from atom import w,W
v='14010CF60'; X='_'+v
P=f"        Node{X}** const ppFirst = ppBuckets;\n        const unsigned long long nBuckets = nBucketCount;\n"
P2="        const unsigned long long nBuckets = nBucketCount;\n"+P.split("\n")[0]+"\n"
n=0
for b in('l4','l5'):
    s=open(f'{W}{v}/{b}.cpp').read(); assert P in s
    for p in (P,P2):
        for x in("","n"):
            t=s.replace(P,p)
            if x: t=t.replace("(ppFirst + nIndex","(&ppBuckets[nIndex]")
            w(v,f'm{n}a',t)
            w(v,f'm{n}b',t.replace("ppFirst + (pNode ? nIndex : nBuckets)","ppFirst + (pNode ? nIndex : nBucketCount)"))
            w(v,f'm{n}c',t.replace("ppFirst + (pNode ? nIndex : nBuckets), ppBuckets","ppFirst + (pNode ? nIndex : nBuckets), (const void*)nBucketCount").replace("(nullptr, ppFirst + nBuckets, ppBuckets","(nullptr, ppFirst + nBuckets, (const void*)nBucketCount"))
            w(v,f'm{n}d',t.replace("(nullptr, ppFirst + nBuckets, ppBuckets","(nullptr, ppFirst + nBuckets, (const void*)nBucketCount"))
            n+=1
