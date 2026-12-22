"""gen_map.py: blz chained hash maps, the insert-or-find functions (operator[]), written from a few facts.

94 of these were open on 2026-12-22 (find one by `divss xmm0,xmm1; comiss xmm0,[reg+0x18]` and a second call of the rehash
function). They all have one shape: make the buckets on first use, hash the key, walk the chain, and when the key is not there
allocate a node of 0x10-aligned memory, link it at the head of its bucket, fill the key and an empty value, count it and
double the table when it is too full. What differs is the key, the value, the rehash function and how the node is filled.

  python3 contrib/families/hashmap/gen_map.py <VA> <outdir>    writes every variant of one of the EXAMPLES as <outdir>/<name>.cpp
  python3 tools/match.py <VA> --scratch --src <outdir>/<name>.cpp

For a new function add a line to EXAMPLES:
  variants(va, rehash va, key, value type, value definition)   key is 'str' (0x140064860 / 0x140069FB0) or an integer type
  custom_key(...)                                              a struct key: its definition, its hash and its equality
and match all the variants. What decides, in the order it mattered:
  - `cache` (the 0 or 1 in the name): is the bucket pointer kept in a register over the first rehash call, or read again?
  - `found`: g = one variable for the found and the new node, f and e = two.
  - how the pair is filled (the end of the name). The original saves a callee-saved register it never uses, or gives the node
    one register later: that is the this-pointer of an inlined member. `0` and `dk` (a __forceinline CopyFrom), `cn`
    (placement new of the node with a constructor) and `bn` (placement new of the pair with one) are the ones that matched.
  - the value: default member initialisers with `T()` clear the last field's 8 bytes first (`mov [node+0x48],rax` before the
    others); a constructor that sets the fields stores each one by itself, in its own order; an aggregate becomes xmm stores.
  - for string keys `nBucket = hash; nBucket &= nBuckets - 1;`, not one expression (which register holds the index).
Inserts that return {iterator, inserted} are the other shape: start from 0x14116CD30 (integer key) or 0x140CAA0F0 (string key).
Written by 2r-qssz, 2026-12-22.
"""
import os, re, sys
def c(s,a,b):
    assert a in s, a
    return s.replace(a,b)
AL='''struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_@@
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
'''
STR='''struct String_140CA9E50
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_140035890(const String_140CA9E50& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
};
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

'''
HASH='''inline unsigned long long Hash_@@(const KT& tKey)
{
    unsigned long long x = static_cast<KX>(tKey);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

struct Node_@@;
inline Node_@@** FindLink_@@(Node_@@** ppLink, const KT& tKey);

'''
FIND='''inline Node_@@** FindLink_@@(Node_@@** ppLink, const KT& tKey)
{
    Node_@@* pNode = *ppLink;
    while (pNode)
    {
        if (tKey == pNode->tPair.tKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

'''

