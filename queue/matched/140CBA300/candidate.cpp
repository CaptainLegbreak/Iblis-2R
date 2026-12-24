// Copy assignment of a vector of 0x438-byte records: assigns over what is there and constructs or destroys the rest, or
// starts again with new storage when the old is too small.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_140CBA300;
typedef void* (*AllocFn_140CBA300)(Allocator_140CBA300* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140CBA300
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140CBA300 pfnAlloc;             // 0x08
};
struct Allocator_140CBA300
{
    AllocatorVtbl_140CBA300* pVtbl;         // 0x00
};

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative when the text is in the buffer
    char aBuffer[0x10];                     // 0x18

    __forceinline ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Block_1406096B0
{
    unsigned char aData[0x404];
};
struct Optional_1406096B0
{
    Block_1406096B0 tValue;                 // 0x000
    bool bHasValue;                         // 0x404

    __forceinline ~Optional_1406096B0() { bHasValue = false; }
};
Optional_1406096B0* sub_00000001406096B0(Optional_1406096B0* pThis, const Optional_1406096B0* pOther);   // 0x00000001406096B0

struct Record_140CBA300
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    String_1400357E0 tName;                 // 0x008
    Optional_1406096B0 tBlock;              // 0x030
};
Record_140CBA300* sub_0000000140CBA6A0(const Record_140CBA300* pFirst, const Record_140CBA300* pLast, Record_140CBA300* pDest);   // 0x0000000140CBA6A0

static __forceinline void Destroy(Record_140CBA300* pFirst, Record_140CBA300* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_140CBA300();
}
static __forceinline Record_140CBA300* CopyNew(const Record_140CBA300* pFirst, const Record_140CBA300* pLast, Record_140CBA300* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->n00 = pFirst->n00;
        pDest->n04 = pFirst->n04;
        sub_000000014005CDB0(&pDest->tName, pFirst->tName.pData, pFirst->tName.nSize);
        sub_00000001406096B0(&pDest->tBlock, &pFirst->tBlock);
    }
    return pDest;
}

struct Vector_140CBA300
{
    Record_140CBA300* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_140CBA300& operator=(const Vector_140CBA300& tOther);
};

// 0x0000000140CBA300
Vector_140CBA300& Vector_140CBA300::operator=(const Vector_140CBA300& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Record_140CBA300* pEnd = sub_0000000140CBA6A0(tOther.pData, tOther.pData + tOther.nSize, pData);
            Destroy(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Record_140CBA300* pEnd = sub_0000000140CBA6A0(tOther.pData, tOther.pData + nSize, pData);
            CopyNew(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            const unsigned long long nNew = tOther.nSize;
            Allocator_140CBA300* pAllocator = (Allocator_140CBA300*)sub_0000000140B3AC60();
            AllocFn_140CBA300 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
            Record_140CBA300* pNew = (Record_140CBA300*)pfnAlloc(pAllocator, nNew * sizeof(Record_140CBA300), 16);
            CopyNew(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            const unsigned long long nCap = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *(&nSize + 1) = nCap;
        }
    }
    return *this;
}
