// iblis: std:c++17
// drops the entry with this number, closes what it held, and queues its handle to be freed
#include <new>
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* pLock);
struct IMemory_1409B49C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1409B49C0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1409B49C0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1409B49C0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

typedef unsigned int Entry_1409B49C0;

struct Vector_1409B49C0
{
    Entry_1409B49C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1409B49C0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1409B49C0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1409B49C0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1409B49C0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_1409B49C0* p, Entry_1409B49C0* pEnd, Entry_1409B49C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_1409B49C0* const pNew = static_cast<Entry_1409B49C0*>(Allocate(nNew * sizeof(Entry_1409B49C0), 16));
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
    __forceinline void PushBack(const Entry_1409B49C0& tValue);
};

__forceinline void Vector_1409B49C0::PushBack(const Entry_1409B49C0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1409B49C0* const pTo = pData + nSize;
    if (nIndex < nSize)
    {
        *(pTo) = pData[nIndex];
        ++nSize;
    }
    else
    {
        *(pTo) = tValue;
        ++nSize;
    }
}

struct Held_1409B49C0
{
    int nId;                                // 0x00
    void* pItem;                            // 0x08
    unsigned int nHandle;                   // 0x10
};
struct Owner_1409B49C0
{
    char a00[0xA8];                         // 0x00
    struct
    {
        Held_1409B49C0* pData;                      // 0xA8
        unsigned long long nSize;           // 0xB0
        unsigned long long nBits;           // 0xB8
    } tHeld;
    char aC0[0x48];                         // 0xC0
    bool b108;                              // 0x108
    bool b109;                              // 0x109

    void Close(int nId);
};
extern Vector_1409B49C0 g_0000000141E532E8;   // 0x0000000141E532E8
// iblis: differs the same global, seen through the types this unit names
extern void* g_0000000141E53308;   // 0x0000000141E53308
// iblis: differs the same global, seen through the types this unit names
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141E53170;   // 0x0000000141E53170
// iblis: differs the same global, seen through the types this unit names
extern char g_0000000141DEAB30[];   // 0x0000000141DEAB30
void* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the same function, seen through the types this unit names
void sub_000000014087BF90(void* pOwner, void* pItem);   // 0x000000014087BF90
// iblis: differs the same function, seen through the types this unit names
static __forceinline void FreeLater(unsigned int nHandle)
{
    AcquireSRWLockExclusive(&g_0000000141E53308);
    g_0000000141E532E8.PushBack(nHandle);
    ReleaseSRWLockExclusive(&g_0000000141E53308);
}

// 0x00000001409B49C0
void Owner_1409B49C0::Close(int nId)
{
    AcquireSRWLockExclusive((void**)&g_0000000141E53170);
    Held_1409B49C0* p = tHeld.pData;
    Held_1409B49C0* const pEnd = tHeld.pData + tHeld.nSize;
    for (; p != pEnd; ++p)
        if (p->nId == nId)
        {
            if (!b109 || !b108)
            {
                void* const pOwner = sub_000000014085BA30();
                sub_000000014087BF90(pOwner, p->pItem);
                if (!b109)
                {
                    struct W_nHandle_9 { unsigned int v; }; W_nHandle_9 w_nHandle; w_nHandle.v = p->nHandle;
                    if ((w_nHandle.v & 0xFFFFF) != 0xFFFFF)
                        FreeLater(w_nHandle.v);
                }
            }
            g_0000000141DEAB30[nId] = 0;
            Held_1409B49C0* const pLast = tHeld.pData + (tHeld.nSize - 1);
            if (p != pLast)
                *p = *pLast;
            --tHeld.nSize;
            break;
        }
    ReleaseSRWLockExclusive((void**)&g_0000000141E53170);
}