def src(V,rh,key,vtype,vdef,cache=1,comment='Returns the value kept under a key, made empty when there is none.',method=1,tail=None,copy='cf',found='g',kx='unsigned long long',vinit='()',types=None):
    """key: 'str' or a C type"""
    T='HashTable_'+rh if types is None else types; s='#include <new>\n'+AL+'\nstruct %s;\nvoid sub_0000000%s(%s* pMap, unsigned long long nRequested);   // 0x0000000%s\n\n'%(T,rh,T,rh)
    if key=='str': s+=STR; KT='String_140CA9E50'; kf='String_140035890 tKey;'; ks=0x28
    else: s+=HASH.replace('KT',key).replace('KX',kx); KT=key; kf=key+' tKey;'
    s+=vdef.strip()+'\n\n'
    s+='''struct Pair_@@
{
    KF
    VT tValue;

    __forceinline void CopyFrom(const KT& t)
    {
        CK
        ::new (static_cast<void*>(&tValue)) VTVI;
    }
};
struct Node_@@
{
    Node_@@* pNext;                             // 0x00
    Pair_@@ tPair;                              // 0x08
};

'''.replace('CK','::new (static_cast<void*>(&tKey)) String_140035890(t);' if key=='str' else 'tKey = t;').replace('KF',kf).replace('KT',KT).replace('VTVI',vtype+vinit).replace('VT',vtype)
    if key!='str': s+=FIND.replace('KT',KT)
    s+='''// A chained hash map with a power-of-two bucket count.
struct Map_@@
{
    unsigned long long nBuckets;                // 0x00
    Node_@@** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    VT& operator[](const KT& tKey);
};
'''.replace('VT',vtype).replace('KT',KT)
    BB='ppFirst' if cache else 'ppBuckets'
    b='{\n'
    if cache: b+='    Node_@@** ppFirst = ppBuckets;\n    if (!ppFirst)\n    {\n        sub_0000000RH(reinterpret_cast<TT*>(this), nBuckets);\n        ppFirst = ppBuckets;\n    }\n'
    else: b+='    if (!ppBuckets)\n        sub_0000000RH(reinterpret_cast<TT*>(this), nBuckets);\n'
    if key=='str':
        b+='    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);\n    nBucket &= nBuckets - 1;\n    Node_@@** ppBucket = &B_B[nBucket];\n    Node_@@* pFound = *reinterpret_cast<Node_@@**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));\n'
    else:
        b+='    Node_@@** ppBucket = &B_B[Hash_@@(tKey) & (nBuckets - 1)];\n    Node_@@* pFound = *FindLink_@@(ppBucket, tKey);\n'
    al='''        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_@@**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_@@), 16);
        VV = static_cast<Node_@@*>(pMemory);
        NN->pNext = *ppBucket;
        NN->tPair.CopyFrom(tKey);
        *ppBucket = NN;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000RH(reinterpret_cast<TT*>(this), nBuckets * 2);
'''
    if found=='g': b+='    if (!pFound)\n    {\n'+al.replace('VV','pFound').replace('NN','pFound')+'    }\n    return pFound->tPair.tValue;\n}\n'
    elif found=='f': b+='    if (!pFound)\n    {\n'+al.replace('VV','Node_@@* pNode').replace('NN','pNode')+'        return pNode->tPair.tValue;\n    }\n    return pFound->tPair.tValue;\n}\n'
    else: b+='    if (pFound)\n        return pFound->tPair.tValue;\n'+al.replace('\n    ','\n')[4:].replace('VV','Node_@@* pNode').replace('NN','pNode')+'    return pNode->tPair.tValue;\n}\n'
    b=b.replace('B_B',BB).replace('RH',rh).replace('TT*',T+'*')
    if tail is None: s+='\n// '+comment+'\n// 0x0000000@@\n'+vtype+'& Map_@@::operator[](const '+KT+'& tKey)\n'+b
    else: s+='\n__forceinline '+vtype+'& Map_@@::operator[](const '+KT+'& tKey)\n'+b+'\n'+tail.strip()+'\n'
    return s.replace('@@',V)

def allv(V,rh,key,vt,vd,**k):
    r=[]
    for f in 'gfe':
        for ca in (1,0): r.append(('%s%d'%(f,ca),src(V,rh,key,vt,vd,cache=ca,found=f,**k)))
    return r

def pairs(V,s):
    """other ways to build the node's pair"""
    r=[('0',s)]
    m=re.search(r'    __forceinline void CopyFrom\(const (.*?)& t\)\n    \{\n        (.*?)\n        (.*?)\n    \}\n',s,re.S); K=m[1]; kset,vset=m[2],m[3]
    vt=re.search(r'\) (\w+)(\(\)|\{\});',vset)[1]
    L=re.search(r'( +)(\w+)->pNext = \*ppBucket;\n +\2->tPair\.CopyFrom\(tKey\);\n',s); ind,nd=L[1],L[2]
    st=re.search(r' +(Node_\w+\* pNode|pFound) = static_cast<Node_\w+\*>\(pMemory\);\n',s)
    P='Pair_'+V; N='Node_'+V
    F=lambda b:s.replace(m[0],b)
    r.append(('i',s.replace(m[0],m[0].replace('__forceinline ','')))) 
    r.append(('dk',F('    __forceinline void CopyFrom(const %s& t)\n    {\n        %s\n        tValue.%s::%s();\n    }\n'%(K,kset,vt,vt))))
    r.append(('km',s.replace(m[0],m[0].replace(kset,'SetKey(t);')+'    __forceinline void SetKey(const %s& t) { %s }\n'%(K,kset))))
    r.append(('vm',s.replace(m[0],m[0].replace(vset,'ClearValue();')+'    __forceinline void ClearValue() { %s }\n'%vset)))
    r.append(('kv',s.replace(m[0],m[0].replace(kset,'SetKey(t);').replace(vset,'ClearValue();')+'    __forceinline void SetKey(const %s& t) { %s }\n    __forceinline void ClearValue() { %s }\n'%(K,kset,vset))))
    for q,fi in (('f','__forceinline '),('n','')):
        t=F('    %s%s(const %s& t) : tKey(t), tValue() {}\n'%(fi,P,K))
        r.append(('a'+q,t.replace(L[0],'%s%s->pNext = *ppBucket;\n%s%s->tPair.%s::%s(tKey);\n'%(ind,nd,ind,nd,P,P))))
        r.append(('b'+q,t.replace(L[0],'%s%s->pNext = *ppBucket;\n%s::new (static_cast<void*>(&%s->tPair)) %s(tKey);\n'%(ind,nd,ind,nd,P))))
        nf='    %s tPair;                              // 0x08\n'%P; assert nf in t
        u=t.replace(nf,nf+'\n    %s%s(%s* p, const %s& t) : pNext(p), tPair(t) {}\n'%(fi,N,N,K))
        r.append(('c'+q,u.replace(st[0]+L[0],st[0].replace('static_cast<%s*>(pMemory)'%N,'::new (pMemory) %s(*ppBucket, tKey)'%N))))
        r.append(('d'+q,u.replace(L[0],'%s%s->%s::%s(*ppBucket, tKey);\n'%(ind,nd,N,N))))
        # key and value copied by a node member
        w=s.replace(nf,nf+'\n    %svoid Fill(%s* p, const %s& t)\n    {\n        pNext = p;\n        tPair.CopyFrom(t);\n    }\n'%(fi,N,K))
        r.append(('e'+q,w.replace(L[0],'%s%s->Fill(*ppBucket, tKey);\n'%(ind,nd))))
    return r

