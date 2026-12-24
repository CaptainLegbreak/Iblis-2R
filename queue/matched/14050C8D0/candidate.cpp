#include <intrin.h>
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long n);
extern "C" unsigned long long __cdecl strlen(const char* s);

struct IAllocator_415AEB00;
typedef void* (*AllocFn_14050C8D0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14050C8D0 { void* pSlot0; AllocFn_14050C8D0 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_14050C8D0* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The shared, reference-counted body of a string: count, length, capacity, then the characters.
struct StringRep_14050C8D0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};
extern StringRep_14050C8D0 g_0000000141C3CFE0;   // 0x0000000141C3CFE0

struct SharedString_14050C8D0
{
    StringRep_14050C8D0* pRep;

    SharedString_14050C8D0(const char* szText);
};

// Constructs from a C string: an empty one shares the static empty body, any other gets its own body.
// 0x000000014050C8D0
SharedString_14050C8D0::SharedString_14050C8D0(const char* szText)
{
    unsigned long long nLength;
    if (*szText && (nLength = strlen(szText)) != 0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_14050C8D0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        StringRep_14050C8D0* pNew = (StringRep_14050C8D0*)pfnAlloc(pAllocator, nLength + 0x19, 0x10);
        pNew->nLength = nLength;
        pNew->nCapacity = nLength;
        pNew->nRefs = 1;
        pRep = pNew;
        memcpy(pNew->aText, szText, nLength);
        pRep->aText[nLength] = 0;
        pRep->nLength = nLength;
        return;
    }
    _InterlockedIncrement(&g_0000000141C3CFE0.nRefs);
    pRep = &g_0000000141C3CFE0;
}
