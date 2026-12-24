#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct AllocatorTable_1412D99E0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
};

struct Range_1412D99E0
{
    const String_1400357E0* pFirst;         // 0x00
    const String_1400357E0* pLast;          // 0x08
};

struct Array_1412D99E0
{
    String_1400357E0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

// Builds a string array holding copies of the strings in the range.
// 0x00000001412D99E0
Array_1412D99E0* sub_00000001412D99E0(Array_1412D99E0* pThis, const Range_1412D99E0* pRange)
{
    const String_1400357E0* pLast = pRange->pLast;
    const String_1400357E0* pFirst = pRange->pFirst;
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    unsigned long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocatorTable_1412D99E0* pTable = *reinterpret_cast<AllocatorTable_1412D99E0**>(pAllocator);
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pTable->Allocate;
    String_1400357E0* pDest = pThis->pData = static_cast<String_1400357E0*>(Allocate(pAllocator, nCount * sizeof(String_1400357E0), 16));
    pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
    for (String_1400357E0* pOut = pDest; pFirst != pLast; ++pOut, ++pFirst)
        new (pOut) String_1400357E0(*pFirst);
    pThis->nSize = nCount;
    return pThis;
}
