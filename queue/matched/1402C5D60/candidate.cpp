// iblis: std:c++17
// reads one minion entry of a monster from its JSON object
#include <new>
struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };
struct IMemory_1402C5D60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1402C5D60
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1402C5D60* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1402C5D60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_1402C5D60
{
    int nType = -1;                         // 0x00
    bool bAlways = false;                   // 0x04
    int nMonster = -1;                      // 0x08
    int nChance = 0;                        // 0x0C
    int nMin = 0;                           // 0x10
    int nMax = 0;                           // 0x14
};

struct Vector_1402C5D60
{
    Item_1402C5D60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1402C5D60* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1402C5D60*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1402C5D60**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1402C5D60* p, Item_1402C5D60* pEnd, Item_1402C5D60* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const RoomWord tRoom = reinterpret_cast<const RoomWord*>(this)[2];
            const unsigned long long nNew = tRoom.nCapacity + (tRoom.nCapacity + tRoom.nCapacity / 2 >= nWanted ? tRoom.nCapacity / 2 : nWanted - tRoom.nCapacity);
            nCapacity = nNew;
            Item_1402C5D60* const pNew = static_cast<Item_1402C5D60*>(Allocate(nNew * sizeof(Item_1402C5D60), 16));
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
    __forceinline Item_1402C5D60& Add();
};

__forceinline Item_1402C5D60& Vector_1402C5D60::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1402C5D60* const pTo = pData + nSize;
    new (pTo) Item_1402C5D60();
    ++nSize;
    return *pTo;
}

struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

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
static __forceinline bool ReadBool(JsonObject* pObject, const char* szName)
{
    const It t = Find(pObject, szName);
    if (t != MemberEnd(pObject))
        return t->value.nFlags == 10;
    return false;
}
static __forceinline const int& Clamp(const int& n, const int& nLow, const int& nHigh) { return n < nLow ? nLow : nHigh < n ? nHigh : n; }
struct Owner_1402C5D60
{
    char a00[0x28];                         // 0x00
    Vector_1402C5D60 tMinions;                            // 0x28
};
struct Reader_1402C5D60
{
    Owner_1402C5D60* pOwner;                        // 0x00

    void Read(JsonObject* pObject);
};

// 0x00000001402C5D60
void Reader_1402C5D60::Read(JsonObject* pObject)
{
    Item_1402C5D60& t = pOwner->tMinions.Add();
    t.nType = Clamp(ReadInt(pObject, "minion_type"), 0, 2);
    t.nMonster = ReadInt(pObject, "monster");
    t.bAlways = ReadBool(pObject, "always_include");
    t.nChance = ReadInt(pObject, "chance");
    t.nMin = ReadInt(pObject, "min");
    t.nMax = ReadInt(pObject, "max");
}
