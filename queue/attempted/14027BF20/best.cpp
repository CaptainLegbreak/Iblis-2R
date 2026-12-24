// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct JsonMember;

// A JSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { int nInt; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    bool IsInt() const { return (nFlags >> 5) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                       // 0x10
};
struct JsonObject
{
    unsigned int nSize;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420

struct It
{
    JsonMember* p;
    It() {}
    It(JsonMember* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(It o) const { return p != o.p; }
    bool operator==(const It& o) const { return p == o.p; }
    JsonMember* operator->() const { return p; }
};

__forceinline It FindMember(JsonObject* pObject, const char* szName)
{
    It tOut;
    return It(*(It*)FindMember(pObject, &tOut.p, szName));
}
__forceinline It MemberEnd(JsonObject* pObject) { return It((JsonMember*)(pObject->nMembers & 0xFFFFFFFFFFFFull) + pObject->nSize); }

struct Entry_14027BF20
{
    int nAnnounceMinutes;                   // 0x00
    int nTier;                              // 0x04

    Entry_14027BF20() : nAnnounceMinutes(0), nTier(0) {}
};

struct Vector_14027BF20
{
    Entry_14027BF20* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_14027BF20* pNew = (Entry_14027BF20*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14027BF20), 0x10);
            Entry_14027BF20* pOut = pNew;
            Entry_14027BF20* pEnd = pData + nSize;
            for (Entry_14027BF20* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14027BF20(static_cast<Entry_14027BF20&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Entry_14027BF20& EmplaceBack()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_14027BF20* pTo = pData + nSize;
        new (pTo) Entry_14027BF20();
        ++nSize;
        return *pTo;
    }
};

struct Owner_14027BF20
{
    char ab000[0x208];                      // 0x000
    Vector_14027BF20 tEntries;                      // 0x208
};
struct Loader_14027BF20
{
    Owner_14027BF20* pOwner;                        // 0x00
};

// The integer called szName in a JSON object, or 0.
__forceinline int GetInt(JsonObject* pObject, const char* szName)
{
    It tMember = FindMember(pObject, szName);
    if (tMember == MemberEnd(pObject))
        return 0;
    return tMember->value.IsInt() ? tMember->value.nInt : 0;
}

// Adds an entry read from a JSON object.
// 0x000000014027BF20
void sub_000000014027BF20(Loader_14027BF20* pLoader, JsonObject* pObject)
{
    Entry_14027BF20& tEntry = pLoader->pOwner->tEntries.EmplaceBack();
    tEntry.nAnnounceMinutes = GetInt(pObject, "announce_time_minutes");
    tEntry.nTier = GetInt(pObject, "tier");
}
