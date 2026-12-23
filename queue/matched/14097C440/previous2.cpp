// iblis: std:c++17
// Under the registry lock, finds the object's entry in the sorted global table (binary search on the key) and erases it, shifting the later entries down.
#include <cstring>
struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct Payload_14097C440
{
    unsigned char aData[0x140];
};

struct Entry_14097C440
{
    unsigned long long nKey;          // 0x00
    unsigned long long nUnk08;        // 0x08
    Payload_14097C440 tPayload;       // 0x10
};

extern void* g_0000000141E527A8;   // 0x0000000141E527A8
extern unsigned long long g_0000000141E527B0;   // 0x0000000141E527B0
extern _RTL_SRWLOCK_STUB g_0000000141E52288;   // 0x0000000141E52288
// iblis: differs the registry entry for this address carries another unit's lock name and stub type; this is the table lock at 0x141E52288

struct Object_14097C440
{
    void* pUnknown00;                 // 0x00
    unsigned long long nKey;          // 0x08

    void sub_000000014097C440();
};

// 0x000000014097C440
void Object_14097C440::sub_000000014097C440()
{
    const unsigned long long nFind = nKey;
    AcquireSRWLockExclusive(&g_0000000141E52288);
    Entry_14097C440* const pTable = (Entry_14097C440*)g_0000000141E527A8;
    Entry_14097C440* pEnd = pTable + g_0000000141E527B0;
    Entry_14097C440* pFirst = pTable;
    Entry_14097C440* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_14097C440* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nFind)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pEnd && !(nFind < pFirst->nKey))
    {
        Entry_14097C440* pDst = pFirst;
        for (Entry_14097C440* pSrc = pFirst + 1; pSrc != pEnd; ++pSrc, ++pDst)
        {
            pDst->nKey = pSrc->nKey;
            pDst->tPayload = pSrc->tPayload;
        }
        --g_0000000141E527B0;
    }
    ReleaseSRWLockExclusive(&g_0000000141E52288);
}
