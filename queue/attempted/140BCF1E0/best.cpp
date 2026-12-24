// iblis: std:c++17
#include "D2Assert.h"
#include <new>

struct Lock_140BC8ED0;
struct Guard_140BC8ED0
{
    Lock_140BC8ED0* reader;                 // 0x00
    bool ownsReader;                        // 0x08
    char gap09[7];
    Lock_140BC8ED0* writer;                 // 0x10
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1407E04D0;
void** sub_00000001407E04D0(Array_1407E04D0* pArray, void** pFirst, void** pLast);   // 0x00000001407E04D0

template <class T> struct Field_140BCF1E0
{
    T tValue;
    bool bHasValue;

    Field_140BCF1E0() : bHasValue(false) {}
    Field_140BCF1E0(const Field_140BCF1E0& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    Field_140BCF1E0& operator=(const T& v)
    {
        Field_140BCF1E0 tOther;
        tOther.tValue = v;
        tOther.bHasValue = true;
        tValue = tOther.tValue;
        bHasValue = true;
        return *this;
    }
    void reset() { bHasValue = false; }
    ~Field_140BCF1E0() { bHasValue = false; }
};

struct StringView_14007E3B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140BCF1E0;
struct String_1400357E0;
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource);   // 0x000000014007E3B0
// iblis: differs record type spelled by this unit

struct String_140BCF1E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x100];                    // 0x18

    String_140BCF1E0()
    {
        nSize = 0;
        pData = szLocal;
        nCapacity = 0xFF;
        bNotOwned = 1;
        szLocal[0] = '\0';
    }
    String_140BCF1E0(String_140BCF1E0&& o);   // 0x000000014007E2E0
    String_140BCF1E0(const String_140BCF1E0& o) { sub_000000014007E3B0((String_1400357E0*)this, (const StringView_14007E3B0*)&o); }
    ~String_140BCF1E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Value_140BCF1E0
{
    unsigned long long nEntry;              // 0x000
    String_140BCF1E0 tName;                 // 0x008
    Field_140BCF1E0<unsigned long long> tTime;   // 0x120

    Value_140BCF1E0() {}
    Value_140BCF1E0(const Value_140BCF1E0& o) : nEntry(o.nEntry), tName(o.tName), tTime(o.tTime) {}
    Value_140BCF1E0(Value_140BCF1E0&& o) : nEntry(o.nEntry), tName(static_cast<String_140BCF1E0&&>(o.tName)), tTime(o.tTime) {}
};

struct Obj_140B90590
{
    void Release();   // 0x0000000140B90590
};
struct Slot_140BCF1E0
{
    alignas(8) char aStorage[sizeof(Value_140BCF1E0)];   // 0x000
    bool bHasValue;                         // 0x130

    Value_140BCF1E0& Get() { return *reinterpret_cast<Value_140BCF1E0*>(aStorage); }

    Slot_140BCF1E0() : bHasValue(false) {}
    Slot_140BCF1E0(Slot_140BCF1E0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Value_140BCF1E0(static_cast<Value_140BCF1E0&&>(o.Get()));
    }
    Slot_140BCF1E0(const Value_140BCF1E0& v) : bHasValue(true) { new (aStorage) Value_140BCF1E0(v); }
    ~Slot_140BCF1E0() { reinterpret_cast<Obj_140B90590*>(this)->Release(); }
    void Swap(Slot_140BCF1E0& tOther);   // 0x0000000140BD6440
    // iblis: differs record type spelled by this unit
    Slot_140BCF1E0& operator=(Slot_140BCF1E0&& o)
    {
        Slot_140BCF1E0(static_cast<Slot_140BCF1E0&&>(o)).Swap(*this);
        return *this;
    }
    Slot_140BCF1E0& operator=(const Value_140BCF1E0& v)
    {
        Slot_140BCF1E0(v).Swap(*this);
        return *this;
    }
};

struct Ids_140BCF1E0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Cache_140BCF1E0
{
    Slot_140BCF1E0* pSlots;                 // 0x00000
    char unk0x00008[0x4C2D8 - 0x8];
    Ids_140BCF1E0 tIds;                     // 0x4C2D8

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
        sub_00000001407E04D0((Array_1407E04D0*)&tIds, pWrite, pEnd);
    }
};
void sub_0000000140BD52A0(Cache_140BCF1E0* pThis, unsigned long long nId, bool bAdd);   // 0x0000000140BD52A0
// iblis: differs record type spelled by this unit

struct Entry_140BCF1E0
{
    char unk0x00[0x10];
    unsigned int nPresenceCount;            // 0x10
    char unk0x14[0x60 - 0x14];
    Field_140BCF1E0<unsigned long long> tPresence;   // 0x60
    char unk0x70[0x90 - 0x70];
    bool bActive;                           // 0x90
    char unk0x91[0x98 - 0x91];
};

struct Store_140BCF1E0
{
    char unk0x000[0x1E188];
    Entry_140BCF1E0* pEntries;              // 0x01E188
    char unk0x1E190[0x75878 - 0x1E190];
    Cache_140BCF1E0 tPresences;             // 0x075878

    bool sub_0000000140BCF1E0(unsigned long long nEntry, unsigned long long& nPresence, Guard_140BC8ED0* pGuard);
};

// Gives an active entry a rich presence slot: takes the least recently used one, unlinks the entry that held it, and
// stores an empty presence for the new entry there.
// 0x0000000140BCF1E0
bool Store_140BCF1E0::sub_0000000140BCF1E0(unsigned long long nEntry, unsigned long long& nPresence, Guard_140BC8ED0* pGuard)
{
    bool bResult = false;
    if (pEntries[nEntry].bActive)
    {
        alignas(16) Slot_140BCF1E0 tEvicted;
        D2_ASSERT(pGuard->mode == 1);
        Cache_140BCF1E0* pCache = &tPresences;
        if (pCache->tIds.nCount)
        {
            const unsigned long long nFront = (unsigned long long)pCache->tIds.pData[0];
            nPresence = nFront;
            pCache->Remove(nFront);
            tEvicted = static_cast<Slot_140BCF1E0&&>(pCache->pSlots[nPresence]);
            if (tEvicted.bHasValue && pEntries[tEvicted.Get().nEntry].bActive)
                pEntries[tEvicted.Get().nEntry].tPresence.reset();
            bResult = true;
            pEntries[nEntry].tPresence = nPresence;
            Value_140BCF1E0 tValue;
            tValue.nEntry = nEntry;
            pCache->pSlots[nPresence] = tValue;
            sub_0000000140BD52A0(pCache, nPresence, pEntries[nEntry].nPresenceCount > 0);
        }
    }
    return bResult;
}
