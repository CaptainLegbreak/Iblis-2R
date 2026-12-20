#include <cstring>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_1400781C0
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_1400781C0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

__forceinline void* Allocate_1406D6B00(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nSize, 16);
}

// Copies at most nSize - 1 characters of szSource and terminates them (nothing when nSize is 0).
__forceinline void CopyString_1406D6B00(char* szDest, const char* szSource, unsigned long long nSize)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize)
    {
        --nSize;
        unsigned long long nCopy = nLength < nSize ? nLength : nSize;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
}

// A text buffer of a fixed length.
struct Text_1406D6B00
{
    char* szText;                           // 0x00
    unsigned long long nUnknown08;          // 0x08
};

// A new text of nLength characters holding the start of szSource.
// 0x00000001406D6B00
Text_1406D6B00* sub_00000001406D6B00(const char* szSource, int nLength)
{
    Text_1406D6B00* pText = (Text_1406D6B00*)Allocate_1406D6B00(sizeof(Text_1406D6B00));
    char* szBuffer = (char*)Allocate_1406D6B00(nLength + 1LL);
    pText->szText = szBuffer;
    pText->nUnknown08 = 0;
    CopyString_1406D6B00(szBuffer, szSource, nLength + 1LL);
    pText->szText[nLength] = 0;
    return pText;
}
