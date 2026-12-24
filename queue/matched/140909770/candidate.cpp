// iblis: std:c++17
// Under the registry lock, finds the object's entry in the sorted global table (binary search on the key) and erases it, shifting the later entries down.
#include <cstring>
struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct Payload_140909770
{
    unsigned char aData[0x140];
};

struct Entry_140909770
{
    unsigned long long nKey;          // 0x00
    unsigned long long nUnk08;        // 0x08
    Payload_140909770 tPayload;       // 0x10
};

struct Element_14092CEC0;
extern Element_14092CEC0* g_0000000141D63278;   // 0x0000000141D63278
extern unsigned long long g_0000000141D63280;   // 0x0000000141D63280
extern _RTL_SRWLOCK_STUB g_0000000141D62FC8;   // 0x0000000141D62FC8

struct Object_140909770
{
    void* pUnknown00;                 // 0x00
    unsigned long long nKey;          // 0x08

    void sub_0000000140909770();
};

// 0x0000000140909770
void Object_140909770::sub_0000000140909770()
{
    const unsigned long long nFind = nKey;
    AcquireSRWLockExclusive(&g_0000000141D62FC8);
    Entry_140909770* const pTable = (Entry_140909770*)((void*)g_0000000141D63278);
    Entry_140909770* pEnd = pTable + g_0000000141D63280;
    Entry_140909770* pFirst = pTable;
    Entry_140909770* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_140909770* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nFind)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pEnd && !(nFind < pFirst->nKey))
    {
        Entry_140909770* pDst = pFirst;
        for (Entry_140909770* pSrc = pFirst + 1; pSrc != pEnd; ++pSrc, ++pDst)
        {
            pDst->nKey = pSrc->nKey;
            pDst->tPayload = pSrc->tPayload;
        }
        --g_0000000141D63280;
    }
    ReleaseSRWLockExclusive(&g_0000000141D62FC8);
}
