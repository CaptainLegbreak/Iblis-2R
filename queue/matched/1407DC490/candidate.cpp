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

struct Registry_1405DB530;
struct Control_140B431C0;
void* sub_0000000140B43680(Control_140B431C0* pRegistry, Size nAlign, Size nSize);   // 0x0000000140B43680
void sub_0000000140B437E0(Control_140B431C0* pRegistry, void* pEntry);   // 0x0000000140B437E0
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418


struct CharVector_1407DC490
{
    char* pData;                            // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own
};

struct alignas(16) Row { float a[4]; };
struct Head_1407DC490 { Row r[4]; Head_1407DC490& Ref() { return *this; } const Head_1407DC490& Get() const { return *this; } };


struct Object_1407DC490
{
    Head_1407DC490 tHead;                   // 0x00
    bool b40;                               // 0x40
    bool b41;                               // 0x41
    CharVector_1407DC490 tText;             // 0x48
};

// Takes a block from the shared pool, or gives it back, under the pool's lock.
inline void* Allocate(Size nSize)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    void* pMemory = sub_0000000140B43680((Control_140B431C0*)g_0000000141C1C410, 1, nSize);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
    return pMemory;
}
inline void Free(void* pMemory)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    sub_0000000140B437E0((Control_140B431C0*)g_0000000141C1C410, pMemory);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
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
inline CharVector_1407DC490* AssignVector(CharVector_1407DC490* pThis, const CharVector_1407DC490* pOther)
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
// 0x00000001407DC490
Object_1407DC490* sub_00000001407DC490(Object_1407DC490* pThis, const Object_1407DC490* pOther)
{
    pThis->tHead.Ref() = pOther->tHead;
    pThis->b40 = pOther->b40;
    pThis->b41 = pOther->b41;
    AssignVector(&pThis->tText, &pOther->tText);
    return pThis;
}
