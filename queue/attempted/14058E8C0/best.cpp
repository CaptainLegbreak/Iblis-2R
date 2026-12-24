// iblis: std:c++17
#include <new>
struct Node_14058E8C0;
struct BlzIntHashTable
{
    unsigned long long nBucketCount;
    Node_14058E8C0** ppBuckets;
    unsigned long long nSize;
    float fMaxLoadFactor;
};
void sub_0000000140086A40_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140086A40
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_14054D2D0 declaration is same prefix viewed by grow helper.
bool sub_0000000140087690(BlzIntHashTable*);   // 0x140087690
// iblis: differs Same table prefix as canonical Hash_14054D2D0 view; actual rehash template uses BlzIntHashTable.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x140B3AC60
struct VTable
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

// The layers that one player class hides and shows.
struct Layers_14058E730
{
    unsigned int nHide;                     // 0x00
    unsigned int nShow;                     // 0x04
};

struct Node_14058E8C0
{
    Node_14058E8C0* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Layers_14058E730 tValue;                    // 0x0C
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

inline Node_14058E8C0** FindLink(Node_14058E8C0** link, int key)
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

inline Node_14058E8C0* GetNode(BlzIntHashTable* map, const int* key)
{
    if (!map->ppBuckets)
        sub_0000000140086A40_Rehash(map, map->nBucketCount);
    auto bucket = &map->ppBuckets[Hash(*key) & (map->nBucketCount - 1)];
    auto link = FindLink(bucket, *key);
    if (!*link)
    {
        auto allocator = sub_0000000140B3AC60();
        auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
        auto node = static_cast<Node_14058E8C0*>(allocate(allocator, sizeof(Node_14058E8C0), 16));
        node->pNext = *bucket;
        node->nKey = *key;
        new (&node->tValue) Layers_14058E730();
        *bucket = node;
        ++map->nSize;
        sub_0000000140087690(map);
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
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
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
struct Allocator_14058E8C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int sub_0000000140B4AAA0(const String_1400357E0* pName);   // 0x0000000140B4AAA0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* szText) { sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0); }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* const pOld = pData;
            reinterpret_cast<Allocator_14058E8C0*>(sub_0000000140B3AC60())->Free(pOld);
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
    Layers_14058E730* p;                    // 0x00
};
void sub_000000014058E730(Ref pLayers, JsonObject** ppObject);   // 0x000000014058E730
struct LayerChanges_14058E8C0
{
    Layers_14058E730 tDefault;              // 0x00
    BlzIntHashTable tByClass;               // 0x08
};
static __forceinline int ClassOf(const char* szName) { String_1400357E0 sName(szName); return sub_0000000140B4AAA0(&sName); }

static __forceinline JsonMember* Begin(JsonObject* p) { return reinterpret_cast<JsonMember*>(p->nMembers & 0xFFFFFFFFFFFFull); }
static __forceinline JsonMember* End(JsonObject* p) { JsonMember* const pBegin = Begin(p); return pBegin + p->nSize; }

// Reads the layers that change by default and those that change for one player class.
// 0x000000014058E8C0
void sub_000000014058E8C0(LayerChanges_14058E8C0* pThis, JsonObject** ppObject)
{
    // non-original: one slot for what the look-ups return, the object handed on and the layers read, as the original has it
    Layers_14058E730 tLayers;
    It& tOut = reinterpret_cast<It&>(tLayers);
    It t = FindAt(*ppObject, "defaultLayerChange", tOut);
    if (!(t == MemberEnd(*ppObject)))
    {
        tOut.p = reinterpret_cast<JsonMember*>(&t->value);
        Ref tRef = { &pThis->tDefault };
        sub_000000014058E730(tRef, reinterpret_cast<JsonObject**>(&tOut.p));
    }
    It tClasses = FindAt(*ppObject, "playerClassOverrides", tOut);
    if (!(tClasses == MemberEnd(*ppObject)))
    {
        JsonObject* const pClasses = reinterpret_cast<JsonObject*>(&tClasses->value);
        for (It p(reinterpret_cast<JsonMember*>(pClasses->nMembers & 0xFFFFFFFFFFFFull)); p.p != MemberEnd(pClasses).p; ++p.p)
        {
            const int nClass = ClassOf(p.p->name.GetString());
            JsonObject* const pChange = reinterpret_cast<JsonObject*>(&p.p->value);
            tLayers = Layers_14058E730();
            ReadUint(pChange, "layersToHide", tLayers.nHide);
            ReadUint(pChange, "layersToShow", tLayers.nShow);
            Layers_14058E730& tValue = GetNode(&pThis->tByClass, &nClass)->tValue;
            tValue = tLayers;
        }
    }
}
