from atom import w,W
import itertools
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/l4.cpp').read()
P=f"        Node{X}** const ppFirst = ppBuckets;\n        const unsigned long long nBuckets = nBucketCount;\n"
P2="        const unsigned long long nBuckets = nBucketCount;\n"+P.split("\n")[0]+"\n"
T=["this","ppBuckets","(const void*)nBucketCount","ppBuckets + nBucketCount","&nBucketCount","&ppBuckets[nBuckets]","ppFirst + nBucketCount"]
A="(nullptr, ppFirst + nBuckets, ppBuckets)"; B="(pNode ? nIndex : nBuckets), ppBuckets)"
assert A in s and B in s
n=0
for i,j in itertools.product(range(7),repeat=2):
    w(v,f'n{i}{j}',s.replace(A,A.replace("ppBuckets)",T[i]+")")).replace(B,B.replace("ppBuckets)",T[j]+")")))
