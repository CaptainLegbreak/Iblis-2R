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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140D3D710;
typedef void* (*AllocFn_140D3D710)(Allocator_140D3D710* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140D3D710
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140D3D710 pfnAlloc;             // 0x08
};
struct Allocator_140D3D710
{
    AllocatorVtbl_140D3D710* pVtbl;         // 0x00
};

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative when the text is in the buffer
    char aBuffer[0x10];                     // 0x18

    __forceinline ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Block_140679030
{
    unsigned char aData[0x404];
};
struct Optional_140679030
{
    Block_140679030 tValue;                 // 0x000
    bool bHasValue;                         // 0x404

    __forceinline ~Optional_140679030() { bHasValue = false; }
};
Optional_140679030* sub_0000000140679030(Optional_140679030* pThis, const Optional_140679030* pOther);   // 0x0000000140679030

struct Record_140D3D710
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    String_140035890 tName;                 // 0x008
    Optional_140679030 tBlock;              // 0x030
};
Record_140D3D710* sub_0000000140D3DAB0(const Record_140D3D710* pFirst, const Record_140D3D710* pLast, Record_140D3D710* pDest);   // 0x0000000140D3DAB0

static __forceinline void Destroy(Record_140D3D710* pFirst, Record_140D3D710* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_140D3D710();
}
static __forceinline Record_140D3D710* CopyNew(const Record_140D3D710* pFirst, const Record_140D3D710* pLast, Record_140D3D710* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->n00 = pFirst->n00;
        pDest->n04 = pFirst->n04;
        sub_000000014005CDA0(&pDest->tName, pFirst->tName.pData, pFirst->tName.nSize);
        sub_0000000140679030(&pDest->tBlock, &pFirst->tBlock);
    }
    return pDest;
}

struct Vector_140D3D710
{
    Record_140D3D710* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_140D3D710& operator=(const Vector_140D3D710& tOther);
};

// 0x0000000140D3D710
Vector_140D3D710& Vector_140D3D710::operator=(const Vector_140D3D710& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Record_140D3D710* pEnd = sub_0000000140D3DAB0(tOther.pData, tOther.pData + tOther.nSize, pData);
            Destroy(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Record_140D3D710* pEnd = sub_0000000140D3DAB0(tOther.pData, tOther.pData + nSize, pData);
            CopyNew(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
            }
            const unsigned long long nNew = tOther.nSize;
            Allocator_140D3D710* pAllocator = (Allocator_140D3D710*)sub_0000000140BB4BD0();
            AllocFn_140D3D710 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
            Record_140D3D710* pNew = (Record_140D3D710*)pfnAlloc(pAllocator, nNew * sizeof(Record_140D3D710), 16);
            CopyNew(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            const unsigned long long nCap = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *(&nSize + 1) = nCap;
        }
    }
    return *this;
}
