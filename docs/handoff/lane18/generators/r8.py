from atom import w,W
import itertools
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/g5.cpp').read()
P=f"        Node{X}** const ppFirst = ppBuckets;\n        const unsigned long long nBuckets = nBucketCount;\n"; assert P in s
O=[P,f"        const unsigned long long nBuckets = nBucketCount;\n        Node{X}** const ppFirst = ppBuckets;\n",f"        const unsigned long long nBuckets = nBucketCount;\n        Node{X}** ppFirst = ppBuckets;\n"]
SG=[("const unsigned long long& nKey",""),("unsigned long long nKey",""),("const unsigned long long& key","        const unsigned long long nKey = key;\n")]
HS=[("inline unsigned long long Hash(unsigned long long x)\n{\n","inline unsigned long long Hash(unsigned long long x)\n{\n"),("inline unsigned long long Hash(unsigned long long x)\n{\n","inline unsigned long long Hash(const unsigned long long& n)\n{\n    unsigned long long x = n;\n")]
FL=[("Node%s** ppLink, unsigned long long nKey)"%X,)*2,("Node%s** ppLink, unsigned long long nKey)"%X,"Node%s** ppLink, const unsigned long long& nKey)"%X)]
CM=[("nKey == pNode->nKey","nKey == pNode->nKey"),("nKey == pNode->nKey","pNode->nKey == nKey")]
G="Find(const unsigned long long& nKey)\n    {\n"; assert G in s or print(s[s.index("Find("):][:200])
n=0
for o,(sg,pre),h,fl,cm in itertools.product(O,SG,HS,FL,CM):
    t=s.replace(P,pre+o).replace(G,f"Find({sg})\n    {{\n").replace(*h).replace(*fl).replace(*cm)
    w(v,f'h{n:02d}',t); n+=1
