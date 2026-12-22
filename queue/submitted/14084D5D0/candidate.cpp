#include <xmmintrin.h>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef unsigned long long Size;

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_14064ACE0;
struct Control_140BBD210;
void* sub_0000000140BBD990(Control_140BBD210* pRegistry, Size nAlign, Size nSize);   // 0x0000000140BBD990
void sub_0000000140BBDAF0(Control_140BBD210* pRegistry, void* pEntry);   // 0x0000000140BBDAF0
extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8


struct CharVector_14084D5D0
{
    char* pData;                            // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own
};

struct alignas(16) Row { float a[4]; };
struct Head_14084D5D0 { Row r[4]; Head_14084D5D0& Ref() { return *this; } const Head_14084D5D0& Get() const { return *this; } };


struct Object_14084D5D0
{
    Head_14084D5D0 tHead;                   // 0x00
    bool b40;                               // 0x40
    bool b41;                               // 0x41
    CharVector_14084D5D0 tText;             // 0x48
};

// Takes a block from the shared pool, or gives it back, under the pool's lock.
inline void* Allocate(Size nSize)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    void* pMemory = sub_0000000140BBD990((Control_140BBD210*)g_0000000141D0B5E0, 1, nSize);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    return pMemory;
}
inline void Free(void* pMemory)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    sub_0000000140BBDAF0((Control_140BBD210*)g_0000000141D0B5E0, pMemory);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
}

// Copies [pFirst, pLast) over existing characters and returns the end of the copy.
inline char* CopyRange(const char* pFirst, const char* pLast, char* pDest)
{
    Size nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount);
    return pDest + nCount;
}

// Constructs copies of [pFirst, pLast) in uninitialised storage at pDest.
inline void ConstructRange(const char* pFirst, const char* pLast, char* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// Copy-assigns a character vector.
inline CharVector_14084D5D0* AssignVector(CharVector_14084D5D0* pThis, const CharVector_14084D5D0* pOther)
{
    if (pThis != pOther)
    {
        if (pOther->nSize <= pThis->nSize)
        {
            CopyRange(pOther->pData, pOther->pData + pOther->nSize, pThis->pData);
            pThis->nSize = pOther->nSize;
        }
        else if (pOther->nSize <= pThis->nCapacity)
        {
            char* pData = pThis->pData;
            Size nOldSize = pThis->nSize;
            memcpy(pData, pOther->pData, nOldSize);
            ConstructRange(pOther->pData + pThis->nSize, pOther->pData + pOther->nSize, pData + nOldSize);
            pThis->nSize = pOther->nSize;
        }
        else
        {
            if (!pThis->bNotOwned)
            {
                void* pMemory = pThis->pData;
                Free(pMemory);
                pThis->pData = nullptr;
            }
            char* pNewData = (char*)Allocate(pOther->nSize);
            ConstructRange(pOther->pData, pOther->pData + pOther->nSize, pNewData);
            pThis->nSize = pOther->nSize;
            pThis->nCapacity = pOther->nSize;
            pThis->bNotOwned = false;
            pThis->pData = pNewData;
        }
    }
    return pThis;
}

// Copy-assigns an object: four 16-byte blocks, two flags and a character vector.
// 0x000000014084D5D0
Object_14084D5D0* sub_000000014084D5D0(Object_14084D5D0* pThis, const Object_14084D5D0* pOther)
{
    pThis->tHead.Ref() = pOther->tHead;
    pThis->b40 = pOther->b40;
    pThis->b41 = pOther->b41;
    AssignVector(&pThis->tText, &pOther->tText);
    return pThis;
}
