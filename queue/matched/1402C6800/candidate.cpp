// iblis: std:c++17
// reads one minion entry of a monster from its JSON object
#include <new>
#include <string.h>
struct IMemory_1402C6800
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1402C6800
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1402C6800* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1402C6800* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1402C6800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aRoom[16];                         // 0x18

    __forceinline ~String_1402C6800();
};
struct Values_1402C6800
{
    long long n00, n08, n10;
};
struct Modes_1402C6800
{
    Values_1402C6800 tExpansion;            // 0x00
    Values_1402C6800 tRotw;                 // 0x18
};
unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
struct Hash_1402C6800
{
    unsigned int nHash = 0x811C9DC5;

    Hash_1402C6800() {}
    __forceinline Hash_1402C6800(const char* p) : nHash(*p ? sub_00000001402C2400(p + 1, (static_cast<unsigned char>(*p) ^ 0x811C9DC5) * 0x1000193) : 0x811C9DC5) {}
};
struct Item_1402C6800
{
    int nLevel = 0;                         // 0x00
    int nWaypointLevel = 0;                 // 0x04
    float fWeight = 0.0f;                   // 0x08
    Hash_1402C6800 tZone;                   // 0x0C
    Modes_1402C6800 tModes;                 // 0x10
    __forceinline Item_1402C6800() { memset(&tModes.tExpansion, 0, 24); memset(&tModes.tRotw, 0, 24); }
};

struct Vector_1402C6800
{
    Item_1402C6800* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1402C6800* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1402C6800*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1402C6800**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1402C6800* p, Item_1402C6800* pEnd, Item_1402C6800* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nWanted ? nCapacity / 2 : nWanted - nCapacity);
            nCapacity = nNew;
            Item_1402C6800* const pNew = static_cast<Item_1402C6800*>(Allocate(nNew * sizeof(Item_1402C6800), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_1402C6800& Add();
};

__forceinline Item_1402C6800& Vector_1402C6800::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1402C6800* const pTo = pData + nSize;
    new (pTo) Item_1402C6800;
    ++nSize;
    return *pTo;
}

struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    double GetDouble() const;               // 0x00000001400DC530
    __forceinline int GetInt() const { return nInt; }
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
static __forceinline It MemberEnd(JsonObject* pObject) { return It(reinterpret_cast<JsonMember*>(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }
static __forceinline int ReadInt(JsonObject* pObject, const char* szName)
{
    It t = Find(pObject, szName);
    if (t == MemberEnd(pObject))
        return 0;
    return t->value.IsInt() ? t->value.nInt : 0;
}
static __forceinline float ReadFloat(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return static_cast<float>(t->value.GetDouble());
    return 0.0f;
}
static __forceinline JsonValue* FindValue(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    return t != MemberEnd(pObject) ? &t->value : nullptr;
}
__forceinline String_1402C6800::~String_1402C6800()
{
    if (!(nBits & 0x8000000000000000ull))
    {
        void* const pMemory = pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
String_1402C6800 sub_00000001402C2B80(JsonObject* pObject, const char* szName);   // 0x00000001402C2B80
void sub_00000001402C2F30(void* pUnused, const char* szFormat, ...);   // 0x00000001402C2F30
struct Owner_1402C6800
{
    void* p00;                              // 0x00
    Vector_1402C6800 tLevels;               // 0x08
};
struct Reader_1402C6800
{
    void* pLog;                             // 0x00
    const char** ppName;                    // 0x08
    Owner_1402C6800* pOwner;                // 0x10
    const Modes_1402C6800* pDefault;        // 0x18
    void* pLoader;                          // 0x20

    void Read(JsonObject* pObject);
};
void sub_00000001402C6730(void* pLoader, JsonObject* pObject, Modes_1402C6800* pModes);   // 0x00000001402C6730
// iblis: differs the same function, seen through the types this unit names

// 0x00000001402C6800
void Reader_1402C6800::Read(JsonObject* pObject)
{
    const int nLevel = ReadInt(pObject, "level_id");
    if (nLevel > 0)
    {
        Item_1402C6800& t = pOwner->tLevels.Add();
        t.nLevel = nLevel;
        t.nWaypointLevel = ReadInt(pObject, "waypoint_level_id");
        String_1402C6800 tZone = sub_00000001402C2B80(pObject, "zone_data_id");
        if (tZone.nSize != 0)
            t.tZone = Hash_1402C6800(tZone.pData);
        t.fWeight = ReadFloat(pObject, "zone_completion_weight");
        t.tModes = *pDefault;
        JsonValue* const pModes = FindValue(pObject, "difficulties");
        if (pModes)
            sub_00000001402C6730(pLoader, reinterpret_cast<JsonObject*>(pModes), &t.tModes);
    }
    else
        sub_00000001402C2F30(pLog, "Invalid level id found. Level id: %d. Zone id: %s Skipping.", nLevel, *ppName);
}
