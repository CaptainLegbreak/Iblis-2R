// iblis: std:c++17
#include <new>
struct Node_1405FD720;
struct BlzIntHashTable
{
    unsigned long long nBucketCount;
    Node_1405FD720** ppBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_1405BBDA0 declaration is same prefix viewed by grow helper.
bool sub_0000000140097CE0(BlzIntHashTable*);   // 0x140097CE0
// iblis: differs Same table prefix as canonical Hash_1405BBDA0 view; actual rehash template uses BlzIntHashTable.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
struct VTable
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

// The layers that one player class hides and shows.
struct Layers_1405FD570
{
    unsigned int nHide;                     // 0x00
    unsigned int nShow;                     // 0x04
};

struct Node_1405FD720
{
    Node_1405FD720* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Layers_1405FD570 tValue;                    // 0x0C
};

inline unsigned long long Hash(const int& key)
{
    unsigned long long x = static_cast<long long>(key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1405FD720** FindLink(Node_1405FD720** link, int key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

inline Node_1405FD720* GetNode(BlzIntHashTable* map, const int* key)
{
    if (!map->ppBuckets)
        sub_0000000140097090_Rehash(map, map->nBucketCount);
    auto bucket = &map->ppBuckets[Hash(*key) & (map->nBucketCount - 1)];
    auto link = FindLink(bucket, *key);
    if (!*link)
    {
        auto allocator = sub_0000000140BB4BD0();
        auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
        auto node = static_cast<Node_1405FD720*>(allocate(allocator, sizeof(Node_1405FD720), 16));
        node->pNext = *bucket;
        node->nKey = *key;
        new (&node->tValue) Layers_1405FD570();
        *bucket = node;
        ++map->nSize;
        sub_0000000140097CE0(map);
        return node;
    }
    return *link;
}

struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + *reinterpret_cast<const unsigned int*>(this); }

    __forceinline int GetInt() const { return nInt; }
    __forceinline bool IsString() const { return (nFlags >> 10) & 1; }
    __forceinline const char* GetString() const
    {
        return (nFlags & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull);
    }
    __forceinline bool IsUint() const { return (nFlags >> 6) & 1; }
    __forceinline bool IsInt() const { return (nFlags >> 5) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
// iblis: differs the member function with the address of its result written out
struct It
{
    JsonMember* p;

    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    JsonMember* operator->() const { return p; }
};
static __forceinline It Find(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName)));
}
static __forceinline It FindAt(JsonObject* pObject, const char* szName, It& tOut) { return It(*reinterpret_cast<It*>(FindMember(pObject, &tOut.p, szName))); }
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
#include <string.h>
struct Allocator_1405FD720
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int sub_0000000140BC4DE0(const String_140035890* pName);   // 0x0000000140BC4DE0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890(const char* szText) { sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0); }
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* const pOld = pData;
            reinterpret_cast<Allocator_1405FD720*>(sub_0000000140BB4BD0())->Free(pOld);
        }
    }
};
static __forceinline void ReadUint(JsonObject* pObject, const char* szName, unsigned int& nValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)) && t->value.IsUint())
        nValue = t->value.nInt;
}
struct Ref
{
    Layers_1405FD570* p;                    // 0x00
};
void sub_00000001405FD570(Ref pLayers, JsonObject** ppObject);   // 0x00000001405FD570
struct LayerChanges_1405FD720
{
    Layers_1405FD570 tDefault;              // 0x00
    BlzIntHashTable tByClass;               // 0x08
};
static __forceinline int ClassOf(const char* szName) { String_140035890 sName(szName); return sub_0000000140BC4DE0(&sName); }

static __forceinline JsonMember* Begin(JsonObject* p) { return reinterpret_cast<JsonMember*>(p->nMembers & 0xFFFFFFFFFFFFull); }
static __forceinline JsonMember* End(JsonObject* p) { JsonMember* const pBegin = Begin(p); return pBegin + p->nSize; }

// Reads the layers that change by default and those that change for one player class.
// 0x00000001405FD720
void sub_00000001405FD720(LayerChanges_1405FD720* pThis, JsonObject** ppObject)
{
    // non-original: one slot for what the look-ups return, the object handed on and the layers read, as the original has it
    Layers_1405FD570 tLayers;
    It& tOut = reinterpret_cast<It&>(tLayers);
    It t = FindAt(*ppObject, "defaultLayerChange", tOut);
    if (!(t == MemberEnd(*ppObject)))
    {
        tOut.p = reinterpret_cast<JsonMember*>(&t->value);
        Ref tRef = { &pThis->tDefault };
        sub_00000001405FD570(tRef, reinterpret_cast<JsonObject**>(&tOut.p));
    }
    It tClasses = FindAt(*ppObject, "playerClassOverrides", tOut);
    if (!(tClasses == MemberEnd(*ppObject)))
    {
        JsonObject* const pClasses = reinterpret_cast<JsonObject*>(&tClasses->value);
        for (It p(reinterpret_cast<JsonMember*>(pClasses->nMembers & 0xFFFFFFFFFFFFull)); p.p != MemberEnd(pClasses).p; ++p.p)
        {
            const int nClass = ClassOf(p.p->name.GetString());
            JsonObject* const pChange = reinterpret_cast<JsonObject*>(&p.p->value);
            tLayers = Layers_1405FD570();
            ReadUint(pChange, "layersToHide", tLayers.nHide);
            ReadUint(pChange, "layersToShow", tLayers.nShow);
            Layers_1405FD570& tValue = GetNode(&pThis->tByClass, &nClass)->tValue;
            tValue = tLayers;
        }
    }
}
