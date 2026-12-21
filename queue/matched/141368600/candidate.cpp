#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct AllocatorTable_141368600
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
};

struct Range_141368600
{
    const String_140035890* pFirst;         // 0x00
    const String_140035890* pLast;          // 0x08
};

struct Array_141368600
{
    String_140035890* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

// Builds a string array holding copies of the strings in the range.
// 0x0000000141368600
Array_141368600* sub_0000000141368600(Array_141368600* pThis, const Range_141368600* pRange)
{
    const String_140035890* pLast = pRange->pLast;
    const String_140035890* pFirst = pRange->pFirst;
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    unsigned long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocatorTable_141368600* pTable = *reinterpret_cast<AllocatorTable_141368600**>(pAllocator);
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pTable->Allocate;
    String_140035890* pDest = pThis->pData = static_cast<String_140035890*>(Allocate(pAllocator, nCount * sizeof(String_140035890), 16));
    pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
    for (String_140035890* pOut = pDest; pFirst != pLast; ++pOut, ++pFirst)
        new (pOut) String_140035890(*pFirst);
    pThis->nSize = nCount;
    return pThis;
}
