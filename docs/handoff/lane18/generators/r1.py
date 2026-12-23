from atom import w
import itertools
FAM={'14010CF60':(0xae27289007417be3,8),'14010D3B0':(0x25d52ef20e4035f9,4),'140D08CA0':(0x92ad9be696113006,12)}
def src(v,key,size,it3,par,findform,main,dt=0):
    X='_'+v
    third=("    Node%s** ppEnd;                   // 0x10\n"%X if it3 else "")
    ic=(f"Iterator{X}(Node{X}* node, Node{X}** bucket, Node{X}** end) : pNode(node), ppBucket(bucket), ppEnd(end) {{}}" if it3 else f"Iterator{X}(Node{X}* node, Node{X}** bucket) : pNode(node), ppBucket(bucket) {{}}")
    e=", ppBuckets + nBucketCount" if it3 else ""
    FIND=[f'''        Node{X}** ppBucket = ppBuckets;
        Node{X}* pNode = nullptr;
        unsigned long long nBucket = nBucketCount;
        if (ppBuckets)
        {{
            const unsigned long long nIndex = Hash(nKey) & (nBucketCount - 1);
            pNode = *FindLink(&ppBuckets[nIndex], nKey);
            if (pNode)
                nBucket = nIndex;
        }}
        return Iterator{X}(pNode, &ppBuckets[nBucket]{e});
''',f'''        if (!ppBuckets)
            return Iterator{X}(nullptr, ppBuckets + nBucketCount{e});
        const unsigned long long nIndex = Hash(nKey) & (nBucketCount - 1);
        Node{X}* pNode = *FindLink(&ppBuckets[nIndex], nKey);
        return Iterator{X}(pNode, ppBuckets + (pNode ? nIndex : nBucketCount){e});
'''][findform]
    MAIN=[f'''    Iterator{X} it = tMap.Find(nKey);
    if (!it.pNode)
    {{
        tMap.Emplace(nKey, Owned_1400F9010(new (Allocate(sizeof(Buffer{X}))) Buffer{X}()));
        it = tMap.Find(nKey);
    }}
    Buffer{X}* pBuffer = (Buffer{X}*)it.pNode->tValue.p;
''',f'''    Node{X}* pNode = tMap.Find(nKey).pNode;
    if (!pNode)
    {{
        tMap.Emplace(nKey, Owned_1400F9010(new (Allocate(sizeof(Buffer{X}))) Buffer{X}()));
        pNode = tMap.Find(nKey).pNode;
    }}
    Buffer{X}* pBuffer = (Buffer{X}*)pNode->tValue.p;
'''][main]
    P=["void* pUnused, ","unsigned long long nUnused, ","Owned_1400F9010 tValue, "][par]
    body=MAIN
    if par==2: body=MAIN.replace("tMap.Emplace(nKey, Owned_1400F9010(new (Allocate(sizeof(Buffer%s))) Buffer%s()));"%(X,X),"tValue.p = new (Allocate(sizeof(Buffer%s))) Buffer%s(); tMap.Emplace(nKey, static_cast<Owned_1400F9010&&>(tValue));"%(X,X))
    return f'''#include <new>
struct IAllocator
{{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
}};
struct DefaultAllocator
{{
    const void* pVtbl;
}};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {{
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }}
    return pAllocator;
}}
inline void* Allocate(unsigned long long nSize) {{ return GetAllocator()->Alloc(nSize, 0x10); }}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
// The bytes of one component.
struct Buffer{X}
{{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    Buffer{X}() : n00(0), n08(0), pData(nullptr), bDefault(true) {{}}
    ~Buffer{X}()
    {{
        // the allocator is declared opaque so the virtual call is not devirtualized
        if (pData)
            reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pData);
    }}
    void Set(const void* pSource, unsigned long long nSize)
    {{
        bDefault = false;
        sub_00000001406577E0((Buffer_1406577E0*)this, pSource, nSize);
    }}
}};
struct Object_1400F9010;
// Owns its object.
struct Owned_1400F9010
{{
    Object_1400F9010* p;

    explicit Owned_1400F9010(void* pObject) : p((Object_1400F9010*)pObject) {{}}
    ~Owned_1400F9010()
    {{
        Buffer{X}* pBuffer = (Buffer{X}*)p;
        if (pBuffer)
        {{
            pBuffer->~Buffer{X}();
            GetAllocator()->Free(pBuffer);
        }}
    }}
}};
struct Node{X}
{{
    Node{X}* pNext;                   // 0x00
    unsigned long long nKey;                // 0x08
    Owned_1400F9010 tValue;                 // 0x10
}};
struct Iterator{X}
{{
    Node{X}* pNode;                   // 0x00
    Node{X}** ppBucket;               // 0x08
{third}
    {ic}
}};
struct InsertResult_1400F9010
{{
    Node{X}* pNode;                   // 0x00
    Node{X}** ppBucket;               // 0x08
    Node{X}** ppEnd;                  // 0x10
    bool bInserted;                         // 0x18
}};
inline unsigned long long Hash(unsigned long long x)
{{
    x ^= x >> 33;
    x *= 0xFF51AFD7ED558CCDull;
    x ^= x >> 33;
    x *= 0xC4CEB9FE1A85EC53ull;
    x ^= x >> 33;
    return x;
}}
inline Node{X}** FindLink(Node{X}** ppLink, unsigned long long nKey)
{{
    Node{X}* pNode = *ppLink;
    while (pNode)
    {{
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }}
    return ppLink;
}}
struct IdObjectMap_1400F9010
{{
    unsigned long long nBucketCount;        // 0x00
    Node{X}** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_1400F9010 Emplace(const unsigned long long& key, Owned_1400F9010&& value);   // 0x00000001400F9010
    Iterator{X} Find(const unsigned long long& nKey)
    {{
{FIND}    }}
}};

// Sets the bytes of one component, whose type is known by the number below, and adds it when it is missing.
// 0x0000000{v}
void sub_0000000{v}(IdObjectMap_1400F9010& tMap, {P}const void* pSource)
{{
    const unsigned long long nKey = 0x{key:016X};
{body}    pBuffer->Set(pSource, {size});
}}
'''
if __name__=='__main__':
    v='14010CF60'; k,z=FAM[v]
    for i,p,f,m in itertools.product((0,1),(0,2),(0,1),(0,1)): w(v,f'a{i}{p}{f}{m}',src(v,k,z,i,p,f,m))