def variants(V,*a,**k):
    return [(n+"_"+m,t) for n,s in allv(V,*a,**k) for m,t in pairs(V,s)]

def custom_key(V,rh,kt,kdef,hashbody,eq,kcopy,vt,vdef,**k):
    """custom key: kt the key's type, kdef its definition, hashbody returns the hash of tKey, eq over a (sought) and b (node's), kcopy sets tKey from t"""
    r=[]
    for f in 'gfe':
        for ca in (1,0):
            s=src(V,rh,kt,vt,vdef,cache=ca,found=f,**k)
            m=re.search(r'inline unsigned long long Hash_%s\(.*?\n\}\n'%V,s,re.S)
            s=s.replace(m[0],(kdef.strip()+'\n\ninline unsigned long long Hash_@@(const %s& tKey)\n{\n%s\n}\n'%(kt,hashbody)).replace('@@',V))
            s=c(s,'if (tKey == pNode->tPair.tKey)','if (%s)'%eq.replace('a.','tKey.').replace('b.','pNode->tPair.tKey.'))
            if kcopy: s=c(s,'        tKey = t;\n','        %s\n'%kcopy)
            for m2,t in pairs(V,s): r.append(('%s%d_%s'%(f,ca,m2),t))
    return r

MIX='''inline unsigned long long Mix_@@(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}
inline void Combine_@@(unsigned long long& nSeed, unsigned int n)
{
    nSeed ^= Mix_@@(n) + 0x9e3779b9u + (nSeed << 6) + (nSeed >> 2);
}
'''

TWO_POINTERS='''// The value: two pointers, null at first.
struct Value_@@
{
    void* pObject;                              // 0x00
    void* pCount;                               // 0x08

    Value_@@() : pObject(nullptr), pCount(nullptr) {}
};'''
STRING='''// The value: a string, empty in its own buffer at first.
struct Value_@@
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    Value_@@()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        aBuffer[0] = 0;
    }
};'''
TABLE='''struct Inner_@@
{
    unsigned long long nBuckets;                // 0x00
    void** ppBuckets;                           // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Inner_@@() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
// The value: a hash table of its own, empty.
struct Table_@@
{
    Inner_@@ tTable;                            // 0x00
};'''
EXAMPLES={
  # the rehash function's own parameter type goes in `types` when it is solved (the submit check compares the declarations)
  '141324C40': lambda: variants('141324C40','140086D30','str','Value_@@',TWO_POINTERS,types='Set_140086D30'),
  '141168140': lambda: variants('141168140','140097280','unsigned int','Value_@@',STRING,types='UIntHashTable_14008B260'),
  '14115C930': lambda: variants('14115C930','140086D30','str','Table_@@',TABLE,types='Set_140086D30'),   # not equal yet
  '14115A230': lambda: custom_key('14115A230','14115A400','Key_14115A230',   # not equal yet: the find loop
      'struct Key_@@\n{\n    unsigned int nFirst;                        // 0x00\n    unsigned int nSecond;                       // 0x04\n};\n'+MIX,
      '    unsigned long long nSeed = 0;\n    Combine_14115A230(nSeed, tKey.nFirst);\n    Combine_14115A230(nSeed, tKey.nSecond);\n    return nSeed;',
      'a.nFirst == b.nFirst && a.nSecond == b.nSecond', None, 'Table_@@', TABLE),
}
if __name__=='__main__':
    if len(sys.argv)<3: sys.exit(__doc__)
    os.makedirs(sys.argv[2],exist_ok=True)
    for name,text in EXAMPLES[sys.argv[1].upper()[-9:]]():
        open(os.path.join(sys.argv[2],name+'.cpp'),'w').write(text)
