// Growth of an array of 80-byte records that start with a string: the records are moved to the new block, the old ones
// destroyed and the old block freed.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Id_140CDA970
{
    unsigned int aData[4];
};

struct Record_140CDA970
{
    String_000000014005D040 sName;              // 0x00
    int n28;                                    // 0x28
    int n2C;                                    // 0x2C
    bool b30;                                   // 0x30
    Id_140CDA970 tId;                           // 0x34
    int n44;                                    // 0x44
    int n48;                                    // 0x48
    int n4C;                                    // 0x4C
};

struct Array_140CDA970
{
    Record_140CDA970* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

inline void DestroyRange(Record_140CDA970* pFirst, Record_140CDA970* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_140CDA970();
}

// 0x0000000140CDA970
void Array_140CDA970::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + (nCapacity >> 1);
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        typedef void* (*AllocateFn)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
        AllocateFn pfnAllocate = (*reinterpret_cast<AllocateFn**>(pAllocator))[1];
        Record_140CDA970* pNew = static_cast<Record_140CDA970*>(pfnAllocate(pAllocator, nNew * sizeof(Record_140CDA970), 16));
        Record_140CDA970* pFirst = pData;
        Record_140CDA970* pLast = pFirst + nSize;
        Record_140CDA970* pOut = pNew;
        for (; pFirst != pLast; ++pOut, ++pFirst)
            new (pOut) Record_140CDA970(static_cast<Record_140CDA970&&>(*pFirst));
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            Record_140CDA970* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
