from atom import w,W
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/g5.cpp').read()
t=s.replace("const void* pMap;                       // 0x10","const void* pThird;                     // 0x10").replace("const void* map) : pNode(node), ppBucket(bucket), pMap(map)","const void* third) : pNode(node), ppBucket(bucket), pThird(third)")
assert t!=s and t.count(", this)")==2
for k,(a,b) in enumerate((("ppFirst","ppFirst"),("nullptr","ppFirst"),("ppFirst","this"),("this","ppFirst"),("ppBuckets","ppBuckets"),("(const void*)nBuckets","ppFirst"),("ppFirst","pNode"),("nullptr","ppFirst + nIndex"),("nullptr","&nKey"))):
    i=t.index(", this)"); u=t[:i]+f", {a})"+t[i+7:]; i=u.index(", this)"); u=u[:i]+f", {b})"+u[i+7:]
    w(v,f'l{k}',u)
# four fields: the bucket array and the count
