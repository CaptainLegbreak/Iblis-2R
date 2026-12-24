// iblis: std:c++17
#include "D2Assert.h"
#include <new>

struct Lock_140C44300;
struct Guard_140C44300
{
    Lock_140C44300* reader;                 // 0x00
    bool ownsReader;                        // 0x08
    char gap09[7];
    Lock_140C44300* writer;                 // 0x10
    bool ownsWriter;                        // 0x18
    char gap19[7];
    unsigned kind;                          // 0x20
    unsigned mode;                          // 0x24
    bool dirty;                             // 0x28
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140851680;
void** sub_0000000140851680(Array_140851680* pArray, void** pFirst, void** pLast);   // 0x0000000140851680

template <class T> struct Field_140C4A610
{
    T tValue;
    bool bHasValue;

    Field_140C4A610() : bHasValue(false) {}
    Field_140C4A610(const Field_140C4A610& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    Field_140C4A610& operator=(const T& v)
    {
        Field_140C4A610 tOther;
        tOther.tValue = v;
        tOther.bHasValue = true;
        tValue = tOther.tValue;
        bHasValue = true;
        return *this;
    }
    void reset() { bHasValue = false; }
    ~Field_140C4A610() { bHasValue = false; }
};

struct StringView_14008DAA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140C4A610;
struct String_140035890;
String_140035890* sub_000000014008DAA0(String_140035890* pString, const StringView_14008DAA0* pSource);   // 0x000000014008DAA0
// iblis: differs record type spelled by this unit

struct String_140C4A610
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x100];                    // 0x18

    String_140C4A610()
    {
        nSize = 0;
        pData = szLocal;
        nCapacity = 0xFF;
        bNotOwned = 1;
        szLocal[0] = '\0';
    }
    String_140C4A610(String_140C4A610&& o);   // 0x000000014008D9D0
    String_140C4A610(const String_140C4A610& o) { sub_000000014008DAA0((String_140035890*)this, (const StringView_14008DAA0*)&o); }
    ~String_140C4A610()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Value_140C4A610
{
    unsigned long long nEntry;              // 0x000
    String_140C4A610 tName;                 // 0x008
    Field_140C4A610<unsigned long long> tTime;   // 0x120

    Value_140C4A610() {}
    Value_140C4A610(const Value_140C4A610& o) : nEntry(o.nEntry), tName(o.tName), tTime(o.tTime) {}
    Value_140C4A610(Value_140C4A610&& o) : nEntry(o.nEntry), tName(static_cast<String_140C4A610&&>(o.tName)), tTime(o.tTime) {}
};

struct Obj_140C0B260
{
    void Release();   // 0x0000000140C0B260
};
struct Slot_140C4A610
{
    alignas(8) char aStorage[sizeof(Value_140C4A610)];   // 0x000
    bool bHasValue;                         // 0x130

    Value_140C4A610& Get() { return *reinterpret_cast<Value_140C4A610*>(aStorage); }

    Slot_140C4A610() : bHasValue(false) {}
    Slot_140C4A610(Slot_140C4A610&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Value_140C4A610(static_cast<Value_140C4A610&&>(o.Get()));
    }
    Slot_140C4A610(const Value_140C4A610& v) : bHasValue(true) { new (aStorage) Value_140C4A610(v); }
    ~Slot_140C4A610() { reinterpret_cast<Obj_140C0B260*>(this)->Release(); }
    void Swap(Slot_140C4A610& tOther);   // 0x0000000140C51880
    // iblis: differs record type spelled by this unit
    Slot_140C4A610& operator=(Slot_140C4A610&& o)
    {
        Slot_140C4A610(static_cast<Slot_140C4A610&&>(o)).Swap(*this);
        return *this;
    }
    Slot_140C4A610& operator=(const Value_140C4A610& v)
    {
        Slot_140C4A610(v).Swap(*this);
        return *this;
    }
};

struct Ids_140C4A610
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Cache_140C4A610
{
    Slot_140C4A610* pSlots;                 // 0x00000
    char unk0x00008[0x4C2D8 - 0x8];
    Ids_140C4A610 tIds;                     // 0x4C2D8

    __forceinline void Remove(unsigned long long nId)
    {
        if (nId >= 1000)
            return;
        void** pEnd = tIds.pData + tIds.nCount;
        void** pRead = tIds.pData;
        for (; pRead != pEnd; ++pRead)
        {
            if (*pRead == (void*)nId)
                break;
        }
        void** pWrite = pRead;
        if (pRead != pEnd)
        {
            for (; pRead != pEnd; ++pRead)
            {
                if (*pRead != (void*)nId)
                    *pWrite++ = *pRead;
            }
        }
        sub_0000000140851680((Array_140851680*)&tIds, pWrite, pEnd);
    }
};
void sub_0000000140C506E0(Cache_140C4A610* pThis, unsigned long long nId, bool bAdd);   // 0x0000000140C506E0
// iblis: differs record type spelled by this unit

struct Entry_140C4A610
{
    char unk0x00[0x10];
    unsigned int nPresenceCount;            // 0x10
    char unk0x14[0x60 - 0x14];
    Field_140C4A610<unsigned long long> tPresence;   // 0x60
    char unk0x70[0x90 - 0x70];
    bool bActive;                           // 0x90
    char unk0x91[0x98 - 0x91];
};

struct Store_140C4A610
{
    char unk0x000[0x1E188];
    Entry_140C4A610* pEntries;              // 0x01E188
    char unk0x1E190[0x75878 - 0x1E190];
    Cache_140C4A610 tPresences;             // 0x075878

    bool sub_0000000140C4A610(unsigned long long nEntry, unsigned long long& nPresence, Guard_140C44300* pGuard);
};

// Gives an active entry a rich presence slot: takes the least recently used one, unlinks the entry that held it, and
// stores an empty presence for the new entry there.
// 0x0000000140C4A610
bool Store_140C4A610::sub_0000000140C4A610(unsigned long long nEntry, unsigned long long& nPresence, Guard_140C44300* pGuard)
{
    bool bResult = false;
    if (pEntries[nEntry].bActive)
    {
        alignas(16) Slot_140C4A610 tEvicted;
        D2_ASSERT(pGuard->mode == 1);
        Cache_140C4A610* pCache = &tPresences;
        if (pCache->tIds.nCount)
        {
            const unsigned long long nFront = (unsigned long long)pCache->tIds.pData[0];
            nPresence = nFront;
            pCache->Remove(nFront);
            tEvicted = static_cast<Slot_140C4A610&&>(pCache->pSlots[nPresence]);
            if (tEvicted.bHasValue && pEntries[tEvicted.Get().nEntry].bActive)
                pEntries[tEvicted.Get().nEntry].tPresence.reset();
            bResult = true;
            pEntries[nEntry].tPresence = nPresence;
            Value_140C4A610 tValue;
            tValue.nEntry = nEntry;
            pCache->pSlots[nPresence] = tValue;
            sub_0000000140C506E0(pCache, nPresence, pEntries[nEntry].nPresenceCount > 0);
        }
    }
    return bResult;
}
