// iblis: std:c++17
// drops the entry with this number, closes what it held, and queues its handle to be freed
#include <new>
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* pLock);
struct IMemory_140941D70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140941D70
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140941D70* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140941D70* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

typedef unsigned int Entry_140941D70;

struct Vector_140941D70
{
    Entry_140941D70* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140941D70& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140941D70* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140941D70*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140941D70**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_140941D70* p, Entry_140941D70* pEnd, Entry_140941D70* pTo)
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
            Entry_140941D70* const pNew = static_cast<Entry_140941D70*>(Allocate(nNew * sizeof(Entry_140941D70), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140941D70& tValue);
};

__forceinline void Vector_140941D70::PushBack(const Entry_140941D70& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140941D70* const pTo = pData + nSize;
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

struct Held_140941D70
{
    int nId;                                // 0x00
    void* pItem;                            // 0x08
    unsigned int nHandle;                   // 0x10
};
struct Owner_140941D70
{
    char a00[0xA8];                         // 0x00
    struct
    {
        Held_140941D70* pData;                      // 0xA8
        unsigned long long nSize;           // 0xB0
        unsigned long long nBits;           // 0xB8
    } tHeld;
    char aC0[0x48];                         // 0xC0
    bool b108;                              // 0x108
    bool b109;                              // 0x109

    void Close(int nId);
};
extern Vector_140941D70 g_0000000141D64038;   // 0x0000000141D64038
extern void* g_0000000141D64058;   // 0x0000000141D64058
// iblis: differs the same global, seen through the types this unit names
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D63EC0;   // 0x0000000141D63EC0
extern char g_0000000141CFB930[];   // 0x0000000141CFB930
void* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the same function, seen through the types this unit names
void sub_000000014080AD80(void* pOwner, void* pItem);   // 0x000000014080AD80
// iblis: differs the same function, seen through the types this unit names
static __forceinline void FreeLater(unsigned int nHandle)
{
    AcquireSRWLockExclusive(&g_0000000141D64058);
    g_0000000141D64038.PushBack(nHandle);
    ReleaseSRWLockExclusive(&g_0000000141D64058);
}

// 0x0000000140941D70
void Owner_140941D70::Close(int nId)
{
    AcquireSRWLockExclusive((void**)&g_0000000141D63EC0);
    Held_140941D70* p = tHeld.pData;
    Held_140941D70* const pEnd = tHeld.pData + tHeld.nSize;
    for (; p != pEnd; ++p)
        if (p->nId == nId)
        {
            if (!b109 || !b108)
            {
                void* const pOwner = sub_00000001407EA880();
                sub_000000014080AD80(pOwner, p->pItem);
                if (!b109)
                {
                    struct W_nHandle_9 { unsigned int v; }; W_nHandle_9 w_nHandle; w_nHandle.v = p->nHandle;
                    if ((w_nHandle.v & 0xFFFFF) != 0xFFFFF)
                        FreeLater(w_nHandle.v);
                }
            }
            g_0000000141CFB930[nId] = 0;
            Held_140941D70* const pLast = tHeld.pData + (tHeld.nSize - 1);
            if (p != pLast)
                *p = *pLast;
            --tHeld.nSize;
            break;
        }
    ReleaseSRWLockExclusive((void**)&g_0000000141D63EC0);
}
