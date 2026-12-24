// iblis: std:c++17
// takes a new list of owners and loads one record for every entry of a source table
#include <atomic>
#include <new>
struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };

extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IMemory_1409386A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1409386A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1409386A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1409386A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Buffer_140939090
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit is a flag
};
void** sub_0000000140939090(Buffer_140939090* pBuffer, unsigned long long nCount);   // 0x0000000140939090
struct Ref_14093FC50 { long nRefs; };
struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050
struct Array_1407D2E40
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1407D2E40();   // 0x00000001407D2E40
};
struct Object_14093FC50 : Buffer_140939090
{
    void* aInline[15];                      // 0x18

    __forceinline Object_14093FC50(const Object_14093FC50& tOther)
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        void** pFirst = tOther.pData;
        void** const pLast = pFirst + tOther.nSize;
        const unsigned long long n = pLast - pFirst;
        if (n)
        {
            void** pOut = sub_0000000140939090(this, n);
            for (; pFirst != pLast; ++pFirst, ++pOut)
            {
                void* const p = *pFirst;
                *pOut = p;
                if (p)
                    _InterlockedExchangeAdd(&static_cast<Ref_14093FC50*>(p)->nRefs, 1);
            }
            nSize = n;
        }
    }
    __forceinline ~Object_14093FC50() { reinterpret_cast<Array_1407D2E40*>(this)->~Array_1407D2E40(); }
    __forceinline Object_14093FC50& operator=(Object_14093FC50&& tOther)
    {
        if (this != &tOther)
        {
            reinterpret_cast<Array_1407D2E40*>(this)->~Array_1407D2E40();
            sub_0000000140510050(reinterpret_cast<Array_140510050*>(this), reinterpret_cast<Array_140510050*>(&tOther));
        }
        return *this;
    }
};

template<int nBytes> struct Room_1409386A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aRoom[nBytes];                     // 0x18

    __forceinline Room_1409386A0()
    {
        nSize = 0;
        pData = aRoom;
        nCapacity = 0x8000000000000004ull;
    }
};
struct Member_140932400;
void sub_0000000140932400(Member_140932400* pMember);   // 0x0000000140932400
struct Record_1409386A0
{
    unsigned long long n00;                 // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    Room_1409386A0<0xC0> t20;                       // 0x20
    Room_1409386A0<0x40> tF8;                       // 0xF8
    Room_1409386A0<0x40> t150;                      // 0x150
    Room_1409386A0<0x40> t1A8;                      // 0x1A8
    void* p200 = nullptr;                   // 0x200
    unsigned long long n208 = 0;            // 0x208
    unsigned long long n210 = 0;            // 0x210
    bool b218;                              // 0x218
    char a219[7];                           // 0x219
    unsigned int nFlags = 0;                // 0x220

    __forceinline Record_1409386A0() {}
    Record_1409386A0(Record_1409386A0&& t);   // 0x0000000140939330
    __forceinline ~Record_1409386A0() { sub_0000000140932400(reinterpret_cast<Member_140932400*>(this)); }
};
struct Item_1409386A0
{
    unsigned long long nMask;               // 0x00
    Record_1409386A0 tRecord;                       // 0x08

    __forceinline Item_1409386A0(unsigned long long n, Record_1409386A0&& t) : nMask(n), tRecord(static_cast<Record_1409386A0&&>(t)) {}
    __forceinline Item_1409386A0(Item_1409386A0&& t) : nMask(t.nMask), tRecord(static_cast<Record_1409386A0&&>(t.tRecord)) {}
};
struct Vector_1409386A0
{
    Item_1409386A0* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1409386A0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1409386A0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1409386A0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1409386A0* p, Item_1409386A0* pEnd, Item_1409386A0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1409386A0(static_cast<Item_1409386A0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1409386A0* p, Item_1409386A0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1409386A0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const RoomWord tRoom = reinterpret_cast<const RoomWord*>(this)[2];
            const unsigned long long nNew = tRoom.nCapacity + (tRoom.nCapacity + tRoom.nCapacity / 2 >= nWanted ? tRoom.nCapacity / 2 : nWanted - tRoom.nCapacity);
            nCapacity = nNew;
            Item_1409386A0* const pNew = static_cast<Item_1409386A0*>(Allocate(nNew * sizeof(Item_1409386A0), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(const unsigned long long& n, Record_1409386A0&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Item_1409386A0(n, static_cast<Record_1409386A0&&>(t));
        ++nSize;
    }
};
struct Entry_1409386A0
{
    unsigned long long nMask;               // 0x000
    char a08[0x128];                        // 0x008
};
struct Options
{
    const Entry_1409386A0* pEntries;                // 0x00
    unsigned long long nEntries;            // 0x08
    char a10[0x10];                         // 0x10
    int nVersion;                           // 0x20
};
bool sub_0000000140937C90(Record_1409386A0* pRecord, const char* szName, const char* pSource);   // 0x0000000140937C90
static __forceinline bool HasBit(unsigned int nBits, int n) { return static_cast<unsigned char>(nBits >> n) & 1; }
struct Owner_1409386A0
{
    Vector_1409386A0 tItems;                        // 0x0000
    char a18[0x1A58 - 0x18];                // 0x0018
    Object_14093FC50 tOwners;               // 0x1A58
    unsigned long long nMask;               // 0x1AE8
    int nVersion;                           // 0x1AF0
    char a1AF4[0x14];                       // 0x1AF4
    std::atomic<bool> bReady;               // 0x1B08
};

// 0x00000001409386A0
void sub_00000001409386A0(void* pThis_, const char* szName, Object_14093FC50* pOwners, Options* pOptions)
{
    Owner_1409386A0* const pThis = static_cast<Owner_1409386A0*>(pThis_);
    pThis->tOwners = Object_14093FC50(*pOwners);
    pThis->nVersion = pOptions->nVersion;
    for (const Entry_1409386A0 *p = pOptions->pEntries, *pEnd = p + pOptions->nEntries; p != pEnd; ++p)
    {
        Record_1409386A0 tRecord;
        if (sub_0000000140937C90(&tRecord, szName, p->a08))
        {
            if (!HasBit(tRecord.nFlags, 8))
                pThis->nMask |= p->nMask;
            pThis->tItems.Add(p->nMask, static_cast<Record_1409386A0&&>(tRecord));
        }
    }
    pThis->bReady = true;
}
