#include <cstring>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_14006E5A0
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_14006E5A0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

__forceinline void* Allocate_140666ED0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nSize, 16);
}

// Copies at most nSize - 1 characters of szSource and terminates them (nothing when nSize is 0).
__forceinline void CopyString_140666ED0(char* szDest, const char* szSource, unsigned long long nSize)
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
struct Text_140666ED0
{
    char* szText;                           // 0x00
    unsigned long long nUnknown08;          // 0x08
};

// A new text of nLength characters holding the start of szSource.
// 0x0000000140666ED0
Text_140666ED0* sub_0000000140666ED0(const char* szSource, int nLength)
{
    Text_140666ED0* pText = (Text_140666ED0*)Allocate_140666ED0(sizeof(Text_140666ED0));
    char* szBuffer = (char*)Allocate_140666ED0(nLength + 1LL);
    pText->szText = szBuffer;
    pText->nUnknown08 = 0;
    CopyString_140666ED0(szBuffer, szSource, nLength + 1LL);
    pText->szText[nLength] = 0;
    return pText;
}
