// iblis: std:c++17
// takes a new list of owners and loads one record for every entry of a source table
#include <atomic>
#include <new>
struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };

extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IMemory_1409AB2F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1409AB2F0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1409AB2F0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1409AB2F0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Buffer_1409ABCE0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit is a flag
};
void** sub_00000001409ABCE0(Buffer_1409ABCE0* pBuffer, unsigned long long nCount);   // 0x00000001409ABCE0
struct Ref_1409B28A0 { long nRefs; };
struct Array_14057EA60;
void sub_000000014057EA60(Array_14057EA60* pThis, Array_14057EA60* pOther);   // 0x000000014057EA60
struct Array_140843FB0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843FB0();   // 0x0000000140843FB0
};
struct Object_1409B28A0 : Buffer_1409ABCE0
{
    void* aInline[15];                      // 0x18

    __forceinline Object_1409B28A0(const Object_1409B28A0& tOther)
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        void** pFirst = tOther.pData;
        void** const pLast = pFirst + tOther.nSize;
        const unsigned long long n = pLast - pFirst;
        if (n)
        {
            void** pOut = sub_00000001409ABCE0(this, n);
            for (; pFirst != pLast; ++pFirst, ++pOut)
            {
                void* const p = *pFirst;
                *pOut = p;
                if (p)
                    _InterlockedExchangeAdd(&static_cast<Ref_1409B28A0*>(p)->nRefs, 1);
            }
            nSize = n;
        }
    }
    __forceinline ~Object_1409B28A0() { reinterpret_cast<Array_140843FB0*>(this)->~Array_140843FB0(); }
    __forceinline Object_1409B28A0& operator=(Object_1409B28A0&& tOther)
    {
        if (this != &tOther)
        {
            reinterpret_cast<Array_140843FB0*>(this)->~Array_140843FB0();
            sub_000000014057EA60(reinterpret_cast<Array_14057EA60*>(this), reinterpret_cast<Array_14057EA60*>(&tOther));
        }
        return *this;
    }
};

template<int nBytes> struct Room_1409AB2F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aRoom[nBytes];                     // 0x18

    __forceinline Room_1409AB2F0()
    {
        nSize = 0;
        pData = aRoom;
        nCapacity = 0x8000000000000004ull;
    }
};
struct Member_1409A5040;
void sub_00000001409A5040(Member_1409A5040* pMember);   // 0x00000001409A5040
struct Record_1409AB2F0
{
    unsigned long long n00;                 // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    Room_1409AB2F0<0xC0> t20;                       // 0x20
    Room_1409AB2F0<0x40> tF8;                       // 0xF8
    Room_1409AB2F0<0x40> t150;                      // 0x150
    Room_1409AB2F0<0x40> t1A8;                      // 0x1A8
    void* p200 = nullptr;                   // 0x200
    unsigned long long n208 = 0;            // 0x208
    unsigned long long n210 = 0;            // 0x210
    bool b218;                              // 0x218
    char a219[7];                           // 0x219
    unsigned int nFlags = 0;                // 0x220

    __forceinline Record_1409AB2F0() {}
    Record_1409AB2F0(Record_1409AB2F0&& t);   // 0x00000001409ABF80
    __forceinline ~Record_1409AB2F0() { sub_00000001409A5040(reinterpret_cast<Member_1409A5040*>(this)); }
};
struct Item_1409AB2F0
{
    unsigned long long nMask;               // 0x00
    Record_1409AB2F0 tRecord;                       // 0x08

    __forceinline Item_1409AB2F0(unsigned long long n, Record_1409AB2F0&& t) : nMask(n), tRecord(static_cast<Record_1409AB2F0&&>(t)) {}
    __forceinline Item_1409AB2F0(Item_1409AB2F0&& t) : nMask(t.nMask), tRecord(static_cast<Record_1409AB2F0&&>(t.tRecord)) {}
};
struct Vector_1409AB2F0
{
    Item_1409AB2F0* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1409AB2F0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1409AB2F0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1409AB2F0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1409AB2F0* p, Item_1409AB2F0* pEnd, Item_1409AB2F0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1409AB2F0(static_cast<Item_1409AB2F0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1409AB2F0* p, Item_1409AB2F0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1409AB2F0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const RoomWord tRoom = reinterpret_cast<const RoomWord*>(this)[2];
            const unsigned long long nNew = tRoom.nCapacity + (tRoom.nCapacity + tRoom.nCapacity / 2 >= nWanted ? tRoom.nCapacity / 2 : nWanted - tRoom.nCapacity);
            nCapacity = nNew;
            Item_1409AB2F0* const pNew = static_cast<Item_1409AB2F0*>(Allocate(nNew * sizeof(Item_1409AB2F0), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(const unsigned long long& n, Record_1409AB2F0&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Item_1409AB2F0(n, static_cast<Record_1409AB2F0&&>(t));
        ++nSize;
    }
};
struct Entry_1409AB2F0
{
    unsigned long long nMask;               // 0x000
    char a08[0x128];                        // 0x008
};
struct Options
{
    const Entry_1409AB2F0* pEntries;                // 0x00
    unsigned long long nEntries;            // 0x08
    char a10[0x10];                         // 0x10
    int nVersion;                           // 0x20
};
bool sub_00000001409AA8E0(Record_1409AB2F0* pRecord, const char* szName, const char* pSource);   // 0x00000001409AA8E0
static __forceinline bool HasBit(unsigned int nBits, int n) { return static_cast<unsigned char>(nBits >> n) & 1; }
struct Owner_1409AB2F0
{
    Vector_1409AB2F0 tItems;                        // 0x0000
    char a18[0x1A58 - 0x18];                // 0x0018
    Object_1409B28A0 tOwners;               // 0x1A58
    unsigned long long nMask;               // 0x1AE8
    int nVersion;                           // 0x1AF0
    char a1AF4[0x14];                       // 0x1AF4
    std::atomic<bool> bReady;               // 0x1B08
};

// 0x00000001409AB2F0
void sub_00000001409AB2F0(void* pThis_, const char* szName, Object_1409B28A0* pOwners, Options* pOptions)
{
    Owner_1409AB2F0* const pThis = static_cast<Owner_1409AB2F0*>(pThis_);
    pThis->tOwners = Object_1409B28A0(*pOwners);
    pThis->nVersion = pOptions->nVersion;
    for (const Entry_1409AB2F0 *p = pOptions->pEntries, *pEnd = p + pOptions->nEntries; p != pEnd; ++p)
    {
        Record_1409AB2F0 tRecord;
        if (sub_00000001409AA8E0(&tRecord, szName, p->a08))
        {
            if (!HasBit(tRecord.nFlags, 8))
                pThis->nMask |= p->nMask;
            pThis->tItems.Add(p->nMask, static_cast<Record_1409AB2F0&&>(tRecord));
        }
    }
    pThis->bReady = true;
}
