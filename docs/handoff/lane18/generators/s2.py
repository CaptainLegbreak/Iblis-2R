from atom import w,W
import itertools
v='14010CF60'; X='_'+v
s=open(f'{W}{v}/i1.cpp').read()
a=s.index("inline Node%s** FindLink("%X); b=s.index("struct IdObjectMap_1400F9010",a)
L=[s[a:b],f'''inline Node{X}** FindLink(Node{X}** ppLink, unsigned long long nKey)
{{
    for (; *ppLink; ppLink = &(*ppLink)->pNext)
    {{
        if ((*ppLink)->nKey == nKey)
            break;
    }}
    return ppLink;
}}
''',f'''inline Node{X}** FindLink(Node{X}** ppLink, unsigned long long nKey)
{{
    while (*ppLink && (*ppLink)->nKey != nKey)
        ppLink = &(*ppLink)->pNext;
    return ppLink;
}}
''',f'''inline Node{X}** FindLink(Node{X}** ppLink, unsigned long long nKey)
{{
    for (Node{X}* pNode = *ppLink; pNode; pNode = *ppLink)
    {{
        if (nKey == pNode->nKey)
            return ppLink;
        ppLink = &pNode->pNext;
    }}
    return ppLink;
}}
''',s[a:b].replace("(Node%s** ppLink, unsigned long long nKey)"%X,"(Node%s** ppLink, const unsigned long long& nKey)"%X)]
ha=s.index("inline unsigned long long Hash("); hb=s.index("}\n",ha)+2
H=[s[ha:hb],'''inline unsigned long long Mix(unsigned long long x) { return x ^ (x >> 33); }
inline unsigned long long Hash(const unsigned long long& nKey)
{
    return Mix(Mix(Mix(nKey) * 0xFF51AFD7ED558CCDull) * 0xC4CEB9FE1A85EC53ull);
}
''','''inline unsigned long long Hash(unsigned long long k)
{
    k = (k ^ (k >> 33)) * 0xFF51AFD7ED558CCDull;
    k = (k ^ (k >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return k ^ (k >> 33);
}
''','''struct Hasher
{
    unsigned long long operator()(const unsigned long long& nKey) const
    {
        unsigned long long x = nKey >> 33;
        x = (x ^ nKey) * 0xFF51AFD7ED558CCDull;
        x = (x ^ (x >> 33)) * 0xC4CEB9FE1A85EC53ull;
        return x ^ (x >> 33);
    }
};
inline unsigned long long Hash(const unsigned long long& nKey) { return Hasher()(nKey); }
''']
R="        const unsigned long long nIndex = Hash(nKey) & (nBuckets - 1);\n"
assert R in s
I=[R,"        const unsigned long long nHash = Hash(nKey);\n        const unsigned long long nIndex = nHash & (nBuckets - 1);\n","        const unsigned long long nMask = nBuckets - 1;\n        const unsigned long long nIndex = nMask & Hash(nKey);\n"]
n=0
for l,h,i in itertools.product(L,H,I):
    w(v,f'k{n:02d}',s.replace(s[a:b],l).replace(s[ha:hb],h).replace(R,i)); n+=1
