// 0x0000000140C98800  relocates an array of 0x38-byte records into new storage: move-constructs each record at the
// destination, destroys the old records, then frees the old storage when the array owns it.

#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Record_140C98800
{
    unsigned char nKind;                // 0x00
    int nValue;                         // 0x04
    unsigned short nId;                 // 0x08
    unsigned char nFirst;               // 0x0A
    unsigned char nSecond;              // 0x0B
    String_000000014005D040 tName;      // 0x10
};

struct Array_140C98800
{
    Record_140C98800* pData;            // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10 (negative when the storage is not owned)
};

// 0x0000000140C98800
void sub_0000000140C98800(Array_140C98800* pArray, Record_140C98800* pDest)
{
    Record_140C98800* pTo = pDest;
    for (Record_140C98800* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pTo)
        new (pTo) Record_140C98800(static_cast<Record_140C98800&&>(*p));
    for (Record_140C98800* pEnd = pArray->pData + pArray->nCount, *p = pArray->pData; p != pEnd; ++p)
        p->~Record_140C98800();
    if (pArray->nCapacity >= 0)
    {
        Record_140C98800* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
