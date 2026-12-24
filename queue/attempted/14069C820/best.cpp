// iblis: std:c++17
#include <new>
// RapidJSON (MIT): GenericValue::GetDouble
namespace
{
struct JsonValue
{
    enum
    {
        kIntFlag    = 0x0020,
        kUintFlag   = 0x0040,
        kInt64Flag  = 0x0080,
        kDoubleFlag = 0x0200,
    };

    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                        // +0x00
    char pad08[6];
    unsigned short flags;       // +0x0E

    __declspec(noinline) double GetDouble() const;
};

// Its body, so that the registers it leaves alone are known.
// 0x00000001400C4D20
__declspec(noinline) double JsonValue::GetDouble() const
{
    if ((flags & kDoubleFlag) != 0) return n.d;
    if ((flags & kIntFlag) != 0)    return n.i;
    if ((flags & kUintFlag) != 0)   return n.u;
    if ((flags & kInt64Flag) != 0)  return static_cast<double>(n.i64);
    return static_cast<double>(n.u64);
}
}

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

struct String_14025D300
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom;               // 0x10
    char aText[0xA0];                       // 0x18

    String_14025D300() : pText(aText), nRoom(0x800000000000009Aull) {}
};
// One way the object can look, with its share of the draw.
struct Item_14069E080
{
    String_14025D300 sName;                 // 0x00
    float fWeight;                          // 0xB8
    unsigned int nVisibleLayers;            // 0xBC
    unsigned int nLightMask;                // 0xC0
    unsigned int nShadowMask;               // 0xC4
    bool bYUpBlend;                         // 0xC8
    unsigned char nBlendMode = 1;           // 0xC9
    unsigned char nCA = 0xFF;               // 0xCA
    unsigned char nCB = 0xFF;               // 0xCB
    bool bGhostShadows;                     // 0xCC
};
struct Vector_14069E080
{
    Item_14069E080* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nWanted);   // 0x000000014069E080
    __forceinline Item_14069E080& Add()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_14069E080* const pItem = new (pData + nSize) Item_14069E080();
        ++nSize;
        return *pItem;
    }
};
struct Variations_14069C820
{
    Vector_14069E080 tItems;                // 0x00
    float fTotalWeight;                     // 0x18
};
struct Registry_140689470;
struct Delegate_14069C820
{
    void (*pFunction)(void* pInstance, Registry_140689470& tRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                        // 0x08
};
struct Pool_140689470
{
    void* pVtbl;                            // 0x00
    unsigned int** ppSparse;                // 0x08
    char pad10[0x28];
    Variations_14069C820* pDense;           // 0x38
    char pad40[0x10];
    Delegate_14069C820* pFirst;             // 0x50
    Delegate_14069C820* pLast;              // 0x58
};
struct Registry_140689470
{
    Pool_140689470& Assure();   // 0x0000000140689470
};
void sub_000000014069E780(Pool_140689470* pPool, unsigned int nEntity);   // 0x000000014069E780
static __forceinline Variations_14069C820& Emplace(Registry_140689470& tRegistry, unsigned int nEntity)
{
    Pool_140689470& tPool = tRegistry.Assure();
    sub_000000014069E780(&tPool, nEntity);
    for (Delegate_14069C820 *p = tPool.pFirst, *pEnd = tPool.pLast; p != pEnd; ++p)
        p->pFunction(p->pInstance, tRegistry, nEntity);
    return tPool.pDense[tPool.ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
bool sub_0000000140594470(JsonObject* pObject, const char* szName, String_14025D300* pText, int nMode);   // 0x0000000140594470
static __forceinline float ReadFloat(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        return (float)t->value.GetDouble();
    return 0.0f;
}
static __forceinline bool IsUint(const JsonValue& t) { return (t.flags >> 6) & 1; }
static __forceinline void ReadUint(JsonObject* pObject, const char* szName, unsigned int& nValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)) && IsUint(t->value))
        nValue = t->value.n.u;
}
static __forceinline void ReadByte(JsonObject* pObject, const char* szName, unsigned char& nValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)) && IsUint(t->value))
        nValue = (unsigned char)t->value.n.u;
}
static __forceinline void ReadFlag(JsonObject* pObject, const char* szName, bool& bValue)
{
    It t = Find(pObject, szName);
    if (!(t == MemberEnd(pObject)))
        bValue = t->value.flags == 10;
}

// Adds the component and reads the ways the object can look, with the sum of their weights.
// 0x000000014069C820
void sub_000000014069C820(Registry_140689470& tRegistry, unsigned int nEntity, void* pType, JsonObject* const& pObject)
{
    Variations_14069C820& tVariations = Emplace(tRegistry, nEntity);
    It t = Find(pObject, "variations");
    JsonObject* const pHere = pObject;
    if (!(t == MemberEnd(pHere)))
    {
        JsonObject* const pList = reinterpret_cast<JsonObject*>(&t->value);
        tVariations.tItems.Reserve(pList->nSize);
        for (JsonValue *p = reinterpret_cast<JsonValue*>(pList->nMembers & 0xFFFFFFFFFFFFull), *pEnd = p + pList->nSize; p != pEnd; ++p)
        {
            JsonObject* const pEntry = reinterpret_cast<JsonObject*>(p);
            Item_14069E080& tItem = tVariations.tItems.Add();
            tItem.fWeight = ReadFloat(pEntry, "weight");
            sub_0000000140594470(pEntry, "filename", &tItem.sName, 0);
            ReadUint(pEntry, "visibleLayers", tItem.nVisibleLayers);
            ReadUint(pEntry, "lightMask", tItem.nLightMask);
            ReadUint(pEntry, "shadowMask", tItem.nShadowMask);
            ReadFlag(pEntry, "terrainBlendEnableYUpBlend", tItem.bYUpBlend);
            ReadByte(pEntry, "terrainBlendMode", tItem.nBlendMode);
            ReadFlag(pEntry, "ghostShadows", tItem.bGhostShadows);
        }
    }
    float fTotal = 0.0f;
    for (Item_14069E080 *p = tVariations.tItems.pData, *pEnd = p + tVariations.tItems.nSize; p != pEnd; ++p)
        fTotal += p->fWeight;
    tVariations.fTotalWeight = fTotal;
}
