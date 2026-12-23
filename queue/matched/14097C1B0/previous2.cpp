// iblis: std:c++17
// Under the registry lock, finds the object's entry in the sorted global table (binary search on the key) and erases it, shifting the later entries down.
#include <cstring>
struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct Payload_14097C1B0
{
    unsigned char aData[0x140];
};

struct Entry_14097C1B0
{
    unsigned long long nKey;          // 0x00
    unsigned long long nUnk08;        // 0x08
    Payload_14097C1B0 tPayload;       // 0x10
};

extern void* g_0000000141E52500;   // 0x0000000141E52500
extern unsigned long long g_0000000141E52508;   // 0x0000000141E52508
extern _RTL_SRWLOCK_STUB g_0000000141E52520;   // 0x0000000141E52520
// iblis: differs the registry entry for this address carries another unit's lock name and stub type; this is the table lock at 0x141E52520

struct Object_14097C1B0
{
    void* pUnknown00;                 // 0x00
    unsigned long long nKey;          // 0x08

    void sub_000000014097C1B0();
};

// 0x000000014097C1B0
void Object_14097C1B0::sub_000000014097C1B0()
{
    const unsigned long long nFind = nKey;
    AcquireSRWLockExclusive(&g_0000000141E52520);
    Entry_14097C1B0* const pTable = (Entry_14097C1B0*)g_0000000141E52500;
    Entry_14097C1B0* pEnd = pTable + g_0000000141E52508;
    Entry_14097C1B0* pFirst = pTable;
    Entry_14097C1B0* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_14097C1B0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nFind)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pEnd && !(nFind < pFirst->nKey))
    {
        Entry_14097C1B0* pDst = pFirst;
        for (Entry_14097C1B0* pSrc = pFirst + 1; pSrc != pEnd; ++pSrc, ++pDst)
        {
            pDst->nKey = pSrc->nKey;
            pDst->tPayload = pSrc->tPayload;
        }
        --g_0000000141E52508;
    }
    ReleaseSRWLockExclusive(&g_0000000141E52520);
}
